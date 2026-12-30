#pragma once
#include "draw.hpp"
namespace studio {
enum class Popup { none, list, colour, bind };
struct Value {
    bool on = false;
    float v = 50;
    int item = 0;
    C c = rgb(0x1445a1);
    int key = 0;
    bool hold = false, show = true;
};
struct Controls : Surface {
    using Surface::Surface;
    std::array<Value, 512> value{};
    Popup popup = Popup::none;
    int owner = -1, listen = -1;
    float px = 0, py = 0, pw = 0, ph = 0, opening = 0;
    std::vector<std::string> opts;
    bool closing = false;
    bool multi = false, expanded = false, editHex = false;
    float hue = 0, satn = 0, val = 1, opacity = 1;
    char hex[16]{};
    std::string message;
    float notice = 0;
    void tell(std::string s) {
        notice = 2.2f;
        message = std::move(s);
    }
    void begin() {
        init();
        can = can && popup == Popup::none && listen < 0;
        if (ImGui::IsKeyPressed(ImGuiKey_Escape, false)) {
            if (popup != Popup::none || listen >= 0)
                dismiss();
            else
                close = true;
        }
        if (listen >= 0) {
            for (int k = ImGuiKey_NamedKey_BEGIN; k < ImGuiKey_MouseLeft; k++) {
                if (ImGui::IsKeyPressed((ImGuiKey)k, false)) {
                    value[listen].key = k == ImGuiKey_Backspace || k == ImGuiKey_Delete ? 0 : k;
                    listen = -1;
                    break;
                }
            }
        }
        if (ImGui::GetIO().KeyCtrl && ImGui::GetIO().MouseWheel)
            zoom = std::clamp(zoom + .05f * ImGui::GetIO().MouseWheel, .75f, 1.25f);
        chase(scale, zoom, 14);
    }
    void dismiss() {
        closing = false;
        popup = Popup::none;
        listen = -1;
        owner = -1;
        editHex = false;
        expanded = false;
    }
    std::string binding(int i) {
        if (listen == i)
            return "...";
        auto k = value[i].key;
        if (!k)
            return "n/a";
        if (!noir) {
            if (k == ImGuiKey_LeftCtrl)
                return "LCONTROL";
            if (k == ImGuiKey_LeftShift)
                return "LSHIFT";
            if (k == ImGuiKey_LeftAlt)
                return "LMENU";
        }
        return ImGui::GetKeyName((ImGuiKey)k);
    }
    void trigger(Popup p, int id, float a, float b, float w, float h) {
        popup = p;
        owner = id;
        px = std::clamp(a, 6.f + insetX(), W - w - 6 - insetX());
        py = std::clamp(b, 6.f + insetY(), H - h - 6 - insetY());
        pw = w;
        ph = h;
        opening = 0;
        closing = false;
        can = false;
        press = false;
        right = false;
        editHex = false;
        expanded = false;
    }
    void palette(int id, float a, float b) {
        auto c = ImGui::ColorConvertU32ToFloat4(value[id].c);
        ImGui::ColorConvertRGBtoHSV(c.x, c.y, c.z, hue, satn, val);
        opacity = c.w;
        trigger(Popup::colour, id, a, b, noir ? 192 : 154, noir ? 190 : 226);
    }
    bool toggle(int id, float a, float b, bool head = false) {
        auto &v = value[id];
        bool changed = false;
        float w = noir ? 34 : 30, h = noir ? 20 : 18;
        bool hvr = hot(a - 3, b - h / 2 - 3, w + 6, h + 6);
        if (tap(a - 3, b - h / 2 - 3, w + 6, h + 6)) {
            v.on = !v.on;
            changed = true;
        }
        float e = hover(id, v.on, 21), t = hover(512 + id, hvr);
        C off = noir ? fade(ink(), .13f) : head ? fade(black, .5f) : fade(white, .104f);
        C on = noir ? fade(ink(), .19f) : (head ? rgb(0x6498f6) : accent);
        rect(a, b - h / 2, w, h, mix(mix(off, on, e), fade(white, .36f), t * .28f), h / 2);
        if (head || hvr)
            edge(a, b - h / 2, w, h, fade(white, .14f + .16f * t), h / 2);
        float cx = a + (noir ? 10 : 9) + (w - h) * e;
        if (noir && e > 0)
            glow(cx, b, 7, fade(ink(), e * .47f));
        dot(cx, b, (noir ? 7 : 6) + .45f * t, mix(fade(ink(), .45f), ink(), e));
        return changed;
    }
    void slider(int id, float a, float b, float w, float lo = 0, float hi = 100) {
        auto &v = value[id].v;
        tap(a - 4, b - 8, w + 8, 16, id + 50);
        if (held == id + 50)
            v = roundf(lo + (hi - lo) * sat((mouse.x - a) / w));
        float t = hover(1024 + id, held == id + 50 || hot(a - 4, b - 9, w + 8, 18));
        float &f = anim[1536 + id];
        if (!anim[2048 + id]) {
            anim[2048 + id] = 1;
            f = v;
        }
        chase(f, v, 33);
        float l = (w - 7) * sat((f - lo) / (hi - lo)) + 3.5f;
        rect(a, b - 2, w, 4, noir ? fade(black, .58f) : fade(white, .055f), 2);
        if (noir) {
            rect(a, b - 2, l, 4, ink(), 1);
            glow(a + l, b, 4, fade(white, .32f));
        } else
            rect(a, b - 2, l, 4, fade(white, .04f + t * .07f), 2);
        dot(a + l, b, (noir ? 4.7f : 2.9f) + t, ink());
        if (noir)
            dot(a + l, b, 2.4f, back());
    }
    bool button(int id, float a, float b, float w, float h, const std::string &label, bool selected = false,
                int symbol = 0) {
        float e = hover(2800 + id, hot(a, b, w, h));
        bool pressed = tap(a, b, w, h);
        C c = selected ? (noir ? ink() : accent) : fade(ink(), .018f + .085f * e);
        C txt = selected && noir ? back() : ink();
        float r = noir ? 4 : 8;
        rect(a, b, w, h, c, r);
        edge(a, b, w, h, fade(ink(), .075f + .16f * e), r);
        float u = a + w / 2 + (symbol ? 9 : 0), v = b + h / 2;
        if (symbol)
            icon(u - width(label) / 2 - 12, v, symbol, 11, txt);
        text(u, v, label, 12, txt, .5f);
        return pressed;
    }
    void combo(int id, float a, float b, float w, std::vector<std::string> choices, bool many = false) {
        if (choices.empty())
            return;
        auto &v = value[id];
        std::string txt;
        if (many) {
            int n = 0;
            for (size_t k = 0; k < choices.size(); k++)
                if (v.item & (1 << k)) {
                    if (n < 2)
                        txt += (n ? ", " : "") + choices[k];
                    else {
                        txt += ", ...";
                        break;
                    }
                    n++;
                }
            if (!n)
                txt = "None";
        } else
            txt = choices[std::clamp(v.item, 0, int(choices.size()) - 1)];
        float h = noir ? 28 : 22;
        bool opened = popup == Popup::list && owner == id;
        float q = hover(3850 + id % 240, opened || hot(a, b, w, h), 18);
        rect(a, b, w, h, fade(ink(), (noir ? .009f : .042f) + q * .06f), 4);
        edge(a, b, w, h, fade(ink(), .10f + q * .17f), 4);
        clip(a, b, w - 22, h);
        text(a + (noir ? 12 : 8), b + h / 2, txt, noir ? 12 : 10.7f, opened || noir ? ink() : sub());
        pop();
        arrow(a + w - 14, b + h / 2, 1 - 2 * q * float(opened), muted());
        if (tap(a, b, w, h)) {
            float hh = (noir ? 38 : 26) * choices.size() + (noir ? 16 : 2);
            trigger(Popup::list, id, a, b + h + hh > H - 6 ? b - hh - 2 : b + h + (noir ? 5 : -1), w, hh);
            opts = std::move(choices);
            multi = many;
        }
    }
    C hsv(float h, float s, float v, float a = 1) {
        float r, g, b;
        ImGui::ColorConvertHSVtoRGB(h, s, v, r, g, b);
        return ImGui::ColorConvertFloat4ToU32({r, g, b, a});
    }
    std::string code(C c) {
        char s[16];
        snprintf(s, sizeof s, "%02X%02X%02X%02X", c & 255, (c >> 8) & 255, (c >> 16) & 255, c >> 24);
        return s;
    }
    void colourWindow() {
        int id = owner;
        auto &color = value[id].c;
        float u = px + 16, w = pw - 32, cy = py + 73, bar = py + (noir ? 114 : 152);
        auto grad = [&](float a, float b, float width, float height, C tl, C tr, C br, C bl) {
            dl->AddRectFilledMultiColor({a, b}, {a + width, b + height}, al(tl), al(tr), al(br), al(bl));
        };
        if (noir) {
            grad(px + 1, py + 1, pw - 2, 94, white, hsv(hue, 1, 1), hsv(hue, 1, 1), white);
            grad(px + 1, py + 1, pw - 2, 94, fade(black, 0), fade(black, 0), black, black);
            tap(px, py, pw, 96, 610);
            if (held == 610) {
                satn = sat((mouse.x - px) / pw);
                val = 1 - sat((mouse.y - py) / 95);
            }
            ring(px + satn * pw, py + 95 * (1 - val), 5, val > .6f ? black : white, 2);
        } else {
            float cx = px + 77;
            for (int i = 0; i < 120; i++) {
                auto p = [&](float j) { return V(cx + 61 * cosf(j * pi / 60), cy - 61 * sinf(j * pi / 60)); };
                dl->PrimReserve(3, 3);
                ImVec2 uv = ImGui::GetFontTexUvWhitePixel();
                dl->PrimVtx({cx, cy}, uv, al(hsv(0, 0, val)));
                dl->PrimVtx(p(float(i)), uv, al(hsv(i / 120.f, 1, val)));
                dl->PrimVtx(p(float(i + 1)), uv, al(hsv((i + 1) / 120.f, 1, val)));
            }
            tap(cx - 61, cy - 61, 122, 122, 610);
            if (held == 610) {
                float dx = mouse.x - cx, dy = cy - mouse.y;
                hue = fmodf(1 + atan2f(dy, dx) / (2 * pi), 1);
                satn = sat(hypotf(dx, dy) / 61);
            }
            ring(cx + satn * 61 * cosf(hue * 2 * pi), cy - satn * 61 * sinf(hue * 2 * pi), 5, white, 1.6f);
        }
        for (int k = 0; k < 12; k++) {
            auto c = hsv(k / 12.f, 1, 1), d = hsv((k + 1) / 12.f, 1, 1);
            grad(u + w * k / 12, bar - 3, w / 12 + 1, 6, c, d, d, c);
        }
        float second = bar + (noir ? 14 : 20);
        grad(u, second - 3, w, 6, black, white, white, black);
        tap(u - 3, bar - 7, w + 6, 14, 611);
        tap(u - 3, second - 7, w + 6, 14, 612);
        if (held == 611)
            hue = sat((mouse.x - u) / w);
        if (held == 612)
            (noir ? opacity : val) = sat((mouse.x - u) / w);
        for (int k = 0; k < 2; k++) {
            float xx = u + w * (k ? (noir ? opacity : val) : hue), yy = k ? second : bar;
            dot(xx, yy, noir ? 6 : 4, white);
            ring(xx, yy, noir ? 6 : 4, fade(black, .4f), 1.5f);
        }
        color = hsv(hue, satn, val, opacity);
        float bottom = py + ph - 22;
        if (!editHex)
            snprintf(hex, sizeof hex, "%s", code(color).c_str());
        rect(u - 5, bottom - 13, w + 10, 26, fade(ink(), .035f), 4);
        if (tap(u - 5, bottom - 13, w - 9, 26)) {
            editHex = true;
            hex[0] = 0;
        }
        if (editHex) {
            auto &io = ImGui::GetIO();
            for (auto c : io.InputQueueCharacters)
                if (c < 128 && isxdigit(c) && strlen(hex) < 8) {
                    size_t k = strlen(hex);
                    hex[k] = char(toupper(c));
                    hex[k + 1] = 0;
                }
            if (ImGui::IsKeyPressed(ImGuiKey_Backspace) && strlen(hex))
                hex[strlen(hex) - 1] = 0;
            if (ImGui::IsKeyPressed(ImGuiKey_Enter) || strlen(hex) == 8) {
                unsigned z = 0;
                if ((strlen(hex) == 6 || strlen(hex) == 8) && sscanf(hex, "%x", &z) == 1) {
                    if (strlen(hex) == 8) {
                        opacity = (z & 255) / 255.f;
                        z >>= 8;
                    }
                    ImGui::ColorConvertRGBtoHSV((z >> 16) / 255.f, ((z >> 8) & 255) / 255.f,
                                                (z & 255) / 255.f, hue, satn, val);
                }
                editHex = false;
            }
        }
        text(u + 3, bottom, (noir ? "#" : "") + std::string(hex) + (editHex ? "|" : ""), 10.5, ink());
        icon(u + w - 8, bottom, 0xf24d, 11, muted());
        if (tap(u + w - 19, bottom - 12, 23, 24))
            ImGui::SetClipboardText(code(color).c_str());
    }
    void floating() {
        if (popup == Popup::none)
            return;
        can = true;
        region(px, py, pw, ph);
        if ((press || right) && !over(px, py, pw, ph)) {
            closing = true;
            press = right = false;
        }
        if (closing) {
            can = false;
            if (opening < .05f) {
                dismiss();
                return;
            }
        }
        auto a = alpha;
        chase(opening, closing ? 0.f : 1.f, closing ? 32.f : 24.f);
        alpha *= opening;
        shade(px, py, pw, ph, 8, .35f);
        if (popup == Popup::bind)
            blurUnder(px, py, pw, ph, 8, .92f);
        clip(px - 1, py - 1, pw + 2, (ph + 2) * opening);
        rect(px, py, pw, ph, fade(noir ? back() : rgb(0x18181b), .976f), noir ? 8 : 4);
        edge(px, py, pw, ph, fade(ink(), .11f), noir ? 8 : 4);
        if (popup == Popup::colour)
            colourWindow();
        else if (popup == Popup::list) {
            float h = noir ? 38 : 26;
            for (int i = 0; i < int(opts.size()); i++) {
                float b = py + (noir ? 8 : 1) + h * i;
                auto &item = value[owner].item;
                bool yes = multi ? (item & (1 << i)) != 0 : item == i;
                float t = hover(3700 + i, hot(px, b, pw, h));
                rect(px + 4, b, pw - 8, h, fade(ink(), t * .055f + (yes && noir ? .08f : 0)), 3);
                text(px + (noir ? 16 : 8), b + h / 2, opts[i], noir ? 12 : 11, yes ? ink() : sub());
                if (yes) {
                    if (noir)
                        icon(px + pw - 20, b + h / 2, 0xf00c, 11, ink());
                    else
                        dot(px + pw - 14, b + h / 2, 2, accent);
                }
                if (tap(px, b, pw, h)) {
                    if (multi)
                        item ^= 1 << i;
                    else {
                        item = i;
                        closing = true;
                        break;
                    }
                }
            }
        } else {
            auto &v = value[owner];
            float u = px + 16;
            rect(u, py + 16, pw - 32, 40, fade(ink(), .065f), 4);
            icon(u + 16, py + 36, 0xf11c, 11, sub());
            text(u + 36, py + 36, v.key || listen >= 0 ? binding(owner) : "Not assigned", 12, ink());
            dots(px + pw - 34, py + 36, ink());
            if (tap(px + pw - 58, py + 16, 42, 40))
                expanded = !expanded;
            if (tap(u, py + 16, pw - 75, 40))
                listen = owner;
            chase(ph, expanded ? 272 : 72, 22);
            if (expanded) {
                if (button(801, u, py + 68, 120, 30, "Toggle", !v.hold))
                    v.hold = false;
                if (button(802, u + 128, py + 68, 120, 30, "Hold", v.hold))
                    v.hold = true;
                text(u + 8, py + 125, "Show in binds", 12, muted());
                rect(u + 218, py + 116, 29, 18, fade(ink(), .11f), 9);
                dot(u + 227 + 11 * v.show, py + 125, 6, v.show ? ink() : sub());
                if (tap(u, py + 111, 248, 28))
                    v.show = !v.show;
                text(u, py + 160, "Settings", 10, sub());
                text(u, py + 189, "Mode", 12, ink());
                text(u + 244, py + 189, v.hold ? "Hold" : "Toggle", 12, muted(), 1);
                if (button(803, u, py + 215, 248, 34, "Clear binding")) {
                    v.key = 0;
                    listen = -1;
                }
            }
        }
        pop();
        alpha = a;
    }
    void toast() {
        if (notice > 0) {
            notice -= dt;
            float w = width(message) + 36;
            float a = alpha;
            alpha *= sat(notice * 5);
            region(W / 2 - w / 2, H - 74 - insetY(), w, 36);
            rect(W / 2 - w / 2, H - 74 - insetY(), w, 36, back(), 8);
            edge(W / 2 - w / 2, H - 74 - insetY(), w, 36, fade(ink(), .16f), 8);
            text(W / 2, H - 56 - insetY(), message, 12, ink(), .5f);
            alpha = a;
        }
    }
};
} // namespace studio