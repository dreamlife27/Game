---
name: gamedev-design-physics-and-ux
description: >-
  Comprehensive guide to formal game design (MDA framework), core loops, balanced game economies
  (faucets/sinks/curves), deterministic fixed-timestep physics loops, and game accessibility/UX standards.
  Derived from Hunicke/LeBlanc/Zubek MDA (AAAI 2004), Unity Game Economy Design Guide, Glenn Fiedler
  (Fix Your Timestep!), and Game Accessibility Guidelines. Use when designing systems, progression,
  economies, physics/simulation loops, HUD/UI, controls, or accessibility options.
---

# Game Design, Simulation Physics & UX/Accessibility

Foundational cross-discipline engineering & design standards compiled from accepted industry sources:
- **Hunicke, LeBlanc, Zubek (2004)**: *MDA: A Formal Approach to Game Design and Game Research* (AAAI / GDC)
- **Unity**: *Game Economy Design Guide* (2026)
- **Glenn Fiedler**: *Fix Your Timestep!* (Gaffer On Games)
- **Game Accessibility Guidelines**: Full Reference Checklist (Basic / Intermediate / Advanced)

## Core Discipline Rules
1. **Design with MDA**: Define target **Aesthetics** (player emotions) first → derive **Dynamics** (runtime behavior) → tune **Mechanics** (code/rules/data) iteratively.
2. **Map Economy Faucets vs. Sinks**: Before adding any currency/material reward (VK, Lif, Hurda, Hücre, Yankı), define its matching sink and verify progression forms a satisfying S-curve.
3. **Decouple Simulation from Rendering**: Run physics, combat cooldowns, and AI ticks on a **fixed-timestep accumulator** (`dt = 1/60` or `1/100`), clamp `frameTime` against spiral-of-death, and interpolate render state with `alpha = accumulator / dt`.
4. **Ship Accessible Defaults**: High-contrast UI, remappable controls, hold-vs-toggle alternatives, clear text+visual+audio redundancy (never color alone or sound alone!), adjustable FOV/speed/volume channels, and autosave + manual save.

## Deep References (Load On Demand)
- [MDA Framework, Core Loops & Economy Design](./references/mda-loops-and-economy.md) — The 8 MDA aesthetics, faucets/sinks/converters, S-curve progression, economy health metrics, inflation fixes.
- [Fixed Timestep & Simulation Loop](./references/fixed-timestep-and-simulation.md) — Fixed vs variable vs semi-fixed vs accumulator+interpolation C++ loop, spiral-of-death clamp, quaternion `slerp`.
- [Game Accessibility & UX Guidelines](./references/accessibility-and-qa.md) — Complete Motor, Cognitive, Vision, Hearing, Speech, and General checklist prioritized into Basic / Intermediate / Advanced.
