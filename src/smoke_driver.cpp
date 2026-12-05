// Deterministic driver exercising all three probes.
#include <iostream>
#include <random>
#include "gmp/probe.hpp"

int main(int argc, char** argv) {
    const std::string path = (argc > 1) ? argv[1] : "portal2_maths.jsonl";
    gmp::Probe probe(path);
    if (!probe.ok()) { std::cerr << "cannot open log\n"; return 1; }
    std::mt19937 rng(0xC0FFEE);

    for (int i = 0; i < 12; ++i) {
        const double vx = 250.0 + (rng() % 100), vy = 300.0 + (rng() % 80);
        const double gap = 64.0 + (rng() % 200);
        std::vector<gmp::AABB> obs;
        if (i % 3 == 0) obs.push_back({{gap - 8, 0}, {gap + 8, 32}});
        probe.reachability("player_jump", 800.0, vx, vy, 0.5, {0, 0}, {gap, 0}, obs);
    }
    for (int i = 0; i < 6; ++i) {
        std::vector<gmp::Vec2> pts;
        for (int k = 0; k < 10; ++k)
            pts.push_back({double(rng() % 200) - 100.0, double(rng() % 200) - 100.0});
        probe.camera("camera_frustum", pts, {{0, 0}, 0.5 + 0.1 * i});
    }
    const char* exprs[] = {"walk(1.0)", "walk(1.2)", "walk(0.8)+jump(0.4)"};
    for (int i = 0; i < 9; ++i)
        probe.brute_genius("ai_path", 0.3 + 0.07 * i, -1.0 + 0.25 * i, exprs[i % 3]);
    std::cout << "events written\n";
    return 0;
}
