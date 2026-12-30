#pragma once
#include "../headers/screen.hpp"
namespace tests {
using namespace studio;
inline bool motion() {
    for (int rate : {30, 60, 144}) {
        Iris a;
        a.start(120, 250);
        a.start(50, 60);
        a.tick(0);
        if (a.radius(W, H) || a.x != 120)
            return false;
        float t = 0;
        for (int i = 0; i < rate; i++) {
            a.tick(1.f / rate);
            t = follow(t, 1, 16, 1.f / rate);
        }
        if (a.active() || !a.light || t != 1)
            return false;
    }
    return true;
}
inline void mouse(ImGuiIO &io, float x, float y, bool down) {
    io.AddMousePosEvent(x, y);
    io.AddMouseButtonEvent(0, down);
}
inline void idle(ImGuiIO &io) { mouse(io, 1350, 508, false); }
inline void click(ImGuiIO &io, int step, int start, float x, float y) {
    if (step >= start - 5 && step <= start + 5)
        mouse(io, x, y, step >= start && step < start + 4);
}
constexpr int end = 733;
inline void route(Screen &s, ImGuiIO &io, int i) {
    float a = s.x, b = s.y;
    struct Point {
        int t;
        float x, y;
    };
    static constexpr Point keys[] = {{0, 431, 243},   {35, 467, 191},  {45, 467, 191},  {65, 467, 221},
                                     {75, 467, 221},  {95, 445, 307},  {105, 445, 307}, {128, 315, 374},
                                     {138, 315, 374}, {152, 465, 81},  {162, 465, 81},  {183, 946, 141},
                                     {211, 946, 451}, {220, 916, 282}, {225, 916, 282}, {288, 1111, 282},
                                     {292, 950, 293}, {303, 950, 293}, {335, 100, 215}, {345, 100, 215},
                                     {390, 100, 267}, {400, 100, 267}, {439, 100, 317}, {449, 100, 317},
                                     {473, 420, 277}, {500, 420, 277}, {547, 100, 368}, {557, 100, 368},
                                     {598, 275, 549}, {608, 275, 549}, {627, 342, 352}, {637, 342, 352},
                                     {665, 480, 352}, {675, 480, 352}, {680, 100, 165}, {690, 100, 165}};
    auto l = keys[0];
    for (auto k : keys) {
        if (k.t > i) {
            float u = smooth(float(i - l.t) / (k.t - l.t));
            float curve = 4 * u * (1 - u) * ((k.t % 13) - 6) * .014f;
            mouse(io, a + l.x + (k.x - l.x) * u - (k.y - l.y) * curve,
                  b + l.y + (k.y - l.y) * u + (k.x - l.x) * curve, false);
            break;
        }
        l = k;
    }
    if (i >= keys[std::size(keys) - 1].t)
        mouse(io, a + l.x, b + l.y, false);
    click(io, i, 40, a + 467, b + 191);
    click(io, i, 70, a + 467, b + 221);
    click(io, i, 100, a + 445, b + 307);
    click(io, i, 133, a + 315, b + 374);
    click(io, i, 157, a + 465, b + 81);
    if (i >= 183 && i <= 211)
        mouse(io, a + 946, b + 141 + 310 * smooth((i - 183) / 28.f), i < 211);
    if (i >= 225 && i <= 288)
        mouse(io, a + 916 + (i - 225) * 3.1f, b + 282, i < 288);
    if (i >= 292 && i <= 303) {
        mouse(io, a + 950, b + 293, false);
        if (i % 3 == 0)
            io.AddMouseWheelEvent(0, 1);
    }
    click(io, i, 340, a + 100, b + 215);
    click(io, i, 395, a + 100, b + 267);
    click(io, i, 444, a + 100, b + 317);
    if (i >= 476 && i <= 500) {
        mouse(io, a + 420, b + 277, false);
        if (i % 6 == 0)
            io.AddMouseWheelEvent(0, -1);
    }
    click(io, i, 552, a + 100, b + 368);
    click(io, i, 603, a + 275, b + 549);
    click(io, i, 632, a + 342, b + 352);
    click(io, i, 670, a + 480, b + 352);
    click(io, i, 685, a + 100, b + 165);
}
inline bool snapshot(int i) {
    for (int n : {33, 120, 178, 190, 213, 256, 325, 380, 430, 466, 536, 590, 628, 657, 728})
        if (i == n)
            return true;
    return false;
}
inline bool check(Screen &s, int i) {
    switch (i) {
    case 60:
        return s.value[1].on;
    case 120:
        return s.popup == Popup::list;
    case 190:
        return s.shown == 1 && s.drawer > .96f;
    case 213:
        return s.model.rows[3] == 2 && s.model.rows[1] == -2;
    case 325:
        return s.model.size > 1.2f && s.model.yaw > 1;
    case 380:
        return s.tab == 1;
    case 430:
        return s.tab == 2;
    case 536:
        return s.tab == 3 && s.scroll[5] > 150;
    case 590:
        return s.tab == 4;
    case 628:
        return s.modal == 1;
    case 657:
        return s.modal == 2;
    case 728:
        return !s.modal && s.shown == 1;
    }
    return true;
}
inline void match(Screen &s, float t, ImGuiIO &io) {
    idle(io);
    s.hidden = (t >= 19.18f && t < 20.04f) || (t >= 20.74f && t < 21.52f) || (t >= 53.31f && t < 53.91f) ||
               (t >= 54.57f && t < 55.19f) || (t >= 117.09f && t < 117.82f) || (t >= 124.7f && t < 125.37f);
    int page = t < 36.34f   ? 0
               : t < 69.18f ? 1
               : t < 70.18f ? 3
               : t < 71.5f  ? 4
               : t < 103    ? 5
               : t < 115.5f ? 6
                            : 1;
    if (s.shown != page)
        s.select(page);
    s.value[0].on = t > 4.25f;
    s.value[30].on = t < 8.5f || t > 10.9f;
    s.value[1].on = t > 22;
    s.value[2].on = t > 22.8;
    s.value[3].on = t > 23.4;
    if (t > 25)
        s.value[4].v = 86;
    if (t > 73)
        s.goal[5] = t < 96 ? 144 : 300;
    s.value[303].on = t < 79;
    if (t > 38.32f && t < 39.25f)
        s.model.offset[3].y = 332 * smooth((t - 38.32f) / .93f);
    if (t >= 39.25f) {
        s.model.rows[3] = 3;
        s.model.offset[3].y = 0;
        if (t >= 39.5f && t < 40.3f)
            s.model.offset[1].y = -310 * smooth((t - 39.5f) / .8f);
        if (t >= 40.3f) {
            s.model.rows[1] = -2;
            s.model.rows[3] = 2;
            s.model.offset[1].y = 0;
        }
    }
    if ((t > 49.34f && t < 50.43f) || (t > 51 && t < 59) || t > 64.8f)
        s.model.want = 1.36f;
    else
        s.model.want = 1;
    if (t > 57 && t < 64)
        s.model.target = std::min(6.283f, (t - 57) * 1.54f);
    if (t > 45)
        s.value[460].c = rgb(0xefd86b);
    if (t > 48)
        s.value[461].c = rgb(0xe64943);
    int next = t > 105.7 && t < 108.5 ? (t > 106.93 ? 2 : 1) : 0;
    if (next != s.modal) {
        s.modal = next;
        s.veil = 0;
    }
    if (t > 111.7)
        s.codeText[0] = 0;
    if ((t > 30.8 && t < 34.3) || (t > 43 && t < 46) || (t > 47 && t < 49.4) || (t > 86 && t < 89.6)) {
        if (s.owner < 0)
            s.palette(t < 35   ? 7
                      : t < 46 ? 460
                      : t < 50 ? 461
                               : 307,
                      s.x + (t < 35   ? 317
                             : t < 50 ? 1035
                                      : 636),
                      s.y + (t < 35   ? 304
                             : t < 46 ? 281
                             : t < 50 ? 355
                                      : 210));
        if (s.owner == 460 || s.owner == 461) {
            float w = smooth((t - (s.owner == 460 ? 43.45f : 47.15f)) / .93f);
            s.hue = .605f + ((s.owner == 460 ? .147f : .012f) - .605f) * w;
            s.satn = .78f;
            s.val = .93f;
        }
    } else
        s.dismiss();
}
} // namespace tests