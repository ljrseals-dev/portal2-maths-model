# Integrating with a Portal 2 tree

Patches under `patches/` are **unverified templates**. Check each against [https://github.com/3kh0/portal-2](https://github.com/3kh0/portal-2).

1. Copy `include/gmp/` into the game shared include path and add it to the VPC files.
2. Define `gmp::Probe* g_pMathsProbe` once and create it at server startup.
3. Adapt and apply the patches. Fill in the obstacle gathering and the camera zoom mapping.
4. To use the real predicates from [game-maths](https://github.com/ljrseals-dev/game-maths), replace the bodies in `src/predicates.cpp` and link it.
5. Run a chamber, analyse with `scripts/analyse_logs.py`, then delete the log.
