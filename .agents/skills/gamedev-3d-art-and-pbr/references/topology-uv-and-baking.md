# 3D Topology, UV Unwrapping & Normal Map Baking

> Primary sources (verified):
> - [Polycount Wiki — Topology](https://wiki.polycount.com/wiki/Topology)
> - [Polycount Wiki — Normal Map Modeling](https://wiki.polycount.com/wiki/Normal_Map_Modeling)
> - [Polycount Wiki — Texture Baking](https://wiki.polycount.com/wiki/Texture_Baking)
> - [Polycount Wiki — Normal Map Technical Details](https://wiki.polycount.com/wiki/Normal_Map_Technical_Details)

## 1. Topology Principles
- **Purpose dictates topology**:
  - *Sculpting / SubD*: quads as much as possible to prevent pinching.
  - *Real-time game low-poly*: triangles are completely valid — every edge must earn its cost by improving **silhouette**, **deformation**, **shading**, or **UV seams**.
- **Critical Deformation Zones** (need proper concentric edge loops):
  - Hips / crotch / glutes, shoulders / armpits, elbows, knees, hands / fingers, mouth corners / cheeks.
- **Clean Manifold Meshes**: zero T-vertices, doubled faces, holes, flipped normals, internal unseen faces, or stray floating vertices.
- **Poles (3- or 5+ edge junctions)**: hide on flat non-deforming areas; keep away from bending joints and curved glossy highlights.
- **Density Rule**: concentrate triangles where curvature or silhouette changes; stay sparse on flat straight spans.
- **Vertex Count ≠ Triangle Count**: UV seams, hard edges (split vertex normals), and material boundaries **duplicate vertices on the GPU**.

## 2. Hard Edges, Smoothing Groups & UV Splits
- A **hard edge** splits vertex normals between adjacent triangles.
- **Golden Rule for Tangent-Space Normal Maps**: **wherever you place a hard edge, you MUST place a UV seam** (split the UV islands) with sufficient **edge padding**! Otherwise the baker bleeds pixels across the discontinuity causing black edge artifacts.
- **Hard edges + UV splits vs. Bevels**: beveled chamfers improve silhouettes, but thin bevel triangles hurt rasterization and inflate vertex count. On distant/budget props, hard edges + UV splits + baked normals often beat bevels.
- If beveling flat hard-surface objects, use **face-weighted / edited vertex normals** so large flat faces stay perfectly flat.
- Mechanical parts generally benefit from hard edges where surface angles exceed ~`45°`.

## 3. Mirroring & Symmetrical UVs
**Never delete half the mesh before baking** — normals along the open boundary bend inward and bake a harsh center seam!
1. Build full welded mirrored mesh so boundary normals average naturally.
2. Move mirrored/overlapping UV shells **exactly `±1.0` whole UV unit** outside the `[0,1]` square before baking (bakers only capture inside `[0,1]`, engines tile seamlessly back).
3. **Mirror triangulation too** — mismatched diagonal splits on left vs right cause asymmetric shading!
4. **Seam hiding methods**: *Offset Mirroring* (hide seam behind ear/clothing fold) or *Element Mirroring* (place a unique un-mirrored center strip like a nose bridge, belt buckle, or spine strap).
5. **Never rotate or mirror UVs after baking** — it breaks the tangent basis!

## 4. Normal Map Baking Workflow & Troubleshooting
1. **Reset / Freeze transforms** (apply Scale & Rotation in Blender: `Ctrl+A`) on both low- and high-poly.
2. **Triangulate the low-poly BEFORE baking** (and export that exact triangulation) so the engine can't flip quad diagonals.
3. **Solve Intersections** (in order of preference):
   - Contiguous low-poly mesh where budget allows.
   - Match by Name / Material ID (`_low` / `_high` suffixes).
   - **Explode** non-welded parts identically for low- and high-poly (keyframe frame 1 gathered / frame 10 exploded). Re-bake AO un-exploded (or hide floating geo from shadow casting!).
4. **Cages vs. Distance Raycast**: hard edges with plain distance raycast cause **ray misses (gaps)** and **ray overlaps**. Use an **inflated cage mesh** (smooth averaged normals) wrapping the entire high-poly.
5. **Fixing Wavy Lines on Cylinders**: add more low-poly sides so it better matches high-poly curvature, or bake object-space and convert to tangent-space (`Handplane`).
6. **Anti-aliasing & Bit Depth**: bake at **2× resolution in 16-bit**, downsample 50% (re-normalize vectors!), add **edge padding (8–16 px at 2K)** to prevent mipmap color bleeding, then reduce to 8-bit.
7. **Floating Geometry**: great for bolts, vents, rivets, panels — keep floating decals off shadow casting when baking AO.

## 5. Tangent-Space Normal Map Swizzle Coordinates (`+Y` vs `-Y`)
The baker and renderer MUST use a **synced tangent basis** (standard: **MikkTspace**). Flipping the Green (`Y`) channel fixes inverted vertical lighting!

| Software / Engine | Red | Green | Blue | Standard |
|---|---|---|---|---|
| **Blender** | X+ | **Y+** | Z+ | OpenGL |
| **Unity** | X+ | **Y+** | Z+ | OpenGL |
| **Maya / Modo / Toolbag** | X+ | **Y+** | Z+ | OpenGL |
| **VERAXIS (OpenGL 3.3)** | X+ | **Y+** | Z+ | OpenGL |
| **Unreal Engine** | X+ | **Y-** | Z+ | DirectX |
| **3ds Max / CryENGINE / Source** | X+ | **Y-** | Z+ | DirectX |

> Tangent-space (predominantly blue `128,128,255`) supports deformation, tiling, reuse, and better compression than Object-space (rainbow colors).
