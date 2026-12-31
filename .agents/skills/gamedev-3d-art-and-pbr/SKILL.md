---
name: gamedev-3d-art-and-pbr
description: >-
  Comprehensive industry-standard guide to 3D game modeling, topology, deformation edge loops,
  UV unwrapping, texel density, normal map baking, rigging/skinning, LODs, and PBR texture authoring.
  Derived from Adobe Substance 3D PBR Guide (Parts 1 & 2), Polycount Wiki, and Unity Official Docs.
  Use whenever modeling, sculpting, retopologizing, UVing, baking, texturing, rigging, or optimizing 3D assets.
---

# Game Dev 3D Art, Modeling, Baking & PBR Authoring

Industry-standard discipline rules compiled from primary long-form documentation:
- **Adobe Substance 3D**: *The PBR Guide* (Parts 1 & 2, Wes McDermott)
- **Polycount Wiki**: *Topology*, *Normal Map Modeling*, *Texture Baking*, *Normal Map Technical Details*
- **Unity Official Docs**: *Creating Models for Animation*, *LOD*, *Optimizing Graphics Performance*

## End-to-End 3D Asset Pipeline Checklist
1. **Blockout** in-engine first at `1 unit = 1 meter` scale; verify silhouette and proportions before sculpting.
2. **High-poly** sculpt / SubD with slightly softened/sloped edges so normals capture highlights cleanly at game resolution.
3. **Low-poly & Retopology**: manifold mesh, clean deformation loops at joints, keep poles off bending areas, mirror cleanly.
4. **UVs & Texel Density**: split UVs at every hard edge; offset mirrored/overlapping shells by `+1.0` U; leave ample edge padding; match texel density across asset sets.
5. **Triangulate & Freeze Transforms** before baking so vertex normals & diagonals never shift on export.
6. **Bake** with a matched cage / match-by-name / exploded meshes, synced tangent basis (`MikkTspace`), and OpenGL **`+Y`** green channel (DirectX is `-Y`!).
7. **PBR Authoring**: dielectric albedo `30–50` to `240 sRGB` (never pure black/white, no baked shadows), raw metal mask `235–255 sRGB` with `180–255 sRGB` reflectance; mark color maps sRGB and data maps Linear.
8. **Rig & Skin**: bipeds in T-pose with floor origin `(0,0,0)`, clean hierarchy, **max 4 bone weights per vertex**; test extreme poses before export.
9. **LODs**: build distance tiers (`LOD0 → LOD1 → LOD2`) reducing both triangles and material/submesh count.

## Deep References (Load On Demand)
- [Adobe PBR Guide (Parts 1 & 2) Summary](./references/adobe-pbr-guide.md) — Physics of light, energy conservation, Fresnel/F0, linear vs sRGB color spaces, exact sRGB ranges, metal/rough vs spec/gloss, edge fringe artifacts, AO/Height/Normal rules.
- [Topology, UV Unwrapping & Normal Map Baking](./references/topology-uv-and-baking.md) — Deformation edge loops, hard edges vs UV splits, cages, ray misses, exploding, mirroring methods, wavy cylinder fixes, swizzle coordinate table (`+Y` vs `-Y`).
- [Rigging, Skinning, LOD & Graphics Optimization](./references/rigging-skinning-and-lod.md) — Unity humanoid/generic rig standards, 4-weight cap, Mesh LOD vs LOD Group, draw call/batching/texture compression checklist.
