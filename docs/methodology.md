# Methodology

1. **Probe:** header-only `gmp::Probe` wraps each predicate and writes one JSON object per line.
2. **Injection sites (proposed):** `CBasePlayer::Jump`, `CViewRender::Render`, AI navigator path commit, each guarded by `if (g_pMathsProbe)`.
3. **Analysis:** `scripts/analyse_logs.py` reports call frequency, safe/unsafe ratios, margin stats and Brute Genius progress; `scripts/plot_margins.py` renders histograms.
4. **Reproducibility:** the smoke driver is seeded (`0xC0FFEE`); timestamps differ between runs.
