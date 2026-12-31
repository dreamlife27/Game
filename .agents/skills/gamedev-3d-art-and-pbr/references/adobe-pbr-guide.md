# Adobe Substance 3D — The PBR Guide (Parts 1 & 2) Reference

> Primary sources (verified):
> - [The PBR Guide — Part 1: Light and Matter](https://www.adobe.com/learn/substance-3d-designer/web/the-pbr-guide-part-1)
> - [The PBR Guide — Part 2: Practical Guidelines for Creating PBR Textures](https://www.adobe.com/learn/substance-3d-designer/web/the-pbr-guide-part-2)
> - Authors: Wes McDermott / Allegorithmic (Adobe), citing Brent Burley (*Disney Principled BRDF*, SIGGRAPH 2012) & Sébastien Lagarde (*Feeding a Physically-Based Shading Model*, 2011; *Dontnod PBR Chart*, 2014).

## 1. Physics Foundations (Part 1)
- **Reflection vs. Refraction**: On hitting a surface, rays split into reflected light (specular) and refracted light (diffuse/subsurface).
- **Absorption vs. Scattering**: Absorption removes wavelengths (turns into heat, changes color); scattering randomizes direction (preserves intensity). Thin translucent objects (ears, jade, marble, leaves) need **thickness** / subsurface scattering maps.
- **Diffuse (Lambert / Oren-Nayar)**: Refracted light scatters internally and re-emerges near entry point.
- **Microfacet Theory & GGX**: Roughness describes sub-texel microfacet orientation. Rougher surfaces have *wider, dimmer* highlights; smoother surfaces have *tighter, brighter* highlights — **total energy remains constant**. GGX is standard for its shorter peak and longer realistic tail.
- **Energy Conservation & Helmholtz Reciprocity**: A surface never emits more light than it receives; enforced automatically by PBR shaders.
- **Fresnel & F0 (Normal Incidence)**:
  - At grazing angles (90°), smooth surfaces approach ~100% reflection; rough surfaces brighten softly.
  - **Dielectrics (insulators)**: grayscale F0 from IOR, typically **`0.02–0.05` linear** (`40–75 sRGB`); default **`0.04` (4%)**. Water IOR `1.33` → `0.02`; glass IOR `1.52` → `0.04`; gemstones `0.05–0.17` linear.
  - **Conductors (raw metals)**: absorb all refracted light (zero diffuse!), tinted RGB F0 **`0.5–1.0` linear** (`70–100%` specular / `180–255 sRGB`).
- **Linear Space Rendering (Critical!)**:
  - Lighting math MUST run in **linear** space (`gamma 1.0`).
  - Human vision is more sensitive to dark tones, so images are stored with sRGB OETF (`~1/2.2`) and decoded with EOTF (`~2.2`) before shading, then re-encoded for display.
  - **Tag as sRGB (gamma-encoded)**: `Base Color`, `Diffuse`, `Specular`, `Emissive`.
  - **Tag as Linear (raw data)**: `Roughness`, `Metallic`, `Ambient Occlusion`, `Normal`, `Height`.

## 2. Practical Authoring Rules — Metal/Roughness Workflow (Part 2)
| Map | Space | Valid Values & Rules |
|---|---|---|
| **Base Color** | RGB, **sRGB** | Flat contrast, **NO baked shadows/AO** (tiny micro-occlusion only). Dielectrics: **min `30 sRGB` (tolerant) / `50 sRGB` (strict)** (coal is NOT black!), **max `240 sRGB`**. Raw metals: **`180–255 sRGB`**. |
| **Metallic** | Grayscale, **Linear** | Acts as a **mask**: `0.0` (black) = dielectric (`F0 = 0.04`), `1.0` (white, `235–255 sRGB`) = raw polished metal. **Oxidized/rusted/painted metal is DIELECTRIC (`0.0`)!** Thin dirt uses transitional gray and MUST lower base color reflectance too. |
| **Roughness** | Grayscale, **Linear** | `0.0` = mirror smooth, `1.0` = completely matte. Most artistic/storytelling map (wear, fingerprints, rain, polish, scratches derived from normal map). |
| **AO** | Grayscale, **Linear** | Multiplies **indirect diffuse ONLY — NEVER specular!** Keep out of Base Color. |
| **Height** | Grayscale, **Linear** | For parallax/displacement: blur out high-frequency noise so **Height handles silhouette** and **Normal handles micro-detail**. |
| **Normal** | RGB, **Linear** | Encodes surface orientation (`X, Y, Z`). Bake from high-poly rather than guessing from albedo. |

## 3. Metal/Roughness vs. Specular/Glossiness
- **Metal/Roughness (recommended, used in VERAXIS / Unreal / Unity / glTF)**:
  - *Pros*: impossible to break energy conservation in textures; uses less VRAM (2 grayscale maps vs 1 RGB map); less artist error on dielectric F0.
  - *Cons*: interpolation across hard metal↔dielectric boundaries creates a **white edge fringe** at low resolution/texel density.
  - *Fix*: keep high enough **texel density** and crisp UV layout so transitions span sufficient texels.
- **Specular/Glossiness**:
  - `Diffuse` stores raw metal as `0.0` black; `Specular` stores dielectric F0 (`40–75 sRGB`) + metal reflectance (`180–255 sRGB`); `Glossiness = 1 - Roughness`.
  - *Cons*: higher VRAM and easy to violate energy conservation (`white diffuse + white spec`).

## 4. Authoring Quality Checklist ("Is It Metal?")
1. Ask: *Is this surface raw, unpainted, unoxidized metal?*
   - **Yes**: `Metallic = 235–255 sRGB`, `Base Color = 180–255 sRGB` (measured color tint).
   - **No (rust, paint, dirt, wood, stone, fabric, skin)**: `Metallic = 0`, `Base Color = 30/50–240 sRGB`.
2. Verify **no pure 0,0,0 albedo** (causes dead black silhouettes — exact cause of VERAXIS V86 basalt guardian issue!).
3. Match `Roughness` variations to real-world handling (edges smoother from wear; crevices rougher from grime).
