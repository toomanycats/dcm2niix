# Build And Test Reference

Linux only (GCC 11 or later, C++17).

## Commands

Full CMake: `mkdir build && cd build && cmake -DZLIB_IMPLEMENTATION=zlib-ng -DUSE_JPEGLS=ON -DUSE_OPENJPEG=GitHub .. && make` produces `build/bin/dcm2niix`. `GitHub` makes OpenJPEG static. zlib-ng is pinned at `2.3.3` with `ZLIB_COMPAT=ON`; OpenJPEG is pinned at `2.5.3`. Makefile builds from `console/` via `make`, with targets `debug`, `sanitize`, `jp2`, `turbo`, `noroi`. See `COMPILE.md`.

## Regression

```bash
git submodule update --init
export PATH="$PWD/build/bin:$PATH"
for d in dcm_qa dcm_qa_nih dcm_qa_uih; do (cd "$d" && ./batch.sh) || { echo "FAIL: $d"; exit 1; }; done
```

To run a suite with a specific build: `exenam=/path/dcm2niix ./batch.sh`. Physio, MRS, BIDS-naming and `-n -2` suites no longer apply to this fork.

## Lint / Style

Pre-push minimum includes `dcm_qa` plus `git ls-files | xargs codespell`. Format with `clang-format -i -style="{BasedOnStyle: LLVM, IndentWidth: 4, IndentCaseLabels: false, TabWidth: 4, UseTab: Always, ColumnLimit: 0}" *.cpp *.h`. Markdown convention is no hard-wrapping.

## CI

`.github/workflows/build.yml` builds on `ubuntu-latest` only.
