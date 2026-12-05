# Auditing Mathematical Allocations in Portal 2
### A reachability-based instrumentation study using the [`game-maths`](https://github.com/ljrseals-dev/game-maths) framework

**Author:** Lewis James Seals Jr. | **Date:** December 2026 | **Version:** 0.1.0

## Abstract
We describe an instrumentation layer over the [`game-maths`](https://github.com/ljrseals-dev/game-maths) reference framework
for quantifying where [Portal 2](https://github.com/3kh0/portal-2)'s Source engine applies reachability, camera and
path-search math. The pipeline wraps each predicate, emits numeric-only JSONL events, and
produces offline reports on call frequency, gate reject ratios and margin distributions.
**No Portal 2 measurements have been collected yet**; this release validates the pipeline
on a synthetic driver and provides unverified patch templates.

## 1. Introduction
Math in a game engine is unevenly distributed, and a few boolean gates decide whether a
computation is admissible. Candidate gates: (1) can the player jump from A to B, (2) is
every reachable position visible to the camera, (3) does an AI path preserve reachability.

### Research questions
| # | Question |
|---|---|
| RQ1 | How often is each predicate called per level? |
| RQ2 | What is the safe/unsafe ratio per subsystem? |
| RQ3 | What do the margin distributions look like? |
| RQ4 | Can Brute Genius evolve better parameters? |

## 2. Background
`game-maths` ([source](https://github.com/ljrseals-dev/game-maths)) provides `reachability_margin`, `camera_envelope_safe` and a
Brute Genius genetic-programming search. Mapping: `CBasePlayer::Jump`, `CViewRender::Render`
and the AI navigator are the proposed injection sites. These names are **assumed** and still
need confirming against the tree.

## 3. Methodology
See [methodology.md](methodology.md). Event schema: `ts`, `probe`, `subsystem`, `fields`.
Gates: reachability `safe = margin > 0`; camera `safe = camera_envelope_safe(...)`;
brute_genius has no gate.

## 4. Results
### 4.1 Synthetic driver
`scripts/run.sh` emits 27 events (12 reachability, 6 camera, 9 brute_genius) from a seeded
generator. These are synthetic and say nothing about Portal 2. Reported statistics are
produced by running the script, not copied into this document.

### 4.2 Portal 2 runs
Not yet performed.

## 5. Limitations
- Fallback predicates match the sign convention of the real ones, not exact values.
- `game-maths` is 2D; Portal 2 is 3D, so positions are projected.
- Patches are untested templates; helper functions are placeholders.
- Camera `fov` (degrees) must be converted to the zoom scale before use.

## 6. Privacy
Logs are local, numeric-only (no positions or identifiers), git-ignored, and `run.sh`
deletes the log after analysis.

## Appendix: event fields
`ts` (us since epoch), `probe`, `subsystem`, `g`, `vx_max`, `vy_jump`, `hold_max`, `margin`,
`safe`, `points`, `zoom`, `fitness`, `expr`.
