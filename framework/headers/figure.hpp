#pragma once
#include "../widgets/controls.hpp"
namespace studio {
struct Figure {
    float yaw = 0, target = 0, size = 1, want = 1;
    V offset[6]{};
    int rows[4] = {-1, 2, 1, -2};
    int draggingLabel = -1;
    int side[2] = {-1, 1};
    float poseX = 0;
    void reset() {
        yaw = target = 0;
        want = 1;
    }
    void labels() {
        for (auto &v : offset)
            v = {};
        rows[0] = -1;
        rows[1] = 2;
        rows[2] = 1;
        rows[3] = -2;
        draggingLabel = -1;
        side[0] = -1;
        side[1] = 1;
    }
    void draw(Controls &s, float cx, float cy, bool name, bool hp, bool armour, bool weapon, bool distance,
              bool bones, int box, C colour, int base) {
        float co = cosf(yaw), si = sinf(yaw);
        if (s.hot(cx - 112, cy - 203, 224, 406) && !ImGui::GetIO().KeyCtrl) {
            auto wheel = ImGui::GetIO().MouseWheel;
            want = std::clamp(want + wheel * .095f, .68f, 1.38f);
        }
        s.chase(size, want, 14);
        s.chase(yaw, target, 20);
        float z = size * (noir ? 1.09f : 1.06f), h = 188 * z;
        const float lift = .6f * sinf(s.time * 2.35f);
        auto texture = s.effect.project(s.effect.mesh, yaw, lift);
        s.dl->AddImage(texture, {cx - 67.5f * z, cy - 100 * z}, {cx + 67.5f * z, cy + 100 * z}, {0, 0},
                       {1, 1}, s.al(white));
        auto anchor = [&](float x, float y, float depth = 0) {
            return V(cx + (x * co + depth * si) * z, cy + (y - 94 - lift * sat((98 - y) / 58)) * z);
        };
        float w = (noir ? 128 : 135) * z * (.41f + .59f * fabsf(co));
        float l = cx - w * .5f, r = cx + w * .5f, t = cy - h * .5f - 10, b = cy + h * .5f + 10;
        if (noir && box == 1)
            s.edge(l - 1, t - 1, w + 2, b - t + 2, fade(white, .36f), 0, 1.3f);
        if (box == 1)
            s.edge(l, t, w, b - t, colour, noir ? 0 : 3, noir ? 1.8f : 1);
        if (box == 0)
            for (float a : {l, r})
                for (float d : {t, b}) {
                    s.line(a, d, a + (a == l ? 1 : -1) * w * .2f, d, fade(white, .46f), 3.2f);
                    s.line(a, d, a, d + (d == t ? 1 : -1) * (b - t) * .13f, fade(white, .46f), 3.2f);
                    s.line(a, d, a + (a == l ? 1 : -1) * w * .2f, d, colour, 1.7f);
                    s.line(a, d, a, d + (d == t ? 1 : -1) * (b - t) * .13f, colour, 1.7f);
                }
        if (bones) {
            auto seg = [&](V a, V b) {
                s.line(a.x, a.y, b.x, b.y, fade(white, .72f), 3);
                s.line(a.x, a.y, b.x, b.y, colour, 1.6f);
            };
            seg(anchor(0, 14, 2), anchor(0, 89));
            for (float d : {-1.f, 1.f}) {
                seg(anchor(0, 31), anchor(19 * d, 32));
                seg(anchor(19 * d, 32), anchor(38 * d, 60, -1));
                seg(anchor(38 * d, 60, -1), anchor(52 * d, 83, 2));
                seg(anchor(0, 89), anchor(9 * d, 96));
                seg(anchor(9 * d, 96), anchor(11 * d, 131, 2));
                seg(anchor(11 * d, 131, 2), anchor(12 * d, 178));
            }
        }
        std::string words[] = {noir ? "oni" : "Terry", noir ? "Pistol" : "Unarmed", "25 m", "100 HP"};
        bool shown[] = {name, weapon, distance, hp};
        auto dock = [&](int row) { return row < 0 ? t - 17 + 22 * (row + 1) : b + 29 + 22 * (row - 1); };
        if (draggingLabel >= 0 && !s.down) {
            int k = draggingLabel;
            draggingLabel = -1;
            if (std::abs(s.mouse.x - cx) < 54) {
                for (int slot : {-2, -1, 1, 2, 3}) {
                    if (std::abs(s.mouse.y - dock(slot)) > 12)
                        continue;
                    for (int j = 0; j < 4; ++j)
                        if (j != k && rows[j] == slot) {
                            rows[j] = rows[k];
                            offset[j] = {};
                        }
                    rows[k] = slot;
                    offset[k] = {};
                    break;
                }
            }
        }
        for (int i = 0; i < 4; i++)
            if (shown[i]) {
                auto &shift = offset[i];
                float a = cx + shift.x, yy = dock(rows[i]) + shift.y;
                float ww = s.width(words[i], 11) + 10;
                if (s.hot(a - ww / 2, yy - 9, ww, 18) || s.held == 650 + i)
                    s.edge(a - ww / 2, yy - 9, ww, 18, s.accent, 3);
                s.text(a + 1, yy + 1, words[i], 11, fade(black, .68f), .5f);
                s.text(a, yy, words[i], 11, i == 0 || noir ? white : rgb(0xd0d8e6), .5f);
                if (s.tap(a - ww / 2, yy - 9, ww, 18, 650 + i))
                    draggingLabel = i;
                if (s.held == 650 + i) {
                    shift.x = std::clamp(s.mouse.x - cx, -103.f, 103.f);
                    shift.y = std::clamp(s.mouse.y, cy - 209, cy + 218) - dock(rows[i]);
                }
                if (s.right && s.hot(a - ww / 2, yy - 9, ww, 18)) {
                    shift = {};
                    s.right = false;
                }
            }
        for (int i = 0; i < 2; i++)
            if (i ? armour : hp) {
                bool vertical = noir || !i;
                float ax = vertical ? (side[i] > 0 ? r + 12 : l - 12) : l, by = vertical ? t : b + 10;
                if (!noir && i == 0)
                    ax = r + 14;
                if (!noir) {
                    ax += offset[4 + i].x;
                    by += offset[4 + i].y;
                }
                float bw = vertical ? 4 : w, bh = vertical ? b - t : 4;
                if (noir && i)
                    by += bh * .25f, bh *= .75f;
                s.rect(ax - 1, by - 1, bw + 2, bh + 2, fade(black, .5f), 2);
                s.rect(ax, by, bw, bh, noir ? white : s.value[base + i].c, 1.5f);
                if (!noir && s.hot(ax - 5, by - 5, bw + 10, bh + 10))
                    s.edge(ax - 3, by - 3, bw + 6, bh + 6, s.accent, 3);
                if (s.hot(ax - 5, by - 5, bw + 10, bh + 10) && s.right && !noir) {
                    s.palette(base + i, s.mouse.x, s.mouse.y);
                    s.right = false;
                }
                s.tap(ax - 5, by - 5, bw + 10, bh + 10, 655 + i);
                if (s.held == 655 + i) {
                    if (noir) {
                        side[i] = s.mouse.x < cx ? -1 : 1;
                        side[1 - i] = -side[i];
                    } else {
                        auto &v = offset[4 + i];
                        v.x = std::clamp(v.x + s.delta.x, -200.f, 100.f);
                        v.y = std::clamp(v.y + s.delta.y, -300.f, 180.f);
                    }
                }
            }
        s.tap(cx - 108, cy - 190, 216, 380, 660);
        if (s.held == 660)
            target += s.delta.x * .019f;
        if (s.right && s.hot(cx - 108, cy - 190, 216, 380)) {
            if (noir)
                s.palette(base, s.mouse.x, s.mouse.y);
            else
                s.palette(base + 2, s.mouse.x, s.mouse.y);
            s.right = false;
        }
        if (ImGui::IsMouseDoubleClicked(0) && s.hot(l, t, w, b - t))
            reset();
    }
};
} // namespace studio
