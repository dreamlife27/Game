# GLSL Validation, Shader Modularity & Texture Pipeline

> Primary references: Khronos OpenGL/GLSL Reference Compiler (`glslangValidator`) docs & VERAXIS engine audit (`src/renderer.hpp`, `shaders/scene.frag`, `data/`).

## 1. Strict Validation with `glslangValidator`
Installed in VM: `glslangValidator 15.1.0` (`glslang-tools`).
- Validate every stage directly (extension determines stage: `.vert`, `.frag`, `.geom`, `.comp`, `.tesc`, `.tese`):
  ```bash
  glslangValidator shaders/scene.vert shaders/scene.frag
  ```
- Link-time cross-stage validation (catches mismatched `out`/`in` varyings):
  ```bash
  glslangValidator -l shaders/scene.vert shaders/scene.frag
  ```
- Hardware-limit validation:
  ```bash
  glslangValidator -c > /tmp/limits.conf
  glslangValidator /tmp/limits.conf shaders/scene.frag
  ```
- Portability rules for VERAXIS `#version 330 core`:
  - Never use uninitialized uniform defaults if targeting OpenGL ES 3.00 later (ES rejects `uniform float x = 0.5;`).
  - Always guard denominators (`max(denom, 1e-6)`), normalize interpolated normals, and clamp `dot()` inputs to `pow()`.

## 2. Refactoring `shaders/scene.frag` (860 Lines → Modular)
Current pain points:
- Hardcoded `zone==0..21` fog, tint, and `lamps()`/`cyberBounce()` coordinates inside the fragment shader.
- Replace zone switches with **Uniform Buffer Object (UBO) / struct uniforms**:
  - `uFogColor`, `uFogDensity`, `uFogHeightFalloff`, `uAmbientTint`
  - `uLights[MAX_LIGHTS]` (pos, radius, color, intensity) populated per zone on CPU.
- Replace raw hex GL constants in `src/renderer.hpp` (`0x881a`, `0x81a6`, `0x8ce0`) with named constexpr constants or standard `<GL/gl.h>` macros for readability.

## 3. Texture Pipeline & Compression
- VERAXIS currently stores `data/pbr19.rgb` (48 MB) and `data/pbr19-nr.rgb` (48 MB) as **uncompressed raw RGB8**.
- Upgrade path:
  1. Generate **true tangent-space normal, roughness, metallic, and AO maps** via Blender 4.0 baking rather than inferring normals only from albedo luminance gradients.
  2. Enable **anisotropic filtering** (`GL_TEXTURE_MAX_ANISOTROPY_EXT`, clamped to hardware max, 4×/8× by `quality`) on terrain and cobblestone floors (`GL_TEXTURE_2D_ARRAY`).
  3. Pack ORM channels efficiently (`R=AO, G=Roughness, B=Metallic`) to save a texture fetch and 2× memory.
  4. Long-term: adopt **BC7/DXT5** or **KTX2 + BasisU** to shrink ~96 MB disk/VRAM footprint by 4×–8× with faster load times.
  5. Keep raw RGB textures clean of secret-like high-entropy byte artifacts (see `CHANGELOG.md`).

## 4. Draw-Call & Triangle Budget (V86 Audit)
Headless V86 run reported: **`877,622 triangles, 2,533 groups`** in the main scene.
- Group repeated static props (trees, rocks, streetlamps, banners) into **instanced draw calls** (`glDrawArraysInstanced` / `glDrawElementsInstanced` with per-instance `mat4` + tint attributes).
- Maintain 3-tier LOD distances (already proven on character rig: `35,968 / 9,360 / 3,016` triangles) and extend LOD to architectural bays and trees.
- Batch material state switches and avoid `glBufferData` full-scene re-uploads during gameplay transitions.
