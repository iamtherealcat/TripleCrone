#include "headers/screen.hpp"
#include "headers/render.hpp"

#include "headers/mesh.hpp"

#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"
#include <windows.h>
#include <filesystem>
#include <fstream>
#include <string>
#include <string_view>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);
namespace {
using namespace studio;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (ImGui::GetCurrentContext() && ImGui_ImplWin32_WndProcHandler(hwnd, msg, wp, lp))
        return 1;
    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

Fonts LoadFonts(HINSTANCE instance) {
    Fonts fonts{};
    auto *atlas = ImGui::GetIO().Fonts;
    static const ImWchar symbols[]{0xf000, 0xf8ff, 0};
    constexpr float sizes[] = {14.3f, 14.4f, 14.4f, 36, 16, 13};
    for (int i = 0; i < 6; ++i) {
        HRSRC info = FindResourceW(instance, MAKEINTRESOURCEW(101 + i), RT_RCDATA);
        if (!info)
            return {};
        const auto size = SizeofResource(instance, info);
        auto *bytes = LockResource(LoadResource(instance, info));
        if (!bytes)
            return {};
        ImFontConfig cfg;
        cfg.FontDataOwnedByAtlas = false;
        cfg.OversampleH = 3;
        cfg.OversampleV = 2;
        cfg.RasterizerMultiply = i == 3 ? 1.f : 1.06f;
        fonts[i] = atlas->AddFontFromMemoryTTF(bytes, static_cast<int>(size), sizes[i], &cfg,
                                               i == 4 ? symbols : atlas->GetGlyphRangesCyrillic());
    }
    return fonts;
}

} // namespace
#include "data/oni_dx11.hpp"
#include "headers/frost.hpp"
#include <sstream>
#include "tests/replay.hpp"
namespace {
using namespace studio;
using namespace std::filesystem;
static void regions(HWND hwnd, const Screen &ui, float sx, float sy, float tx, float ty) {
    static std::vector<std::array<int, 4>> last;
    std::vector<std::array<int, 4>> next;
    for (auto a : ui.areas)
        next.push_back({int(a.x * sx + tx) - 1, int(a.y * sy + ty) - 1, int((a.x + a.w) * sx + tx) + 2,
                        int((a.y + a.h) * sy + ty) + 2});
    if (next.empty())
        next.push_back({0, 0, 1, 1});
    if (next == last)
        return;
    HRGN all = CreateRectRgn(0, 0, 0, 0);
    for (auto a : next) {
        auto rr = CreateRectRgn(a[0], a[1], a[2], a[3]);
        CombineRgn(all, all, rr, RGN_OR);
        DeleteObject(rr);
    }
    if (!SetWindowRgn(hwnd, all, TRUE))
        DeleteObject(all);
    else
        last = next;
}
int run(HINSTANCE instance, std::wstring_view mode) {
    bool cap = mode == L"--capture", test = mode == L"--input-test", smoke = mode == L"--smoke",
         window = mode == L"--window-test", filmMode = mode == L"--replay",
         native = mode == L"--reference-native", ref = mode == L"--reference" || native;
    bool offline = cap || test || smoke || window || filmMode || ref;
    ImGui_ImplWin32_EnableDpiAwareness();
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = title;
    if (!RegisterClassExW(&wc))
        return 1;
    RECT desk{0, 0, W, H};
    if (!offline)
        SystemParametersInfoW(SPI_GETWORKAREA, 0, &desk, 0);
    int w = desk.right - desk.left, h = desk.bottom - desk.top;
    HWND hwnd = CreateWindowExW(offline && !window ? 0 : WS_EX_NOREDIRECTIONBITMAP, title, title,
                                WS_POPUP | WS_MINIMIZEBOX | WS_SYSMENU, desk.left, desk.top, w, h, nullptr,
                                nullptr, instance, nullptr);
    if (!hwnd)
        return 2;
    dx11::Render render;
    if (!render.Init(hwnd, !offline || window))
        return 3;
    ImGui::CreateContext();
    auto &io = ImGui::GetIO();
    io.IniFilename = io.LogFilename = nullptr;
    io.ConfigInputTrickleEventQueue = false;
    auto fonts = LoadFonts(instance);
    for (auto f : fonts)
        if (!f)
            return 4;
    if (!ImGui_ImplWin32_Init(hwnd) || !ImGui_ImplDX11_Init(render.device.Get(), render.context.Get()))
        return 5;
    Screen ui(fonts);
    dx11::Frost frost;
    if (!frost.setup(render, ui.effect))
        return 19;
    dx11::MeshRenderer projection;
    oni_profile::Texture profile;
    if (!profile.load(render.device.Get()) || !projection.setup(instance, render, ui.effect))
        return 6;
#ifdef SOPRANOS
    dx11::Film film;
    if (!film.setup(instance, render, ui.effect))
        return 7;
#endif
    std::ifstream recording;
    std::string row;
    if (ref) {
        recording.open("work/measurements/motion.csv");
        if (!getline(recording, row))
            return 8;
    }
    if (cap || ref)
        create_directories("work/previews");
    if (!tests::motion())
        return 9;
    int i = 0;
    for (; !ui.close; i++) {
        MSG msg{};
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT)
                ui.close = true;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (ui.close)
            break;
        if (!offline && IsIconic(hwnd)) {
            WaitMessage();
            continue;
        }
        if (!offline && !render.Wait())
            return 10;
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        float sc = ui.scale * std::min(w / float(W), (h >= H - 70 && w == W ? 1.f : h / float(H))),
              tx = (w - W * sc) * .5f, ty = (h - H * sc) * .5f;
        io.DisplaySize = V(W, H);
        io.DisplayFramebufferScale = V(1, 1);
        if (offline) {
            io.DeltaTime = 1.f / 60;
            io.ClearEventsQueue();
            io.AddFocusEvent(true);
            io.MouseDrawCursor = filmMode;
            if (ref) {
                if (!getline(recording, row))
                    break;
                std::replace(row.begin(), row.end(), ',', ' ');
                std::istringstream input(row);
                float frame, t, x, y, z, score;
                if (!(input >> frame >> t >> x >> y >> z >> score))
                    return 11;
                io.DeltaTime = noir ? 1.f / 30 : 1.001f / 60;
                if (score > .64f) {
                    ui.x = x;
                    ui.y = y;
                }
                tests::match(ui, t, io);
                sc = z;
                tx = ui.x * (1 - z);
                ty = ui.y * (1 - z);
            } else {
                if (i > tests::end)
                    break;
                tests::route(ui, io, i);
            }
        } else {
            POINT p;
            GetCursorPos(&p);
            ScreenToClient(hwnd, &p);
            io.AddMousePosEvent((p.x - tx) / sc, (p.y - ty) / sc);
        }
        ImGui::NewFrame();
        if (!offline && ImGui::IsKeyPressed(ImGuiKey_F11, false))
            ui.zoom = 1;
        ui.effect.ux = sc / w;
        ui.effect.uy = sc / h;
        ui.effect.dx = tx / w;
        ui.effect.dy = ty / h;
        ui.draw();
        if (!offline && ui.hidden && ui.areas.empty()) {
            ShowWindow(hwnd, SW_MINIMIZE);
            ui.hidden = false;
        }
        ImGui::Render();
        if (!offline || window)
            regions(hwnd, ui, sc, sc, tx, ty);
        auto data = ImGui::GetDrawData();
        data->DisplaySize = V(float(w), float(h));
        if (sc != 1 || tx != 0 || ty != 0) {
            for (auto list : data->CmdLists) {
                for (auto &v : list->VtxBuffer) {
                    v.pos.x = v.pos.x * sc + tx;
                    v.pos.y = v.pos.y * sc + ty;
                }
                for (auto &c : list->CmdBuffer) {
                    c.ClipRect.x = c.ClipRect.x * sc + tx;
                    c.ClipRect.y = c.ClipRect.y * sc + ty;
                    c.ClipRect.z = c.ClipRect.z * sc + tx;
                    c.ClipRect.w = c.ClipRect.w * sc + ty;
                }
            }
        }
        if ((test || smoke || window) && !tests::check(ui, i))
            return 10000 + i;
        if ((cap || test || smoke) && !tests::snapshot(i))
            continue;
#ifdef SOPRANOS
        film.draw(ui.time, ui.scene, ui.previous, ui.blend);
#endif
        render.Draw();
#ifdef SOPRANOS
        film.transition(ui.iris.x * sc + tx, ui.iris.y * sc + ty, ui.iris.radius(W, H) * sc, float(w),
                        float(h));
#endif
        if (cap) {
            if (!render.Capture(0, 0, W, H, path("work/previews") / (std::to_string(i) + ".png")))
                return 12;
        } else if (native) {
            if (!render.Capture(0, 0, W, H))
                return 15;
        } else if (ref) {
            if (!render.Read(0, 0, W, H))
                return 13;
            static std::vector<UINT> preview(W * H / 16);
            auto *buf = reinterpret_cast<UINT *>(render.pixels.data());
            // Average all 16 source pixels per comparison cell.
            for (int v = 0; v < H / 4; v++)
                for (int u = 0; u < W / 4; u++) {
                    UINT rb = 0x80008, ga = 0x80008;
                    for (int q = 0; q < 4; q++)
                        for (int k = 0; k < 4; k++) {
                            UINT pixel = buf[(4 * v + q) * W + 4 * u + k];
                            rb += pixel & 0x00ff00ff;
                            ga += (pixel >> 8) & 0x00ff00ff;
                        }
                    preview[v * (W / 4) + u] = ((rb >> 4) & 0x00ff00ff) | ((ga << 4) & 0xff00ff00);
                }
            DWORD bytes = 0;
            DWORD size = DWORD(preview.size() * 4);
            if (!WriteFile(GetStdHandle(STD_OUTPUT_HANDLE), preview.data(), size, &bytes, nullptr) ||
                bytes != size)
                return 14;
        } else if (filmMode) {
            if (!render.Capture(0, 0, W, H))
                return 15;
        } else if (!offline || window) {
            if (!render.Present())
                return 16;
            if (!i && !window)
                ShowWindow(hwnd, SW_SHOW);
        }
    }
    if (offline && !ref && (ui.close || ui.actions < 5))
        return 17;
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
    DestroyWindow(hwnd);
    UnregisterClassW(title, instance);
    return 0;
}
} // namespace
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR args, int) {
    if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED)))
        return 20;
    int status = run(instance, args);
    CoUninitialize();
    return status;
}
