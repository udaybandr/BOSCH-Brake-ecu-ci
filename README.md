# brake-ecu-ci – sample embedded project for Azure Pipelines (BOSCH training)

Small brake ECU code base in C with two product variants:
- **BASIC** – ABS only
- **PREMIUM** – ABS + ESP (stability control), compiled with `-DVARIANT_PREMIUM`

| Path | What |
|---|---|
| `include/`, `src/` | Firmware code (sensor validation, ABS slip control, ESP) |
| `tests/test_brake.c` | Unit tests; writes JUnit XML |
| `Makefile` | `make VARIANT=…`, `make test`, `make coverage` |
| `azure-pipelines.yml` | Multi-stage CI: Build (matrix + container job) → Test + Coverage ∥ Static analysis → Publish |
| `pipelines/pr-fast.yml` | Optimized PR validation (cache, parallel, incremental) |
| `pipelines/repro-check.yml` | Reproducibility proof with pinned containers |
| `toolchain/Dockerfile` | Standard toolchain image |

Local run (Linux / WSL / Git Bash with gcc + make):
```bash
make VARIANT=BASIC && ./build/BASIC/brake_ecu
make test VARIANT=PREMIUM
```
