# Combat Feel, Encounter Design & Boss Architecture

> Primary references: *The Level Design Book* — Encounter & Map Balance (Andrew Yoder, Jason de Heras / God of War 2018, Dana Nightingale / Dishonored, David Sirlin).

## 1. Encounter Structure ("Combat Story")
Every fight needs a **Beginning → Middle → End**:
- **Beginning (Foothold — solving "the door problem")**: Give players 1 of 3 footholds so they read the arena instead of fighting from a doorway:
  1. *Player ambushes enemies* (open-world camps, Vardün patrols).
  2. *Enemies ambush player* (use sparingly — never punish harshly on surprise).
  3. *Vista + one-way entrance* (best for **V87 mythological boss** — player observes silhouette/arena before committing).
- **Middle**: Waves, phase shifts, dynamic terrain hazards, clear tactical counters.
- **End**: Unmistakable victory/defeat beat + persistent world/faction consequence.

## 2. Enemy Palette Budget
Keep simultaneous enemy archetypes focused for readability:
| # Types | Role | Player Experience |
|---|---|---|
| 1 | Tutorial / breather | Isolate and learn one telegraph |
| 2 | Standard encounter | Complementary pair (e.g., melee Warden + ranged AoE Weaver in V86) |
| 3 | Complex climax | Demanding relationship triangle |
| 4 | Faction brawl | Best as 2v2 so factions also fight each other |
| 5+ | Slaughter chaos | Player mentally filters back down to 1–2 priorities |

## 3. Telegraphing & Fair Boss Movesets (God of War Valkyrie Pattern)
- Group moves into **consistent anticipation timings** so players learn parry rhythm cleanly.
- Use **clear color + silhouette + sound tells**:
  - **Parryable (yellow/amber FX)**: Rewarding window; slight recovery opening on parry.
  - **Unblockable (red/crimson FX)**: Forces dodge/reposition; low tracking so side-dodge feels fair.
  - **Mixups**: Reuse existing moves with altered startup chains (e.g., removing a swipe before a thrust in Phase 2) to multiply perceived variety with **zero extra animation cost**.
- **Anti-cheese & Anti-sponge**: Avoid inflating boss HP to pad fight length. Give distinct vulnerability windows (e.g., kam drum stagger, environmental break, echoed Eren shield-crack from V86 decision).

## 4. Supporting All Player Personas (Immersive-Sim / Dishonored Pattern)
Design every major encounter (including V87 boss) with a concise flowchart checking:
- **Direct Melee/Parry** build
- **Ranged / Energy** build
- **Ritual / Rhythm (Kam Drum + 10 tools)** build
- **Stealth / Evasion** (or retreat/de-escalation where narrative permits, like Daud in *Dishonored*)
- **Faction/Spirit Pact** tie-in (e.g., Böri damage vs Kır At mobility vs Gök Kartal duration vs Eşikteki Yankı ally).

## 5. Audio-Feel & Perceived Balance
*Lesson from Wolfenstein: Enemy Territory (Thompson vs MP40)*: two weapons with **identical stats** felt unbalanced solely because the Thompson had deeper bass audio. Before nerfing/buffing numbers, audit hitstop, pitch-shifted SFX layers, screen shake, and recoil. Players are usually right about *the problem* even when wrong about *the cause*.

## 6. Tuning Rule of Thumb
- Avoid **dominant strategies** (if one ritual tool solves every fight, raise its risk/resonance cost or give enemies resistances).
- On first balance pass, **double or halve** a knob to feel the difference — tiny 5% tweaks mask real feel issues.
- Add **positive feedback** (combo meter / spirit resonance charge) balanced by **negative feedback** (high resonance increases Kara Duvar penalties and patrol perception).
