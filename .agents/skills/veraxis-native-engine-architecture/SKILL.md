---
name: veraxis-native-engine-architecture
description: >-
  Covers data-oriented C++17 architecture, event queues, save-schema migration,
  headless Blender asset/bake pipelines, static analysis, shader linting, and automated
  regression testing for VERAXIS. Use when refactoring src/, adding tools/ scripts,
  optimizing frame time, or managing Blender/PBR asset pipelines.
---

# VERAXIS Native Engine Architecture & Tooling

Use this skill when refactoring `src/` (184 unity-build headers included via [main.cpp](../../../src/main.cpp)), optimizing CPU/memory performance, building Blender/Python asset scripts in `tools/`, or running static/dynamic verification.

## Installed VM Toolchain
- Compilers & Build: `g++`, `clang`, `make`, `cmake`, `ninja`, `bash derle.sh`
- Graphics & Asset Pipeline: `glslangValidator 15.1.0`, `spirv-tools`, `Blender 4.0.2`, `ImageMagick`, `ffmpeg 6.1.1`, `mesa-utils`
- Python: `numpy 2.6.0`, `scipy 1.18.1`, `PIL 13.0.0` (used by `tools/mesh68.py`, `tools/materials69.py`, `tools/mocap36.py`, `tools/rig68_blender.py`)
- Profiling & QA: `valgrind` (incl. Cachegrind), `gdb`, `cppcheck`, `clang-tidy`, `clang-format`, `doxygen`, `graphviz`
- Token-Saving & Exploration: `agy-fast-mcp --cli`, `graphify` (`graphify-out/graph.json` built with 3,243 nodes / 9,926 edges)

## Mandatory Workflow Rules
1. **Use `graphify` & `agy-fast` first** on this 184-file repo: `graphify callers/callees/outline` and `agy-fast-mcp --cli outline/slice/search` instead of reading whole headers.
2. **Never break save compatibility**: append new fields behind versioned CRC migration checks; never overwrite existing user saves.
3. **Always run full build + regression suite before commit**:
   ```bash
   bash derle.sh
   SDL_VIDEODRIVER=offscreen LIBGL_ALWAYS_SOFTWARE=1 bash baslat.sh --test-86 --hafif --sessiz
   ```
4. **Never commit build binaries, tokens, `.log`, `.ppm`, or `graphify-out/`**.

## Deep References (Load On Demand)
- [Data Locality & Packed Arrays](./references/data-locality-and-ecs.md) — Cache lines, contiguous arrays, swap-remove active pools, hot/cold splitting, Cachegrind profiling.
- [Ring-Buffer Event Queue & Decoupling](./references/event-queue-and-decoupling.md) — Decoupling combat, audio, rumors, politics, and quests; preventing feedback cycles.
- [Blender 4.0 Headless & QA Toolchain](./references/blender-and-qa-toolchain.md) — Running `tools/*.py` with `blender --background`, baking PBR/normals, LOD checks, `cppcheck`/`valgrind`/`doxygen`.
