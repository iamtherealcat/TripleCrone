#include "headers/screen.hpp"
#include "settings/cards.hpp"
namespace studio {
constexpr auto script = R"(-- Your Lua script starts here
local settings = {
    enabled = true,
    message = "Hello from Lua"
}

local function main()
    if not settings.enabled then
        return
    end

    print(settings.message)
end

main()
)";
constexpr const char *tabs[] = {"Aimbot", "Triggers", "Menus", "Settings", "Executor"};
constexpr const char *children[] = {"Aimbot", "Esp", "Other"};
Screen::Screen(Fonts f) : Controls(f) {
    strcpy_s(codeText, script);
    for (int i = 0; i < 32; i++) {
        int id = i * 10;
        value[id].on = true;
        value[id + 6].v = 35;
        value[id + 8].c = rgb(0x6a91e3);
        anim[id] = 1;
    }
    for (int id : {141, 142, 143, 261, 262, 263, 301, 302, 303, 111, 112, 113}) {
        value[id].on = true;
        anim[id] = 1;
    }
    value[4].v = value[144].v = value[264].v = 100;
    value[304].v = 85;
    value[114].v = 46;
    value[5].item = 7;
    value[7].c = rgb(0xd0ed3c);
    value[0].key = ImGuiKey_LeftCtrl;
    value[30].key = ImGuiKey_H;
    value[300].key = ImGuiKey_LeftShift;
    value[460].c = rgb(0x4583f0);
    value[461].c = rgb(0xb8cde6);
    value[462].c = rgb(0x757984);
}
void Screen::crown(float u, float v, float size, float tilt, C c) {
    auto p = [&](float a, float b) {
        return V(u + size * (a * cosf(tilt) - b * sinf(tilt)), v + size * (a * sinf(tilt) + b * cosf(tilt)));
    };
    V path[] = {p(-.36f, .21f), p(-.48f, -.33f), p(-.21f, -.12f), p(0, -.46f),
                p(.21f, -.12f), p(.48f, -.33f),  p(.36f, .21f)};
    dl->AddPolyline(path, 7, al(c), ImDrawFlags_Closed, size * .092f);
    for (auto pt : path)
        dot(pt.x, pt.y, size * .045f, c);
    dl->AddLine(p(-.36f, .43f), p(.36f, .43f), al(c), size * .085f);
}
void Screen::symbol(float a, float b, int i, C c) {
    if (!i) {
        ring(a, b, 5.6f, c);
        for (int k : {-1, 1}) {
            line(a + k * 3.5f, b, a + k * 7, b, c);
            line(a, b + k * 3.5f, a, b + k * 7, c);
        }
    }
    if (i == 1) {
        V p[] = {{a + 1, b - 6}, {a - 5, b + 1}, {a, b + 1}, {a - 1, b + 6}, {a + 5, b - 1}, {a, b - 1}};
        dl->AddPolyline(p, 6, al(c), ImDrawFlags_Closed, 1);
    }
    if (i == 2) {
        for (int k = -1; k <= 1; k += 2)
            for (int j = -1; j <= 1; j += 2)
                edge(a + 3 * k - 2, b + j * 3 - 2, 4, 4, c, 1);
    }
    if (i == 3) {
        ring(a, b, 4.7f, c);
        ring(a, b, 1.8f, c);
        for (int k = 0; k < 8; k++)
            dot(a + 5 * cosf(k * pi / 4), b + 5 * sinf(k * pi / 4), 1.25f, c);
    }
    if (i == 4) {
        line(a - 5, b - 4, a - 1, b, c);
        line(a - 1, b, a - 5, b + 4, c);
        line(a, b + 4, a + 5, b + 4, c);
    }
    if (i == 5) {
        dl->PathLineTo({a - 6, b});
        dl->PathBezierCubicCurveTo({a - 3, b - 6}, {a + 3, b - 6}, {a + 6, b});
        dl->PathBezierCubicCurveTo({a + 3, b + 6}, {a - 3, b + 6}, {a - 6, b});
        dl->PathStroke(al(c), ImDrawFlags_Closed, 1);
        ring(a, b, 1.8f, c);
    }
    if (i == 6)
        for (int k = -1; k < 2; k++) {
            float m = a + (k == 0 ? -2 : 2);
            line(a - 6, b + k * 4, m - 1, b + k * 4, c);
            line(m + 1, b + k * 4, a + 6, b + k * 4, c);
            ring(m, b + k * 4, 1.15f, c);
        }
}
void Screen::select(int page) {
    if (page == shown)
        return;
    shown = page;
    tab = page < 3 ? 0 : page - 2;
    if (tab == 0) {
        subtab = page;
        if (page == 1) {
            preview = true;
            value[111].on = true;
        }
    }
    tabAlpha = 0;
    editing = false;
    dismiss();
}
void Screen::nav() {
    crown(x + 96, y + 35, 26, 0, rgb(0x73a9f3));
    for (int k : {-1, 1})
        crown(x + 96 + k * 22, y + 54, 16, k * .16f, rgb(0x417cd8));
    line(x + 192, y + 6, x + 192, y + 576, fade(white, .065f));
    auto tabButton = [&](int id, float u, float v, float w, float h, int mark, const char *label,
                         bool active) {
        float t = hover(3300 + id, hot(u, v, w, h)), on = hover(3320 + id, active, 15);
        rect(u, v, w, h, mix(fade(rgb(0x303947), t * .42f), accent, on), 8);
        edge(u, v, w, h, fade(rgb(0x6e9ff1), .23f * std::max(t, on)), 8);
        C c = mix(muted(), ink(), std::max(t, on));
        symbol(u + 19, v + h / 2, mark, c);
        text(u + 38, v + h / 2, label, 12, c);
        return tap(u, v, w, h);
    };
    for (int i = 0; i < 5; i++)
        if (tabButton(i, x + 16, y + 150 + 50 * i, 160, 36, i, tabs[i], tab == i))
            select(i ? i + 2 : subtab);
    text(x + 209, y + 24, tabs[tab], 12, white, 0, 2);
    text(x + 209, y + 43, "triplecrone", 10.7f, sub());
    line(x + 277, y + 40, x + 280, y + 43, sub());
    line(x + 280, y + 43, x + 277, y + 46, sub());
    text(x + 290, y + 43, tab ? tabs[tab] : children[subtab], 10.7f, muted());
    if (!tab) {
        for (int i = 0; i < 3; i++)
            if (tabButton(6 + i, x + 209 + 204 * i, y + 64, 196, 34,
                          i == 0   ? 0
                          : i == 1 ? 5
                                   : 6,
                          children[i], subtab == i))
                select(i);
        line(x + 193, y + 114, x + 829, y + 114, fade(white, .05f));
    }
    rect(x + 779, y + 16, 34, 34,
         fade(rgb(0xbf514f), .12f + hover(3380, hot(x + 779, y + 16, 34, 34)) * .21f), 7);
    icon(x + 796, y + 33, 0xf2f5, 12, rgb(0xe59a9d));
    if (tap(x + 779, y + 16, 34, 34))
        close = true;
    for (int k = 0; k < 3; k++) {
        float u = x + 47 + 49 * k, v = y + 492;
        C c = fade(white, .24f + hover(3350 + k, hot(u - 13, v - 12, 26, 24)) * .62f);
        if (k == 0) {
            icon(u, v, 0xf11b, 16, c);
        }
        if (k == 1) {
            dot(u, v, 7.5f, c);
            icon(u, v, 0xf1d8, 8, back());
        }
        if (k == 2) {
            rect(u - 8, v - 5, 16, 11, c, 3);
            icon(u, v, 0xf04b, 5, back());
        }
        if (tap(u - 13, v - 12, 26, 24))
            tell(k == 0 ? "Discord" : k == 1 ? "Telegram" : "YouTube");
    }
    line(x + 24, y + 513, x + 168, y + 513, fade(white, .055f));
    profile(x + 40, y + 523, 34);
    text(x + 84, y + 531, "oni", 12, ink(), 0, 2);
    text(x + 84, y + 549, "24.09.2026", 10.6f, sub());
}
void Screen::card(int n, float a, float b, float &height) {
    const auto &c = cards[n];
    int id = 10 * n;
    std::string rows = c.rows;
    height = 53 + 29.f * (1 + std::count(rows.begin(), rows.end(), '|'));
    if (b > y + 566 || b + height < y + 56)
        return;
    rect(a, b, 287, height, fade(black, .045f), 8);
    edge(a, b, 287, height, fade(white, value[292].on ? .13f : .035f), 8);
    rect(a, b, 287, 38, accent, 8, ImDrawFlags_RoundCornersTop);
    clip(a, b, 287, 38);
    V points[32];
    for (int i = 0; i < 32; i++) {
        V p = {a + i * 9.5f + 6 * sinf(time * .44f + i * 47), b + 19 + 20 * sinf(i * 13.9f + time * .35f)};
        for (int j = std::max(0, i - 4); j < i; j++) {
            dl->AddLine(points[j], p, al(fade(black, .079f)), .8f);
            if (j == i - 2)
                dl->AddTriangleFilled(points[i - 1], points[j], p,
                                      al(fade(i % 2 ? rgb(0x422153) : rgb(0x006fed), .23f)));
        }
        points[i] = p;
        dot(p.x, p.y, 1.65f, fade(black, .32f));
        dot(p.x, p.y, .85f, fade(white, .28f));
    }
    pop();
    symbol(a + 19, b + 19, c.glyph, rgb(0xbed1eb));
    text(a + 34, b + 19, c.title, 12, ink());
    float tx = a + 36 + width(c.title);
    text(tx, b + 19, "(?)", 11, fade(white, .73f));
    if (hot(tx - 2, b + 6, 21, 26))
        tip = std::string("Configure ") + c.title;
    auto key = binding(id);
    float kw = width(key, 10.5f) + 12;
    rect(a + 237 - kw, b + 8, kw, 22, fade(white, value[id].key ? .08f : .025f), 4);
    if (value[id].key)
        edge(a + 237 - kw, b + 8, kw, 22, fade(white, .16f), 4);
    text(a + 237 - kw / 2, b + 19, key, 10.5f, value[id].key ? ink() : fade(white, .53f), .5f);
    if (tap(a + 237 - kw, b + 6, kw, 26))
        listen = id;
    if (hot(a + 245, b + 7, 32, 24))
        tip = value[id].on ? "Disable this feature" : "Enable this feature";
    toggle(id, a + 245, b + 19, true);
    float f = hover(3400 + n, !value[id].on, 15);
    bool allowed = can;
    can &= value[id].on;
    float base = alpha;
    alpha *= 1 - f * .67f;
    size_t begin = 0;
    int i = 0;
    while (begin < rows.size()) {
        size_t end = rows.find('|', begin);
        std::string label = rows.substr(begin + 1, end == std::string::npos ? end : end - begin - 1);
        char type = rows[begin];
        int k = id + i + 1;
        auto &v = value[k];
        float yy = b + 61 + i * 29;
        float t = hover(3500 + k, hot(a + 10, yy - 12, 269, 24) || v.on || held == k + 50);
        C inkC = mix(sub(), ink(), t);
        text(a + 14, yy, label, 12, inkC);
        if (type == 't') {
            if (tap(a + 10, yy - 12, 229, 24))
                v.on = !v.on;
            toggle(k, a + 245, yy);
        }
        if (type == 's') {
            text(a + 159, yy, num(v.v), 12, inkC, 1);
            slider(k, a + 165, yy, 110);
            if (k == 114 && held == k + 50)
                model.want = .68f + v.v * .007f;
        }
        if (type == 'm')
            combo(k, a + 151, yy - 11, 124, options(n), true);
        if (type == 'c') {
            rect(a + 245, yy - 10, 30, 20, v.c, 4);
            edge(a + 245, yy - 10, 30, 20, fade(white, .18f + .3f * t), 4);
            if (tap(a + 242, yy - 13, 36, 26))
                palette(k, mouse.x - 12, mouse.y + 9);
        }
        if (end == std::string::npos)
            break;
        begin = end + 1;
        i++;
    }
    alpha = base;
    can = allowed;
    if (f > .001f) {
        float yy = b + 19 + height / 2;
        rect(a, b + 38, 287, height - 38, fade(rgb(0x090b0f), .47f * f), 7);
        symbol(a + 143, yy - 23, 6, fade(muted(), f));
        text(a + 143, yy + 2, "Enable the main feature", 11, fade(ink(), f), .5f);
        text(a + 143, yy + 20, "to access additional settings.", 11, fade(muted(), f), .5f);
    }
}
void Screen::panels() {
    float by = y + (tab ? 63 : 130), vh = y + 567 - by;
    float maxH = 0, h[2]{};
    clip(x + 206, by, 608, vh);
    if (hot(x + 206, by, 608, vh) && !ImGui::GetIO().KeyCtrl)
        goal[shown] -= ImGui::GetIO().MouseWheel * 84.f;
    for (int i = 0; i < int(std::size(cards)); i++)
        if (cards[i].page == shown) {
            int col = cards[i].col;
            float height;
            card(i, x + 208 + 297 * col, by + h[col] - scroll[shown] + 14 * (1 - tabAlpha), height);
            h[col] += height + 10;
            maxH = std::max(maxH, h[col] - 10);
        }
    pop();
    float limit = std::max(0.f, maxH - vh), bar = std::min(vh, vh * vh / maxH);
    if (limit > 0) {
        rect(x + 810, by, 2, vh, fade(white, .03f), 1);
        rect(x + 810, by + scroll[shown] / limit * (vh - bar), 2, bar, fade(accent, .65f), 1);
        tap(x + 805, by, 12, vh, 2);
        if (held == 2)
            goal[shown] = (mouse.y - by - bar / 2) / (vh - bar) * limit;
    }
    goal[shown] = std::clamp(goal[shown], 0.f, limit);
    chase(scroll[shown], goal[shown], 17);
    auto shadow = al(fade(rgb(0x090a0f), .91f)), empty = shadow & 0xffffff;
    if (scroll[shown] > 2)
        dl->AddRectFilledMultiColor({x + 206, by}, {x + 810, by + 20}, shadow, shadow, empty, empty);
    if (scroll[shown] < limit - 2)
        dl->AddRectFilledMultiColor({x + 206, by + vh - 20}, {x + 810, by + vh}, empty, empty, shadow,
                                    shadow);
}

