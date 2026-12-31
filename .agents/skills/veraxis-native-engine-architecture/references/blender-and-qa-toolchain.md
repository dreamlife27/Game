# Blender 4.0 Headless Asset Pipeline & C++ QA Toolchain

> Grounded in installed VM tools (`Blender 4.0.2`, `numpy`, `scipy`, `PIL`, `glslangValidator 15.1.0`, `valgrind`, `cppcheck`, `clang-tidy`, `doxygen`, `graphviz`, `ffmpeg`, `ImageMagick`) and VERAXIS's `tools/` + `SanatKaynaklari/`.

## 1. Headless Blender (`bpy`) Automation
VERAXIS keeps its character source at `SanatKaynaklari/VERAXIS-V68-CharacterRig.blend` with export scripts in `tools/rig68_blender.py`, `tools/mesh68.py`, `tools/verify_rig20.py`, and `tools/render_rig20.py`.
- Run scripts headless (no GUI required):
  ```bash
  blender --background SanatKaynaklari/VERAXIS-V68-CharacterRig.blend --python tools/verify_rig20.py
  ```
- Pass custom script arguments after `--`:
  ```bash
  blender --background --python my_bake.py -- --out /tmp/baked
  ```
- **Asset Upgrade Checklist (V86+ Enemies & Bosses)**:
  1. Model distinct silhouette in Blender (never bare sphere/rock primitives).
  2. Retopologize + UV unwrap cleanly.
  3. Bake **tangent-space normal**, **AO**, and **roughness/metalness** from high-poly to low-poly.
  4. Generate **3 LOD tiers** matching existing budget discipline (`~36K / ~9K / ~3K` hero; smaller for adds/props).
  5. Export binary mesh + packed ORM/normal textures; inspect in-game via `--capture-86`.

## 2. Static Analysis & Memory Safety (C++17)
- Notice `derle.sh` already triggers `-Wmisleading-indentation` and `-Wparentheses` warnings — treat new warnings as bugs!
- Quick static check on modified headers:
  ```bash
  cppcheck --std=c++17 --enable=warning,performance,portability --suppress=missingIncludeSystem src/realm86.hpp
  ```
- Memory leak / UB check (headless):
  ```bash
  valgrind --leak-check=summary --error-exitcode=1 ./Veraxis --test-86 --hafif --sessiz
  ```
- Formatting: `clang-format --dry-run --Werror <file>` when cleaning extracted modules.

## 3. Architecture Mapping (`graphify` + `doxygen`/`dot`)
- **Zero-token AST graph** (already built):
  ```bash
  graphify outline src/game.hpp
  graphify callers checkpoint
  graphify def feelCamera
  ```
  Rebuild after big `src/` refactors with `graphify`.
- **Visual diffing of shader/texture changes** (`ImageMagick`):
  ```bash
  compare -metric RMSE before.png after.png diff.png
  ```
- **Gameplay/motion verification clip** (`ffmpeg`): encode captured PPM frames to H.264 MP4 (`-c:v libx264 -pix_fmt yuv420p`) when verifying animation transitions or boss telegraphs.
