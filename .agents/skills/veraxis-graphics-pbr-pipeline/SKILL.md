---
name: veraxis-graphics-pbr-pipeline
description: >-
  Guides physically based rendering, IBL, cascaded shadow maps, physically based bloom,
  texture compression, shader modularity, and glslangValidator verification in VERAXIS's
  native C++17 / OpenGL 3.3 renderer. Use when improving lighting, shaders, textures,
  materials, fog, shadows, post-processing, or visual readability.
---

# VERAXIS Graphics & PBR Pipeline

Use this skill when modifying `shaders/`, [renderer.hpp](../../../src/renderer.hpp), [material.hpp](../../../src/material.hpp), [pbr19.hpp](../../../src/pbr19.hpp), or scene draw code such as [realm86_draw.hpp](../../../src/realm86_draw.hpp).

## Current Engine Baseline (V86)
- OpenGL 3.3 Core GLSL shaders (`shaders/scene.vert`, `shaders/scene.frag` ~860 lines, `shaders/post.frag`, `shaders/bloom.frag`, `shaders/sky.frag`).
- Single directional shadow map (`ortho(21,53)` / `ortho(32,77)`) — upgrade target: 3–4 cascade CSM.
- Static constant ambient + hardcoded `lamps()` / `cyberBounce()` per `zone==0..21` — upgrade target: IBL (diffuse irradiance + split-sum specular) + light uniform buffer.
- 3-pass bloom blur — upgrade target: CoD:AW 13-tap downsample + 3x3 tent upsample pyramid with Karis average.
- Uncompressed raw RGB atlases (`data/pbr19.rgb` + `pbr19-nr.rgb` ≈ 96 MB).
- Main scene draws ~877K triangles / ~2,533 groups; preserve `quality` tiers (0/1/2) and GPU skinning.

## Quick Workflow
1. **Check silhouette & contrast first** before adding post-FX: dark basalt enemies against dark ground need emissive cores, Fresnel rim, and albedo/roughness separation (avoid pure-black albedos).
2. **Validate every shader edit** with Khronos reference compiler:
   ```bash
   for f in shaders/*.vert shaders/*.frag; do glslangValidator "$f" || exit 1; done
   ```
3. **Verify visually in headless render** (`SDL_VIDEODRIVER=offscreen LIBGL_ALWAYS_SOFTWARE=1 bash baslat.sh --capture-86 --hafif --sessiz`) and inspect generated captures. Remember: Mesa `llvmpipe` is NOT a real GPU FPS benchmark.
4. **Preserve low/medium/high (`quality` 0/1/2)** scaling paths and avoid breaking existing uniform bindings.

## Deep References (Load On Demand)
- [PBR Theory & Split-Sum IBL](./references/pbr-ibl-lighting.md) — Cook-Torrance GGX, F0 table, diffuse irradiance convolution, specular prefilter cubemap, BRDF LUT.
- [Cascaded Shadow Maps & Physically Based Bloom](./references/csm-and-bloom.md) — Frustum-fitted CSM `sampler2DArray`, depth bias scaling, 13-tap downsample / 3x3 tent upsample, Karis average.
- [GLSL Validation & Texture Pipeline](./references/glsl-and-textures.md) — `glslangValidator` CLI, `#version 330` rules, shader modularization, raw RGB → compressed/mipmapped textures, instancing & draw-call reduction.
