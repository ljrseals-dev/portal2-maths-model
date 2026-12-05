// Fallback predicates. Swap bodies for ::reachability_margin / ::camera_envelope_safe
// from game-maths (https://github.com/ljrseals-dev/game-maths) when linking the real framework.
#include <algorithm>
#include <cmath>
#include "gmp/probe.hpp"

namespace gmp {

double reachability_margin(double g, double vx_max, double vy_jump, double /*hold_max*/,
                           Vec2 source, Vec2 dest, const std::vector<AABB>& obstacles) {
    for (const auto& b : obstacles)
        if (dest.x >= b.min.x && dest.x <= b.max.x && dest.y >= b.min.y && dest.y <= b.max.y)
            return -1.0;
    if (vx_max <= 0.0 || g <= 0.0) return -1.0;
    const double t = std::fabs(dest.x - source.x) / vx_max;
    return (vy_jump * t - 0.5 * g * t * t) - (dest.y - source.y);
}

bool camera_envelope_safe(const std::vector<Vec2>& reachable, const Camera& cam) {
    const double half = 1.0 / std::max(cam.zoom, 1e-6);
    for (const auto& p : reachable)
        if (std::fabs(p.x - cam.center.x) > half || std::fabs(p.y - cam.center.y) > half)
            return false;
    return true;
}

}  // namespace gmp
