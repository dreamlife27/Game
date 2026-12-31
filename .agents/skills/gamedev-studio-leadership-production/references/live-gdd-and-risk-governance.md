# Living GDD, Decision Logs & Risk Governance

*Primary sources: Gameheim Docs — "Game Production Pipeline: Milestones to Gold" (https://www.gameheim.com/docs/game-production-pipeline-milestones); Unity QA Guide (https://unity.com/how-to/testing-and-quality-assurance-tips-unity-projects).*

## 1. Living GDD vs. Dead Wiki
- Keep the **GDD** brief, indexed, and tied to active pillars — giant static prose documents drift from actual code within weeks.
- Note for **VERAXIS**: `GDD.md` is currently a synthesized summary from past context; if the user supplies the original GDD, read and treat it as the authoritative source before updating pillar docs.
- Separate **source of truth** clearly:
  - *Pillar & Design Intent* → `GDD.md`
  - *What actually shipped* → `CHANGELOG.md` + version notes (`V86.md`, etc.)
  - *True current technical state & open gaps* → `PROJECT_CONTEXT.md`
  - *Completed vs. planned work* → `ROADMAP.md`

## 2. Architecture & Design Decision Log (Compact Format)
Whenever making a non-trivial studio decision (e.g., combat cap, save schema, rendering pipeline upgrade), record 5 lines:
- **Decision:** What was chosen.
- **Context / Problem:** Why it had to be decided now.
- **Rejected Alternatives:** What was intentionally *not* built (prevents re-debating every sprint).
- **Consequences / Trade-offs:** Performance, save compatibility, UX, or schedule costs.
- **Owner & Milestone:** Who signed off and when it takes effect.

## 3. Scope Creep Defense & Risk Register
Classify risks by **Probability × Impact** (Low / Medium / High) and attach a concrete mitigation trigger:
- **Technical Debt Risk:** e.g., VERAXIS unity-build warnings, raw uncompressed textures (`~96 MB`), or single shadow map limiting readability → schedule incremental refactors *between* content pushes.
- **Save-Compatibility Risk:** New save fields silently corrupting old saves → enforce legacy CRC + migration tests and write new saves without overwriting old files.
- **Dependency Bottleneck:** Audio, VFX, and LQA blocked until mechanics/strings freeze → schedule explicit **feature freeze** and **string freeze** dates before Beta/LQA.
- **Burnout / Crunch Risk:** Unplanned rework near deadlines → maintain a `15–20%` buffer in every milestone for integration bugs and tuning.

## 4. Cut Criteria (Shipping With Quality)
When cutting features to protect launch quality:
1. Cut **breadth** (extra biomes, redundant weapons, low-impact mini-games) before cutting **depth/polish** (core combat feel, save integrity, readability, accessibility).
2. Keep the **golden path** (core narrative + combat + progression + endings) 100% tested end-to-end.
3. Log deferred ideas cleanly under *Planned* in `ROADMAP.md` instead of leaving half-wired stubs inside playable paths.
