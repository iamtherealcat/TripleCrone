#pragma once
#include <algorithm>
#include <cmath>
namespace studio {
struct Iris {
    static constexpr float duration = .62f;
    bool light = false;
    float x = 0, y = 0, elapsed = 0;
    bool running = false;
    void start(float px, float py) {
        if (running)
            return;
        x = px;
        y = py;
        elapsed = 0;
        running = true;
    }
    void tick(float dt) {
        if (!running || !(dt > 0))
            return;
        elapsed += dt;
        if (elapsed >= duration) {
            elapsed = duration;
            running = false;
            light = !light;
        }
    }
    bool active() const { return running; }
    bool target() const { return running ? !light : light; }
    float radius(float w, float h) const {
        if (!running)
            return 0;
        float u = 1 - std::clamp(elapsed / duration, 0.f, 1.f);
        float dx = std::max(std::abs(x), std::abs(w - x)), dy = std::max(std::abs(y), std::abs(h - y));
        return (1 - u * u * u) * (std::sqrt(dx * dx + dy * dy) + 2);
    }
};
inline float follow(float current, float target, float speed, float dt) {
    if (!(dt > 0) || !(speed > 0))
        return current;
    float next = current + (target - current) * (1 - std::exp(-speed * dt));
    return std::abs(target - next) < .0001f ? target : next;
}
} // namespace studio