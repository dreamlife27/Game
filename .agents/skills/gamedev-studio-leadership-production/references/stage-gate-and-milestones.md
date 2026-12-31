# Stage-Gate Pipeline & Milestones

*Primary source: Gameheim Docs — "Game Production Pipeline: Milestones to Gold" (https://www.gameheim.com/docs/game-production-pipeline-milestones).*

## 1. Standard Game Production Phases

| Phase | Primary Goal | Team / Work Profile | Exit Gate (Definition of Done) |
| --- | --- | --- | --- |
| **Concept** | Validate pitch, audience, pillars, and fantasy | Small core crew; rapid throwaway prototypes | Pitch approved; core loop feels fun in rough form |
| **Pre-production** | Prove the game *can* be built at target quality | Pipeline tests, vertical slice, art/audio style guides, architecture | **Vertical Slice** passes all disciplines at final quality bar |
| **Production** | Build bulk content and features at sustainable velocity | Full pipeline across design, code, art, audio, narrative | All planned systems and core gameplay mechanics integrated |
| **Alpha** | **Feature complete**, playable end-to-end | Missing/placeholder assets allowed; major bugs tolerated | Zero missing core features; golden path playable start to finish |
| **Beta** | **Content complete**; shift to stability and polish | Bug fixing, performance, lighting/mix passes, LQA | All content locked; zero ship-blocking progression bugs |
| **Gold** | Approved release candidate (RC) | Final regression, certification/TRC, packaging, smoke checks | Signed-off RC build archived with reproducible scripts |
| **Live / Post-launch** | Patches, balance, events, community support | Hotfix triage, telemetry review, roadmap updates | Stable uptime, patch regression passing, clear rollback plan |

### What Makes a Vertical Slice Real?
- A **vertical slice** is a short, representative section built to **final shippable quality** across *every* discipline simultaneously (art, animation, design, code, UI, audio).
- Purpose: prove technical/artistic feasibility *and* calibrate realistic time/cost estimates for full production before scaling content.
- Warning: Do not confuse a *beautiful corner* (art-only diorama without gameplay/AI/audio) with a true vertical slice.

## 2. Two Types of Milestones

| Type | Completion Mechanism | Best Used For |
| --- | --- | --- |
| **Linked to tasks** | Completes automatically when every linked task reaches `Done` | Concrete deliverables: vertical slice, feature-complete Alpha build, combat system migration |
| **Ad-hoc** | Manually signed off by a Lead/Director/Producer | External gates: publisher review, festival demo, certification submission |

### Hygiene Rules for Milestones
- Never declare a milestone "done" in a meeting while linked tasks remain open.
- Completed phases stay locked ahead of open phases. If a reopened blocker affects an earlier phase, explicitly roll back status and notify affected disciplines rather than hiding open work inside a later phase.
- Pair every milestone with a **capacity check**: compare remaining estimated hours against real available hours (excluding holidays/meetings/unexpected rework) weeks before the deadline so crunch is spotted early.

## 3. Applying Stage-Gates to VERAXIS
- Treat each numbered version (`V86`, `V87`, ...) as a **mini-milestone** with explicit exit gates:
  1. Code compiles cleanly (`bash derle.sh`) with zero *new* warnings.
  2. All shaders pass `glslangValidator`.
  3. Headless automated checks pass (`SDL_VIDEODRIVER=offscreen LIBGL_ALWAYS_SOFTWARE=1 bash baslat.sh --test-86 --hafif --sessiz`), covering core mechanic + negative case + CRC + migration.
  4. Visual capture verified (`--capture-*`) before claiming readability or art improvements.
  5. Documentation updated honestly (`VXX.md`, `CHANGELOG.md`, `PROJECT_CONTEXT.md`, `ROADMAP.md`).
