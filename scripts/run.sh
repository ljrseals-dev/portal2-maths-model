#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
echo "==> building"
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release >/dev/null
cmake --build build -j >/dev/null
echo "==> tests"
( cd build && ctest --output-on-failure )
echo "==> emitting events"
rm -f portal2_maths.jsonl
./build/probe_smoke portal2_maths.jsonl
echo "    $(wc -l < portal2_maths.jsonl) events"
echo "==> analysing"
python3 scripts/analyse_logs.py portal2_maths.jsonl
python3 scripts/plot_margins.py portal2_maths.jsonl || true
echo "==> cleaning local log"
rm -f portal2_maths.jsonl
