#pragma once
#include "../settings/layout.hpp"
#include "../data/oni.hpp"
#include "motion.hpp"
#include <vector>
#include <array>
#include <string>
#include <cstdio>
#include <cstring>
#include <utility>
namespace studio {
using V = ImVec2;
using C = ImU32;
using Fonts = std::array<ImFont *, 6>;
constexpr float pi = 3.14159265f;
constexpr C rgb(unsigned x) { return IM_COL32(x >> 16, x >> 8 & 255, x & 255, 255); }
constexpr C white = 0xffffffff, black = 0xff000000;
inline float sat(float x) { return std::clamp(x, 0.f, 1.f); }
inline float smooth(float x) {
    x = sat(x);
    return x * x * (3 - 2 * x);
}
inline C fade(C c, float a) { return (c & 0xffffff) | (C((c >> 24) * sat(a) + .5f) << 24); }
inline C mix(C a, C b, float u) {
    auto ch = [&](int n) {
        return int(float((a >> n) & 255) * (1 - sat(u)) + float((b >> n) & 255) * sat(u) + .5f);
    };
    return IM_COL32(ch(0), ch(8), ch(16), ch(24));
}
inline std::string num(float a) { return std::to_string(int(roundf(a))); }
struct Area {
    float x, y, w, h;
};
struct Surface {
    Fonts fonts;
    Effect effect;
    ImDrawList *dl = nullptr;
    std::vector<Area> areas;
    Iris iris;
    float alpha = 1, dt = 0, time = 0, scale = 1, zoom = 1, anim[4096]{}, hide = 1;
    bool can = true, press = false, right = false, down = false, close = false, mini = false, hidden = false,
         light = false;
    V mouse{}, delta{};
    int actions = 0, held = 0;
    float x = noir ? 448 : 546, y = noir ? 188 : 249;
    C accent = rgb(0x1445a1);
    Surface(Fonts f) : fonts(f) {}
    void init() {
        dl = ImGui::GetBackgroundDrawList();
        auto &io = ImGui::GetIO();
        dt = std::min(.06f, io.DeltaTime);
        time += dt;
        mouse = io.MousePos;
        delta = io.MouseDelta;
        press = ImGui::IsMouseClicked(0);
        right = ImGui::IsMouseClicked(1);
        down = io.MouseDown[0];
        if (!down)
            held = 0;
        iris.tick(dt);
        light = iris.target();
        can = !iris.active();
        alpha = 1;
        areas.clear();
    }
    void region(float a, float b, float w, float h) { areas.push_back({a, b, w, h}); }
    C ink() const { return light ? rgb(0x090909) : rgb(0xfcfcff); }
    C muted() const { return light ? rgb(0x454545) : rgb(0xc3c3c6); }
    C sub() const { return light ? rgb(0x676767) : rgb(0x919195); }
    C back() const { return light ? rgb(0xeeeeee) : rgb(0x111113); }
    C al(C c) const { return fade(c, alpha); }
    float chase(float &v, float t, float k = 18) { return v = follow(v, t, k, dt); }
    float hover(int i, bool active, float k = 18) { return chase(anim[i], active ? 1.f : 0.f, k); }
    bool over(float a, float b, float w, float h) const {
        return mouse.x >= a && mouse.y >= b && mouse.x < a + w && mouse.y < b + h;
    }
    bool hot(float a, float b, float w, float h) const {
        auto l = dl->GetClipRectMin(), r = dl->GetClipRectMax();
        return can && over(a, b, w, h) && over(l.x, l.y, r.x - l.x, r.y - l.y);
    }
    bool tap(float a, float b, float w, float h, int drag = 0) {
        if (!hot(a, b, w, h))
            return false;
        ImGui::SetMouseCursor(drag ? ImGuiMouseCursor_ResizeAll : ImGuiMouseCursor_Hand);
        if (!press)
            return false;
        press = false;
        actions++;
        held = drag;
        return true;
    }
    void rect(float a, float b, float w, float h, C c, float r = 0, ImDrawFlags flags = 0) {
        if (w > 0 && h > 0)
            dl->AddRectFilled({a, b}, {a + w, b + h}, al(c), r, flags);
    }
    void edge(float a, float b, float w, float h, C c, float r = 0, float t = 1) {
        dl->AddRect({a, b}, {a + w, b + h}, al(c), r, 0, t);
    }
    void line(float a, float b, float u, float v, C c, float t = 1) { dl->AddLine({a, b}, {u, v}, al(c), t); }
    void dot(float a, float b, float r, C c) {
        if (r > 0)
            dl->AddCircleFilled({a, b}, r, al(c), 24);
    }
    void ring(float a, float b, float r, C c, float t = 1) { dl->AddCircle({a, b}, r, al(c), 32, t); }
    void glow(float a, float b, float r, C c) {
        for (int i = 1; i <= 8; i++)
            dot(a, b, r * (1 + i * .265f), fade(c, (9 - i) * .012f));
    }
    void clip(float a, float b, float w, float h) { dl->PushClipRect({a, b}, {a + w, b + h}, true); }
    void pop() { dl->PopClipRect(); }
    float width(const std::string &s, float size = 12, int f = 1) {
        return fonts[f]->CalcTextSizeA(size * 1.19f, 9999, 0, s.c_str()).x;
    }
    void text(float a, float b, const std::string &s, float size, C c, float align = 0, int f = 1) {
        if (alpha < .001f)
            return;
        if (align)
            a -= width(s, size, f) * align;
        float px = size * 1.19f;
        dl->AddText(fonts[f], px, {roundf(a), roundf(b - px * .5f) - 1}, al(c), s.c_str());
    }
    void icon(float a, float b, int code, float z, C c) {
        char buf[4] = {char(224 | (code >> 12)), char(128 | ((code >> 6) & 63)), char(128 | (code & 63)), 0};
        text(a, b + 1, buf, z * .9f, c, .5f, 4);
    }
    void arrow(float a, float b, float dir, C c) {
        line(a - 3, b - dir * 1.5f, a, b + dir * 1.5f, c);
        line(a, b + dir * 1.5f, a + 3, b - dir * 1.5f, c);
    }
    void dots(float a, float b, C c) {
        for (int i = -1; i <= 1; i++)
            dot(a + i * 5, b, 1.15f, c);
    }
    void shade(float a, float b, float w, float h, float r, float opacity = .25f) {
        for (int i = 1; i <= 9; i++)
            rect(a - i, b - i + 2, w + 2 * i, h + 2 * i, fade(black, opacity * (10 - i) / 45), r + i);
    }
    float insetX() const { return std::max(0.f, -effect.dx / effect.ux); }
    float insetY() const { return std::max(0.f, -effect.dy / effect.uy); }
    void move(float w, float h) {
        if (held == 1) {
            x += delta.x;
            y += delta.y;
        }
        x = std::clamp(x, insetX(), W - w - insetX());
        y = std::clamp(y, insetY(), H - h - insetY());
    }
    void blurUnder(float a, float b, float w, float h, float r, float opacity) {
        if (!effect.frost || !effect.capture || opacity < .01f)
            return;
        dl->AddCallback(effect.capture, effect.frostData);
        V uv{a * effect.ux + effect.dx, b * effect.uy + effect.dy};
        dl->AddImageRounded(effect.frost, {a, b}, {a + w, b + h}, uv,
                            {uv.x + w * effect.ux, uv.y + h * effect.uy}, al(fade(white, opacity)), r);
    }
    void profile(float a, float b, float z) {
        rect(a, b, z, z, rgb(0x202c40), z * .22f);
        oni_profile::draw(dl, {a, b}, z, al(white), noir ? .5f : .2f);
    }
};
} // namespace studio