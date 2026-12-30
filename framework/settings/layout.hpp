#pragma once
#include "imgui.h"
namespace studio {
constexpr int W = 1920, H = 1080;
constexpr bool noir = false;
constexpr wchar_t title[] = L"TripleCrone";
struct Effect {
    ImTextureID frost{};
    void *frostData{};
    ImDrawCallback capture{};
    float ux = 1.f / W, uy = 1.f / H, dx = 0, dy = 0;
    void *mesh{};
    ImTextureID (*project)(void *, float, float){};
    ImTextureID film{}, blur{}, atlas{};
};
} // namespace studio
