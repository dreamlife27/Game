# Directors, Producers & RACI Matrix

*Primary sources: Gameheim Docs — "Game Production Pipeline: Milestones to Gold" (https://www.gameheim.com/docs/game-production-pipeline-milestones); A Sound Effect — "Demystifying Game Audio Mixing" (https://www.asoundeffect.com/game-audio-mixing-demystified/) (cross-discipline approval gates).*

## 1. Role Definitions & Boundaries

| Role | Core Question Owned | Primary Responsibilities | Failure Mode When Missing |
| --- | --- | --- | --- |
| **Studio Head / CEO** | *Why does this studio exist and stay solvent?* | Strategy, funding, studio culture, hiring/org health, publisher/partner deals, portfolio bets | Studio builds a great game and runs out of runway or direction |
| **Executive Producer (EP)** | *Does the project align with business & publishing reality?* | Multi-project or publisher alignment, master budget, executive stakeholder sign-off, greenlight/cancel calls | Misaligned expectations between studio reality and funding/market |
| **Producer** | *Will the team ship the agreed scope on time and sustainably?* | Schedules, milestone definitions, dependency tracking, risk register, resource capacity, unblocking leads | Constant deadline slips, hidden blockers, unsustainable crunch |
| **Associate Producer (AP)** | *Are daily handoffs and boards accurate right now?* | Task hygiene, sprint tracking, meeting notes/action items, build notes, cross-team coordination | Stale boards, missed handoffs, engineers waiting on specs/assets |
| **Creative Director** | *Does every discipline feel like one cohesive world and fantasy?* | High-level vision across Art, Audio, Narrative, and Design; tonal consistency; pillar defense | Disjointed tone where art, music, writing, and gameplay fight each other |
| **Game Director** | *Is the game fun, coherent, and hitting its quality bar?* | Day-to-day creative/product leadership, playtest feedback direction, feature prioritization, sign-off on core feel | Design-by-committee, incoherent gameplay loops, weak prioritization |
| **Lead Game Designer** | *Do all design systems fit together cleanly on paper and in play?* | Owns GDD integrity, mentors Systems/Mechanics/Level/Economy/Combat/Narrative designers, resolves rule conflicts | Contradictory mechanics, runaway progression curves, redundant UI |

*(Note: Small/indie studios often combine Creative Director + Game Director or Producer + EP, yet keeping the **hats** distinct prevents one concern from silently overriding another.)*

## 2. Decision RACI Matrix

**R** = Responsible (executes), **A** = Accountable (final sign-off), **C** = Consulted, **I** = Informed.

| Decision | CEO | EP | Producer | AP | Creative Dir | Game Dir | Lead Designer |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Studio budget & funding | A | R | C | I | I | C | I |
| Milestone schedule & scope cut | I | A | R | C | C | C | C |
| Creative pillars & tone shift | I | I | C | I | A | R | C |
| Core gameplay loop change | I | I | C | I | C | A | R |
| Daily sprint/board upkeep | I | I | A | R | I | I | C |
| Feature spec conflict resolution | I | I | C | I | C | A | R |
| Ship / Hold release decision | A | R | R | I | C | R | C |

## 3. Healthy Conflict Resolution Rules
1. **Vision vs. Time:** When scope exceeds capacity, present 3 explicit options: **(a) Cut/defer scope**, **(b) Extend schedule**, or **(c) Add capacity** — never pretend all three stay fixed.
2. **Evidence over ego:** Tie creative overrides to playtest observations, player readability, or milestone pillars.
3. **One accountable owner per gate:** Avoid split sign-offs that cause endless rework loops (especially between Art/Audio/Design right before Beta/Gold).