void Screen::editor() {
    float u = x + 209, v = y + 64;
    rect(u, v, 602, 448, fade(rgb(0x0e0f15), .9f), 6);
    line(u + 40, v + 10, u + 40, v + 441, fade(white, .04f));
    if (tap(u, v, 602, 448))
        editing = true;
    if (editing) {
        ImGui::SetNextWindowPos({u + 43, v});
        ImGui::SetNextWindowSize({558, 448});
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0, 0});
        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0, 0, 0, 0));
        ImGui::Begin("##local", nullptr,
                     ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoMove |
                         ImGuiWindowFlags_NoSavedSettings);
        if (ImGui::IsWindowAppearing())
            ImGui::SetKeyboardFocusHere();
        ImGui::PushFont(fonts[5]);
        ImGui::InputTextMultiline("##buffer", codeText, sizeof codeText, {558, 448},
                                  ImGuiInputTextFlags_AllowTabInput);
        ImGui::PopFont();
        if (!ImGui::IsItemActive() && !ImGui::IsWindowAppearing())
            editing = false;
        ImGui::End();
        ImGui::PopStyleColor();
        ImGui::PopStyleVar();
        return;
    }
    clip(u, v, 602, 448);
    std::string source(codeText);
    size_t pos = 0;
    for (int k = 1; pos <= source.size() && k <= 25; k++) {
        auto e = source.find('\n', pos);
        auto row = source.substr(pos, e - pos);
        float yy = v + 16 + 17.7f * (k - 1);
        text(u + 28, yy, num(float(k)), 10.8f, sub(), 1);
        bool comment = row.find("--") == 0;
        float xx = u + 51;
        for (size_t i = 0; i < row.size();) {
            size_t start = i;
            bool str = row[i] == '"';
            if (str) {
                i++;
                while (i < row.size() && row[i++] != '"') {
                }
            } else if (isalpha((unsigned char)row[i])) {
                while (i < row.size() && isalpha((unsigned char)row[i]))
                    i++;
            } else
                i++;
            auto token = row.substr(start, i - start);
            bool keyword = token == "local" || token == "if" || token == "then" || token == "function" ||
                           token == "return" || token == "end" || token == "true" || token == "print" ||
                           token == "not";
            text(xx, yy, token, 10.8f,
                 comment   ? sub()
                 : str     ? rgb(0xb9dcca)
                 : keyword ? rgb(0x98b9fa)
                           : muted());
            xx += width(token, 10.8f);
        }
        if (e == std::string::npos)
            break;
        pos = e + 1;
    }
    pop();
    const char *labels[] = {"Execute", "Stop", "Reload file", "Clear"};
    int icons[] = {0xf04b, 0xf04d, 0xf07c, 0xf2ed};
    for (int i = 0; i < 4; i++)
        if (button(75 + i, u + 153 * i, y + 526, 144, 40, labels[i], i == 0, icons[i])) {
            if (i == 0) {
                modal = 1;
                veil = 0;
            }
            if (i == 1)
                tell("Stopped");
            if (i == 2)
                strcpy_s(codeText, script);
            if (i == 3)
                codeText[0] = 0;
        }
}
void Screen::dialog() {
    if (!modal)
        return;
    can = true;
    alpha = 1;
    chase(veil, 1, 15);
    blurUnder(x, y, 828, 582, 9, veil);
    alpha = veil;
    float u = x + 255, v = y + 188 - 390 * (1 - veil);
    clip(x, y, 828, 582);
    rect(u, v, 318, 198, fade(rgb(0x0a0b11), .92f), 7);
    if (modal == 1) {
        line(u + 143, v + 37, u + 154, v + 48, rgb(0x50b891), 4);
        line(u + 154, v + 48, u + 176, v + 25, rgb(0x50b891), 4);
        text(u + 159, v + 87, "Operation Successful!", 12, white, .5f);
        text(u + 159, v + 109, "The requested action has been successfully", 11.6f, sub(), .5f);
        text(u + 159, v + 124, "executed. You can now proceed to the next step.", 11.6f, sub(), .5f);
    } else {
        ring(u + 159, v + 38, 20, rgb(0xe56860), 4);
        text(u + 159, v + 38, "!", 24, rgb(0xe56860), .5f, 3);
        text(u + 159, v + 87, "An Error Occurred!", 12, white, .5f);
        text(u + 159, v + 109, "The requested action could not be completed.", 11.6f, sub(), .5f);
        text(u + 159, v + 124, "Please verify your settings and try again.", 11.6f, sub(), .5f);
    }
    if (button(95, u + 15, v + 147, 140, 36, "Next", true)) {
        modal = modal == 1 ? 2 : 1;
        veil = 0;
    }
    if (button(96, u + 163, v + 147, 140, 36, "Close"))
        modal = 0;
    pop();
}
void Screen::overlay() {
    if (!value[300].on)
        return;
    float old = alpha;
    alpha *= .2f + .8f * value[304].v / 100;
    for (int k = 0; k < 3; k++) {
        if (!value[303 - k].on)
            continue;
        if (held == 4 + k) {
            hud[k].x = std::clamp(hud[k].x + delta.x, 0.f, W - (k ? 248.f : 365.f));
            hud[k].y = std::clamp(hud[k].y + delta.y, 0.f, H - (k ? 150.f : 34.f));
        }
        float a = hud[k].x, b = hud[k].y, w = k ? 248 : 365;
        int count = 0;
        if (k == 1)
            for (int z = 0; z < 32; z++)
                if (value[10 * z].key)
                    count++;
        float h = k == 0 ? 34 : k == 1 ? 70 + 25 * std::max(0, count - 1) : 70;
        a = std::clamp(a, insetX(), W - w - insetX());
        b = std::clamp(b, insetY(), H - h - insetY());
        region(a, b, w, h);
        tap(a, b, w, 33, 4 + k);
        rect(a, b, w, h, fade(rgb(0x090b11), .86f), 8);
        if (k == 0) {
            crown(a + 17, b + 16, 12, 0, rgb(0x79a3ff));
            float off = 42;
            for (int i = 0; i < 4; i++) {
                auto mask = value[305].item;
                if (mask && !(mask & (1 << ((i + 3) % 4))))
                    continue;
                int codes[] = {0xf1d8, 0xf3fd, 0xf1eb, 0xf017};
                std::string label[] = {"oni", num(ImGui::GetIO().Framerate) + "fps", "27ms", "10:38 PM"};
                icon(a + off + 8, b + 17, codes[i], 10, accent);
                text(a + off + 18, b + 17, label[i], 10.7f, ink());
                off += i == 0 ? 112 : 76;
            }
        } else {
            rect(a, b, w, 32, fade(value[307].c, .82f), 8, ImDrawFlags_RoundCornersTop);
            text(a + 12, b + 16, k == 1 ? "Hotkeys" : "Online Admins", 12, ink());
            if (k == 2)
                text(a + 12, b + 53, "No admins online", 11, muted());
            else {
                int m = 0;
                for (int z = 0; z < 32; z++)
                    if (value[z * 10].key) {
                        text(a + 12, b + 51 + m * 25, cards[z].title, 11, ink());
                        text(a + w - 12, b + 51 + m * 25, binding(z * 10), 11, muted(), 1);
                        m++;
                    }
                if (!m)
                    text(a + 12, b + 52, "No active hotkeys", 11, muted());
            }
        }
    }
    alpha = old;
}
void Screen::draw() {
    begin();
    tip.clear();
    if (can && ImGui::IsKeyPressed(ImGuiKey_Insert, false) && !editing) {
        hidden = !hidden;
        dismiss();
    }
    if (modal)
        can = false;
    if (can && !editing && !hidden)
        for (int k = 0; k < 32; k++) {
            auto &v = value[10 * k];
            if (v.key && ImGui::IsKeyPressed(ImGuiKey(v.key), false))
                v.on = !v.on;
        }
    accent = value[267].c;
    overlay();
    reveal = sat(reveal + (hidden ? -dt : dt) / .34f);
    hide = smooth(reveal);
    if (hide < .004f)
        return;
    move(828, 582);
    float widthView = 828 + 256 * chase(drawer, shown == 1 && preview && value[110].on && value[111].on ? 1.f : 0.f, 12);
    if (x + widthView > W - insetX())
        x = W - insetX() - widthView;
    region(x, y, widthView, 582);
    alpha = hide * (.35f + .65f * value[264].v / 100.f);
    auto base = alpha;
    float end = x + widthView;
    V polygon[] = {{x + 16, y},         {x + 150, y},       {x + 158, y + 7},   {x + 185, y + 7},
                   {x + 192, y},        {end - 16, y},      {end, y + 16},      {end, y + 566},
                   {end - 16, y + 582}, {x + 192, y + 582}, {x + 184, y + 575}, {x + 150, y + 575},
                   {x + 142, y + 582},  {x + 16, y + 582},  {x, y + 566},       {x, y + 16}};
    C bg = mix(rgb(0x080a10), value[268].c, (value[268].c == rgb(0x6a91e3) ? 0 : .12f));
    dl->AddConcavePolyFilled(polygon, 16, al(fade(bg, .942f)));
    dl->AddPolyline(polygon, 16, al(fade(white, .075f)), ImDrawFlags_Closed, 1);
    alpha *= modal ? .84f : 1;
    nav();
    chase(tabAlpha, 1, 16);
    alpha *= tabAlpha;
    if (tab != 4)
        panels();
    else
        editor();
    alpha = base;
    if (drawer > .01f) {
        clip(x + 829, y, 256 * drawer, 582);
        float a = x + 829;
        alpha *= drawer;
        line(a, y + 4, a, y + 577, fade(white, .06f));
        text(a + 24, y + 32, "ESP Preview", 12, ink());
        for (int j : {-1, 1})
            line(a + 220, y + 32 + j * 4, a + 228, y + 32 - j * 4, sub());
        if (tap(a + 210, y + 18, 28, 28)) {
            preview = false;
            value[111].on = false;
        }
        const bool custom = value[60].on && value[61].on;
        auto enabled = [&](int key, int bit) { return !custom || value[key].on || (value[65].item & bit); };
        model.draw(*this, a + 117, y + 290, enabled(62, 4), enabled(63, 2), enabled(72, 16),
                   enabled(73, 32), value[113].on && enabled(81, 8), value[70].on && value[71].on,
                   value[112].on || (value[65].item & 1) ? 1 : 2, value[462].c, 460);
        value[114].v = roundf((model.want - .68f) / .007f);
        pop();
    }
    alpha = base;
    if (shown == 1 && !preview && value[111].on)
        preview = true;
    if (tip.size() && value[262].on) {
        float w = width(tip) + 22, a = std::min(mouse.x + 12, W - w), b = mouse.y + 12;
        region(a, b, w, 30);
        rect(a, b, w, 30, fade(back(), .93f), 5);
        text(a + 11, b + 15, tip, 11.6f, ink());
    }
    if (!modal && popup == Popup::none) {
        if (!editing) {
            tap(x, y, 828, 59, 1);
            tap(x, y + 60, 192, 517, 1);
        }
    }
    floating();
    dialog();
    toast();
}
} // namespace studio
