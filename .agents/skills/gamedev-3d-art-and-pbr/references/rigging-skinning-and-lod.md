# Rigging, Skinning, LOD & Graphics Performance

> Primary sources (verified):
> - [Unity Official Docs — Creating Models for Animation](https://docs.unity.com/en-us/engine/6000.0/manual/assets-and-media/asset-types/models/creating-dccassets/using-humanoid-chars)
> - [Unity Official Docs — Optimize Mesh Rendering Using LOD](https://docs.unity.com/en-us/engine/6000.3/manual/analysis/graphics-performance-profiling/lod/level-of-detail)
> - [Unity Official Docs — Optimizing Graphics Performance](https://docs.unity3d.com/2021.1/Documentation/Manual/OptimizingGraphicsPerformance.html)

## 1. Modeling Prep for Character Animation
- **Scale Check**: establish `1 unit = 1 meter` everywhere; test against a `1m` reference cube before rigging.
- **Mesh Hygiene**: cap unintended holes, weld overlapping vertices, delete hidden interior faces (improves automatic skin weights).
- **Floor Origin / Anchor Point**: place the character's local origin `(0,0,0)` directly beneath their feet on the ground plane — simplifies grounding, slope alignment, and locomotion.
- **T-Pose (or clean A-Pose)**: model bipeds in T-pose so underarms, shoulders, and joints have clean room for bone placement and weight painting.

## 2. Rigging Standards
- **Humanoid Minimum Hierarchy** (15+ core bones for retargeting compatibility):
  - `Hips → Spine → Chest → Neck → Head`
  - `Chest → Shoulder → UpperArm → Forearm → Hand` (consistent `_L` / `_R` suffixes)
  - `Hips → UpLeg → Leg → Foot → Toe`
- **Generic Rigs** (creatures, bosses, mechanical/spirit entities): require at minimum a clear `Root` bone defining center of mass.
- Note for VERAXIS: existing hero rig (`SanatKaynaklari/VERAXIS-V68-CharacterRig.blend`) uses **100 game bones** with GPU skinning — keep secondary bones (ribbons, kam drum tassels, cloth) cleanly parented so LODs can strip/simplify them cleanly.

## 3. Skinning Best Practices
- Start with automated heat/geodesic weights, then **immediately test with extreme animation poses** (high kick, overhead swing, deep crouch, arm twist) to catch collapsing shoulders/elbows.
- **4-Bone Influence Cap**: limit vertex skin weights to **at most 4 bones per vertex** (standard GPU hardware/engine sweet spot for fast vertex shader skinning & compact palette indexing). Normalize weights so their sum = `1.0`.
- Re-import exported meshes back into Blender/DCC to confirm hierarchy, normals, tangents, and clips survived export intact.

## 4. Level of Detail (LOD) Strategy
| Approach | Best For | Memory & Overhead | Draw Call Optimization |
|---|---|---|---|
| **Mesh LOD** (index buffer tiers) | Repeated geometry, props, organic silhouettes | Smaller memory & CPU overhead | Reduces triangles only (keeps material slots) |
| **LOD Group** (distinct meshes/materials) | Hero characters, complex buildings, modular bays | Higher memory/management | Lets distant tiers **merge/strip materials & submeshes** to cut draw calls |

- Author LODs around **on-screen pixel coverage**, not raw distance only (accounts for FOV and resolution).
- Watch for normal-map seams when decimating across UV boundaries — preserve hard UV border vertices where possible.

## 5. Graphics Performance Master Checklist (Unity Manual Adapted for Native OpenGL)
- **Vertex / Triangle Budget**: target roughly `200K – 3M` vertices/frame on PC depending on target GPU. *(VERAXIS V86 main scene currently hits ~877K tris / 2,533 groups — prime candidate for instancing & LODs!)*
- **Share Materials & Batch Static Geometry**: keep unique materials low; merge static props or draw repeated meshes with **GPU instancing**.
- **Lights**: prefer 1 shadowed directional light + baked/static GI/IBL + bounded local dynamic lights (avoid unbounded per-pixel loops).
- **Textures**: compress textures (BC7/DXT/KTX2) instead of shipping raw uncompressed RGB; use mipmaps + anisotropic filtering; pack grayscale channels (`ORM`: AO/Roughness/Metallic).
- **Culling**: combine frustum culling + occlusion culling (design levels with solid sightline blockers) + skybox tricks for distant vistas.
- **Fragment Shader Discipline**: minimize redundant `pow`, `sin`, `cos`, divisions, and extra texture fetches per pixel; compute invariant terms (like `invResolution`) on CPU.
- **Profile First**: use GPU/CPU frame timers (`Tech33::perf`, RenderDoc, Cachegrind) — never optimize blind.
