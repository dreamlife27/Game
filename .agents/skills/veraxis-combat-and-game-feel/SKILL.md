---
name: veraxis-combat-and-game-feel
description: >-
  Designs responsive action-RPG combat, multi-phase bosses, input buffering,
  telegraphing, hitstop, posture/stagger, enemy palettes, and rhythm-synced kam drum
  mechanics for VERAXIS. Use when modifying combat feel, enemies, bosses, weapons,
  ritual tools, or encounters.
---

# VERAXIS Combat & Game Feel

Use this skill when modifying [feel21.hpp](../../../src/feel21.hpp), [age84_combat.hpp](../../../src/age84_combat.hpp), [realm86.hpp](../../../src/realm86.hpp), [defense22.hpp](../../../src/defense22.hpp), or designing **V87 (Mythological Boss)** and **V90 (Hybrid Combos)**.

## Existing VERAXIS Strengths (Preserve!)
- [feel21.hpp](../../../src/feel21.hpp): `hitPause` (34 ms light / 92 ms heavy / 68 ms finisher), shake/kick/FOV zoom punch, 4 dynamic combat lights (`feelPos[4]`), surface-specific particles (`Stone/Metal/Wood/Earth/Armor/Spirit/Flesh`), audio stereo pan.
- [age84_combat.hpp](../../../src/age84_combat.hpp): 10 ritual tools with range/LOS checks, kam drum rhythm window (`±23%`), autonomous echo ally summon.

## Known Bottlenecks to Address
1. **Hardcoded `foes[2]` cap** across `feel21.hpp`, `age84_combat.hpp`, and `realm86.hpp` — migrate to bounded dynamic pool (`MAX_FOES = 8`) for packs and boss adds.
2. **No input buffer** — add an `80–120 ms` ring/timer buffer for attack, dodge, parry, and drum notes.
3. **No posture/stagger break bar** — reward aggressive/rhythm play against bosses without inflating raw HP pools.
4. **Rhythm clock drift** — drive kam drum beat timing from the **audio device clock**, not accumulated frame `dt`.

## Quick Verification Checklist
- Every enemy/boss attack has a readable **anticipation → active → recovery** window.
- Visual telegraph distinguishes **parryable (yellow/amber)** vs **unblockable/evade (red/crimson)** attacks.
- All 3 power paths (`Norm`, `Künbit`, `Omnis`) + ritual tools have distinct counterplay (no single dominant strategy).
- Test combat regressions via `SDL_VIDEODRIVER=offscreen LIBGL_ALWAYS_SOFTWARE=1 bash baslat.sh --test-86 --hafif --sessiz` (and `--test-84`, `--test-85` when touching shared combat).

## Deep References (Load On Demand)
- [Combat Feel & Encounter Design](./references/combat-feel-and-encounters.md) — Footholds/vistas, Enemy Palette (1–5+), God of War Valkyrie matrix, Dishonored stealth boss, map balance & audio-feel lesson.
- [Boss State Machines (FSM/HSM/PDA)](./references/boss-state-machines.md) — Eliminating invalid flag combos, concurrent locomotion+action machines, multi-phase transitions.
- [Rhythm & Audio Sync](./references/rhythm-audio-sync.md) — Drift-free device clock, hit-window calibration, kam drum + hybrid combo design.
