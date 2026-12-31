---
name: veraxis-world-sandbox-ai
description: >-
  Guides sandbox map layout, wayfinding, sightlines, cover design, living-world
  NPC routines via Utility AI/GOAP, systemic politics/economy, and branching quest/dialogue
  architecture in VERAXIS. Use when designing maps, quests, factions, rumors, NPCs, or world states.
---

# VERAXIS World, Sandbox & Living AI

Use this skill when modifying spatial layouts ([realm86_geo.hpp](../../../src/realm86_geo.hpp), [scene.hpp](../../../src/scene.hpp), [road_scene.hpp](../../../src/road_scene.hpp)), living-world systems (`life75*`, `world76*`, `stealth77*`, `polity23*`, `spirit85*`), or branching dialogue/quests.

## Core Design Guardrails (from `AGENTS.md` & `GDD.md`)
- Preserve **physical walkable city roads** and border checks — ritual/dimensional portals (like V86 Ulu Kök) are narrative exceptions, never generic city fast-travel teleports.
- Tie every living-world mechanic to **real stock, town treasury, NPC routine, political state, and CRC-protected save fields** (use a new save file / migration; never overwrite old saves).
- Avoid "unearned" dialogue branches — choices should change **visible world state, NPC memory, faction patrols, or boss encounters**.

## Quick Design Checklist
- **Wayfinding**: Build landmarks, vistas, and empty-space sightlines first; layer lighting/color contrast and signage second; treat HUD markers as a fallback.
- **Cover & Corners**: Give PvE encounters rich cover choices (soft/hard/half/full) and beveled vs sharp corners to support stealth, ranged, and melee playstyles.
- **NPC AI**: Replace rigid `if/else` templates with normalized **Utility AI** scores (0–1 response curves, buckets, trait weights) or **GOAP** action plans for patrol/tactical squads.
- **Narrative**: Aim for **90% Hub-and-Spoke, 9% Diamond, 1% Waterfall**; store world state in flat flags rather than nested dialogue trees.

## Deep References (Load On Demand)
- [Level Design, Wayfinding & Spatial Composition](./references/level-design-wayfinding.md) — Kevin Lynch's 5 elements, subtle→direct % table, sightlines vs leading lines, cover & portal vista fix.
- [Utility AI & GOAP Architecture](./references/utility-ai-and-goap.md) — Dave Mark response curves, clearing house, bucketing, Jeff Orkin GOAP (*Three States and a Plan*).
- [Branching Narrative & Quest State Architecture](./references/narrative-and-quests.md) — Avoiding false choices, Hub/Diamond/Waterfall, NPC memory rules, anti-softlock gating, 4-test rule.
