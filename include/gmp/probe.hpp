#pragma once
// gmp::Probe - header-only instrumentation over the game-maths predicates.
// Local, numeric-only JSONL: no positions, no identifiers.
#include <chrono>
#include <fstream>
#include <mutex>
#include <sstream>
#include <string>
#include <vector>

namespace gmp {

struct Vec2   { double x{0}, y{0}; };
struct AABB   { Vec2 min, max; };
struct Camera { Vec2 center; double zoom{1.0}; };

double reachability_margin(double g, double vx_max, double vy_jump, double hold_max,
                           Vec2 source, Vec2 dest, const std::vector<AABB>& obstacles);
bool   camera_envelope_safe(const std::vector<Vec2>& reachable, const Camera& cam);

class Probe {
public:
    explicit Probe(std::string path) : log_(std::move(path), std::ios::app) {}
    Probe(const Probe&) = delete;
    Probe& operator=(const Probe&) = delete;

    double reachability(const std::string& subsystem, double g, double vx_max, double vy_jump,
                        double hold_max, Vec2 source, Vec2 dest,
                        const std::vector<AABB>& obstacles) {
        const double m = reachability_margin(g, vx_max, vy_jump, hold_max, source, dest, obstacles);
        std::ostringstream f;
        f << "\"g\":" << g << ",\"vx_max\":" << vx_max << ",\"vy_jump\":" << vy_jump
          << ",\"hold_max\":" << hold_max << ",\"margin\":" << m
          << ",\"safe\":" << (m > 0.0 ? "true" : "false");
        emit("reachability", subsystem, f.str());
        return m;
    }

    bool camera(const std::string& subsystem, const std::vector<Vec2>& reachable,
                const Camera& cam) {
        const bool safe = camera_envelope_safe(reachable, cam);
        std::ostringstream f;
        f << "\"points\":" << reachable.size() << ",\"zoom\":" << cam.zoom
          << ",\"safe\":" << (safe ? "true" : "false");
        emit("camera", subsystem, f.str());
        return safe;
    }

    void brute_genius(const std::string& subsystem, double fitness, double margin,
                      const std::string& expr) {
        std::ostringstream f;
        f << "\"fitness\":" << fitness << ",\"margin\":" << margin
          << ",\"expr\":\"" << escape(expr) << '"';
        emit("brute_genius", subsystem, f.str());
    }

    bool ok() const { return log_.good(); }

private:
    static std::string escape(const std::string& s) {
        std::string out;
        for (char c : s) {
            switch (c) {
                case '"':  out += "\\\""; break;
                case '\\': out += "\\\\"; break;
                case '\n': out += "\\n";  break;
                case '\t': out += "\\t";  break;
                default:   out += c;      break;
            }
        }
        return out;
    }
    void emit(const std::string& probe, const std::string& subsystem, const std::string& fields) {
        const auto ts = std::chrono::duration_cast<std::chrono::microseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        std::lock_guard<std::mutex> g(mtx_);
        log_ << "{\"ts\":" << ts << ",\"probe\":\"" << probe << "\",\"subsystem\":\""
             << subsystem << "\",\"fields\":{" << fields << "}}\n";
    }
    std::ofstream log_;
    std::mutex mtx_;
};

}  // namespace gmp
