#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include "gmp/probe.hpp"

int main() {
    const std::string path = "test_probe.jsonl";
    std::remove(path.c_str());
    {
        gmp::Probe p(path);
        p.reachability("t", 800, 250, 350, 0.5, {0, 0}, {100, 0}, {});
        p.camera("t", {{0, 0}}, {{0, 0}, 1.0});
        p.brute_genius("t", 0.5, 0.1, "walk(1.0)");
    }
    std::ifstream in(path);
    int lines = 0; std::string line;
    while (std::getline(in, line)) { assert(line.find("\"probe\":") != std::string::npos); ++lines; }
    assert(lines == 3);
    std::remove(path.c_str());
    std::cout << "test_probe: OK\n";
}
