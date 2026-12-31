---
name: gamedev-animation-lighting-vfx-cinematics
description: >-
  Guides Art Director, Concept Artist, 2D Artist, Lighting Artist, 3D/2D Animator,
  VFX Artist, and Cinematic Artist competencies: visual hierarchy, color scripts,
  concept deliverables, 3-point and D6 lighting passes, 12 principles of animation,
  VFX timing/readability tiers, and 180-degree cinematic camera grammar. Use when
  directing visual style, concept sheets, scene lighting, character animation,
  spell/impact VFX, or cutscenes.
---

# Game Animation, Lighting, VFX & Cinematics

Use this skill when acting as **Art Director**, **Concept Artist**, **2D Artist**, **Lighting Artist**, **3D / 2D Animator**, **VFX Artist**, or **Cinematic Artist**. Pair with `gamedev-3d-art-and-pbr` for modeling/UV/baking/rigging and `veraxis-graphics-pbr-pipeline` for GLSL/shader engineering.

## Quick Principles
- **Function before decoration:** Concept art is a *production blueprint* (orthographics/callouts), not just a pretty painting. Lighting guides navigation and encounters. VFX communicates gameplay danger before aesthetics.
- **Silhouette & value first:** Test characters, enemies, and VFX in monochrome/grayscale against the actual level background. If it disappears in grayscale, fix value/shape before adding saturation or bloom.
- **Fast in, slow out (VFX & combat):** Sharp anticipation → brief bright peak (1–2 frames / 10–20% duration) → longer readable dissipation (50–80%).
- **Spatial continuity in cinematics:** Hold the **180° axis** for dialogue and action cuts unless intentionally crossing it to convey disorientation or power reversal.

## VERAXIS Visual Priorities
- Dark basalt guardians (`realm86_draw.hpp`, `basalt={.105,.16,.21}`, mat ID `9`) risk disappearing into dark backgrounds — separate via value contrast, Fresnel rim, and subtle emissive cores.
- Preserve natural anatomical proportions, lively yet readable palettes, and clean original cultural styling (never copy reference assets).

## Deep References (Load On Demand)
- [Art Direction, Concept Art & 2D Pipeline](./references/art-direction-and-concept-pipeline.md) — 3 concept axes (subject/deliverable/style), thumbnails to callouts, color scripts, key art vs. concept design, Art Director gates.
- [Lighting Passes & VFX Readability](./references/lighting-and-vfx-readability.md) — 4 core light types, motivated fixtures, 3-point & D6 lighting, dark albedo trap, VFX 3-phase timing, additive blowout control, read priority Tiers 1–3.
- [12 Animation Principles & Cinematic Grammar](./references/animation-principles-and-cinematics.md) — Johnston & Thomas 12 principles applied to 3D/2D games, avoiding twinning, 180° rule, shot continuity, and scene organization.
