# Level Design, Wayfinding & Spatial Composition

> Primary reference: *The Level Design Book* — Wayfinding, Spatial Composition, Cover & Map Balance (drawing on Kevin Lynch's *Image of the City*, Valve HL2, CS:GO `de_cache`, and Francis Ching).

## 1. Mental Maps (Kevin Lynch's 5 Elements)
Players orient themselves using:
- **Paths**: walkable roads, alleys, bridges (e.g., Vardün → border → Vapora corridor).
- **Edges**: walls, cliffs, rivers, Kara Duvar boundary.
- **Districts**: distinct architectural/material languages (VERAXIS's 4 pillars: recycled poor wards, loud neon market, cold corporate security, controlled luxury).
- **Nodes**: squares, crossroads, shrines, bazaar hubs.
- **Landmarks**: tall, high-contrast, *meaningful* silhouettes (Ulu Kök, Kara Duvar, Vapora spire). Fake skybox landmarks that don't orient play don't count.

## 2. Wayfinding Aid Hierarchy (% Certainty)
Start subtle and escalate only after playtesting:
- **Subtle (1–20%)**: architectural patterns, NPC movement/wildlife (birds/motifs), sound cues (flowing water, drum hum), unusual crack/barrel detail, room typology.
- **Coarse (35–60%)**: spatial hierarchy & vistas, light/color contrast (warm tungsten door in cool dusk), in-world signs (Vapora Turkish tamga banners), environmental storytelling (wrecked caravan, ash trail), ground composition (worn flagstones, planks).
- **Situational (70–93%)**: NPC guide, resource breadcrumbs ("weenies"), brief camera cue, active threat/bark.
- **Direct (95–98%)**: hard static walls, deep chasms/rivers, always-on HUD objective marker.

**Anti-wayfinding note**: For wild/unspoiled areas (deep forest near Kara Duvar), intentionally *reduce* signage so players feel like they are route-finding rather than walking through a theme park.

## 3. Sightlines vs. Leading Lines
- **Sightline (REAL)**: a corridor of *empty open space* giving a view into another area/landmark. A **vista** is a vantage point offering multiple distant sightlines so players can plan before committing.
- **Leading lines (FALLACY)**: don't trust converging wall trim to "mind-control" gaze. Use actual **spatial contrast** (height, density/spread, rotation off-grid, shape contrast like a round shrine inside a rectangular yard).
- **V86 Portal Fix**: `arrival` and `exitAt` in [realm86_geo.hpp](../../../src/realm86_geo.hpp) share `{0, .323, 12.6}`, placing giant cyan rings right inside the spawn camera's right frame. Spawn the player 2.5–3 m *in front* of the portal facing the distant altar vista.

## 4. Cover & Corner Design (PvE Sandbox)
- For PvE, **err toward generous cover** so players have creative routes (stealth, ranged, ritual, flank).
- Mix cover types:
  - **Soft cover**: obscures vision but not projectiles (foliage, mist, shadow, grates).
  - **Hard cover**: blocks both vision and attacks (stone pillars, thick walls).
  - **Half cover**: waist-high (elevation matters!).
  - **Full cover**: tall line-of-sight break.
- **Beveled corners** widen sightlines (harder to shake pursuers); **sharp T-junctions** let stealth players break LOS crisply.
- Avoid repetitive "waist-high cover boxes" — integrate cover into world props (market stalls, fallen roots, cargo crates, broken obelisks).
