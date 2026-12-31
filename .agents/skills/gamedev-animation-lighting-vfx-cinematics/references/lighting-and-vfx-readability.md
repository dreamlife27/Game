# Lighting Passes & VFX Readability

*Primary sources: The Level Design Book — "Lighting" (https://book.leveldesignbook.com/process/lighting); MeruStack — "VFX Principles for Games" (https://www.merustack.com/en/blog/vfx-principles).*

## 1. Functional Game Lighting Fundamentals
Game lighting is an intentional **approximation**, not full photon physics — optimize selectively (e.g., shadow-casting off for subtle fill lights, specular disabled on diffuse-only bounce lights) to protect frame budgets while maximizing depth, mood, and player guidance.

### Four Core Light Types
| | Global (affects everything) | Local (affects nearby area) |
| --- | --- | --- |
| **All directions** | Ambient light | Point (omni) light |
| **One direction** | Directional light (sun/moon) | Spotlight (cone) |

- **Static vs. Dynamic:** Static lights bake cheaply (lightmaps/probes) but freeze changes and consume memory; dynamic lights support day/night, moving fixtures, and combat reactions at higher GPU cost.
- **Motivated Lights:** Anchor light sources to plausible visible *fixtures* (torches, windows, glowing ritual runes). One visible fixture may motivate multiple hidden engine lights (e.g., bounce + rim + falloff).

### Lighting Theories
- **Three-Point Lighting** *(best for fixed frames, characters, cinematics)*:
  - **Key:** Primary light defining form and shadow side (typically ~45° off camera).
  - **Fill:** Softer, lower-intensity light controlling contrast ratio (e.g., `2:1` open, `4:1` dramatic, `8:1+` moody).
  - **Rim / Back:** Edge accent separating silhouette from background.
- **D6 Spatial Lighting Strategy** *(3D walkable spaces)*:
  1. Focal point, 2. Focal frame, 3. Path, 4. Area, 5. Area with focal point, 6. Area with path.

### Four-Pass Level Lighting Workflow
1. **Global pass:** Skybox, directional key, ambient/IBL base, and major emissive light sources (lava, portals).
2. **Wayfinding / critical path pass:** Brighter, higher-hierarchy lighting on primary exits, doors, and thresholds; dimmer lighting on secondary alcoves.
3. **Gameplay / encounter pass:** Foreshadow enemy lines, flanks, silhouettes, and interactive puzzle objects.
4. **Detail & mood pass:** Subtle accents and post-FX polish — stop before breaking passes 1–3!

### Classic Dark-Albedo Trap
If shadows crush to black even with bright lights, check **albedo texture brightness** first: overly dark diffuse maps cannot bounce light cleanly. Keep core diffuse/albedo values out of near-black (generally midtones, ~50–100% range unless intentionally pitch-black pitch/tar) so specular, rim, and bounce remain readable.
*VERAXIS note:* Apply value separation, Fresnel rim, and subtle emissive cores to dark basalt enemies (`realm86_draw.hpp`).

---

## 2. Real-Time VFX Principles

### Three-Phase Timing (*Fast In, Slow Out*)
| Phase | Purpose | Share of Duration |
| --- | --- | --- |
| **Anticipation** | Buildup/telegraph (charge glow, inward particles) | `0–30%` (`0%` for instant hit) |
| **Peak / Impact** | Brightest, largest silhouette selling the hit (1–2 frames drawn) | `10–20%` |
| **Dissipation** | Smoke, sparks, embers, decals fading out cleanly | `50–80%` |

*(Equal grow/fade timing feels "mushy". Sharp peak + slow dissipation sells force.)*

### Shape Before Color
- Draw in **one flat color** first: if the silhouette doesn't read immediately, redesign the shape.
- Shape language: **Sharp/angular** (danger, slicing, lightning), **Round/soft** (healing, smoke, mist), **Linear/arcs** (direction, speed, slash trails).
- Layer hierarchy: dominant **primary** shape + supporting **secondary** sparks/rings + subtle **tertiary** micro-details. Never let secondary noise rival the primary silhouette.

### Color, Value & Blending Traps
- **Bright core → saturated/darker edge:** Fire (`white → yellow → orange → red`); arcane blue (`white → cyan → deep blue`).
- **Environment & grayscale check:** Test every VFX over *every* biome palette (desert, night sky, snow, basalt) and in grayscale.
- **Additive blending blowout:** Additive sprites look crisp on dark scenes but blow out to flat white on bright backgrounds or stacked particle overdraw — cap opacity/alpha stacks.
- **Color-code discipline:** Reserve gameplay-critical colors consistently (never use enemy-danger red for player healing).

### VFX Read-Priority Tiers
1. **Tier 1 (Gameplay-critical):** Enemy telegraphs, danger zones, incoming projectiles — highest contrast, clearest shape.
2. **Tier 2 (Player action feedback):** Hit sparks, ability bursts, pickups — high contrast, very brief.
3. **Tier 3 (Ambient / style):** Dust motes, leaves, decorative embers — low contrast, translucent, visually behind characters.
- Cap active Tier 2 effects and screen-coverage budget so combat never becomes unreadable soup.
