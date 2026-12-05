# portal2-maths-audit

**Auditing mathematical allocations in Portal 2 through the [`game-maths`](https://github.com/ljrseals-dev/game-maths) reachability framework**

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://en.cppreference.com/w/cpp/17)
[![Python 3.9+](https://img.shields.io/badge/python-3.9%2B-blue.svg)](https://www.python.org)

## Overview

An instrumentation and analysis pipeline for measuring how [Portal 2](https://github.com/3kh0/portal-2)'s Source engine
spends math on reachability and visibility. It builds on
[`ljrseals-dev/game-maths`](https://github.com/ljrseals-dev/game-maths), a C++17 reference for reachability margins, camera
envelopes and Brute Genius search.

| Subsystem | Portal 2 module | Predicate |
|---|---|---|
| Player movement | `game/server/player.cpp` | `reachability_margin` |
| Camera | `game/client/view.cpp` | `camera_envelope_safe` |
| AI navigation | `game/server/ai/navigator.cpp` | `reachability_margin` + `brute_genius` |

Full write-up: [`docs/research.md`](docs/research.md).

> **Status:** the pipeline is exercised only by a synthetic smoke driver. The Portal 2
> patches are **unverified templates**; they have not been applied to or built against the tree.

## Quick start

```bash
bash scripts/run.sh
```

Needs a C++17 compiler, CMake and Python 3.9+.

## Privacy

Logs are written locally only, contain numeric values and gate outcomes but no positions
or identifiers, and `*.jsonl` is git-ignored. Delete the file when done.

## Citation

See [`CITATION.cff`](CITATION.cff). Please also cite [`game-maths`](https://github.com/ljrseals-dev/game-maths).

## Tools and acknowledgements

- **Brute Genius** search lives in [game-maths](https://github.com/ljrseals-dev/game-maths) by ljrseals-dev; this pipeline harnesses it.
- Developed with AI assistance. The intelligence used was made by **Smiling Moon**, per the author.
- Other tools used are not yet listed; add names and links here.

All original code in this repository is released under the MIT License.

## License

MIT. `game-maths` and Portal 2 retain their own licenses.
