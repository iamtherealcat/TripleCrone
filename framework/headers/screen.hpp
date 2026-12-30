#pragma once
#include "figure.hpp"
namespace studio {
struct Card {
    int page, col, glyph;
    const char *title;
    const char *rows;
};
struct Screen : Controls {
    Figure model;
    int tab = 0, subtab = 0, shown = 0, modal = 0;
    bool preview = true, editing = false;
    float tabAlpha = 1, reveal = 1, drawer = 0, veil = 0, scroll[6]{}, goal[6]{}, hintTime = 0;
    std::string tip;
    V hud[3] = {{25, 25}, {25, 432}, {1647, 106}};
    char codeText[4096]{};
    explicit Screen(Fonts fonts);
    void draw();
    void card(int n, float a, float b, float &height);
    void crown(float u, float v, float size, float tilt, C c);
    void symbol(float u, float v, int i, C c);
    void nav();
    void panels();
    void editor();
    void overlay();
    void dialog();
    void select(int page);
};
} // namespace studio