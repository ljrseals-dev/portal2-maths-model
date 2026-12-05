#include <cassert>
#include <iostream>
#include "gmp/probe.hpp"

int main() {
    using namespace gmp;
    assert(reachability_margin(800, 250, 350, 0.5, {0, 0}, {100, 0}, {}) > 0.0);
    std::vector<AABB> obs{{{90, -10}, {110, 10}}};
    assert(reachability_margin(800, 250, 350, 0.5, {0, 0}, {100, 0}, obs) < 0.0);
    std::vector<Vec2> pts{{0, 0}, {0.1, 0.1}, {-0.1, -0.1}};
    assert(camera_envelope_safe(pts, {{0, 0}, 1.0}));
    pts.push_back({10, 10});
    assert(!camera_envelope_safe(pts, {{0, 0}, 1.0}));
    std::cout << "test_predicates: OK\n";
}
