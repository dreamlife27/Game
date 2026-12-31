# MDA Framework, Core Loops & Game Economy Design

> Primary sources (verified):
> - Hunicke, LeBlanc, Zubek (2004), [*MDA: A Formal Approach to Game Design and Game Research*](https://aaai.org/papers/ws04-04-001-mda-a-formal-approach-to-game-design-and-game-research/) (AAAI / GDC 2001–2004)
> - [Unity — *Game Economy Design Guide*](https://unity.com/resources/game-economy-design-guide) (2026)

## 1. The MDA Framework
Bridges **developer intent** and **player experience** across three linked layers:
- **Mechanics**: rules, data structures, algorithms, stats, resource tables (what the developer builds).
- **Dynamics**: runtime emergent behavior when mechanics interact with player input (what happens during play — e.g., kiting, hoarding, risk-pushing near Kara Duvar).
- **Aesthetics**: emotional responses evoked in the player (*Sensation, Fantasy, Narrative, Challenge, Fellowship, Discovery, Expression, Submission*).

**Key asymmetry**:
- Developers move **M → D → A** (author code/rules → hope feelings emerge).
- Players experience **A → D → M** (feel the mood → notice patterns → learn rules).
- **Tuning workflow**: when playtesting reveals an Aesthetic problem (e.g., "combat feels unfair" or "economy feels flat"), diagnose the *Dynamic* causing it before touching *Mechanic* numbers.

## 2. Core Loop + Meta Loop Design
Every durable RPG layers:
- **Micro Loop (seconds)**: observe telegraph → dodge/parry/drum beat → strike/cast → feedback (hitstop/particles/SFX).
- **Core Loop (minutes)**: explore area/talk/rumor → engage encounter or stealth → gather resources/materials → craft/upgrade/decide.
- **Meta Loop (hours)**: faction reputation/embargoes (`Polity23`, `World76`), spirit pacts (`Spirit85`), power-path specialization (`Norm/Künbit/Omnis`), main story revelation.

## 3. Game Economy Architecture (Single-Player & Live RPGs)
Every economy consists of four primitives:
1. **Currencies / Resources**: soft/common (e.g., VK, Lif, Hurda) vs scarce/high-value (Hücre, Yankı, Spirit Favor).
2. **Faucets (Sources)**: quests, combat loot, scavenging, trade profits, salvage. Control progression pace.
3. **Sinks (Drains)**: crafting tiers I/II/III, weapon repair, border tariffs/bribes, ritual entry costs (e.g., V86 gate `-2 Yankı, -5 sadakat`), offerings, potions. **Keep currency meaningful!**
4. **Converters**: trading/bartering between resources (e.g., Vapora merchants, Obscura high-risk swaps).

## 4. Balancing Curves & Economy Health Metrics
- **S-Curve Progression** (not linear!): fast early unlocks to build investment → steady predictable mid-game rhythm → steeper late-game prestige/mastery sinks.
- **Session-Anchored Pricing**: define costs in *minutes/encounters of play* rather than arbitrary coin numbers.
- **Name sinks BEFORE faucets**: every new faucet without a matching sink causes **inflation / mudflation** (players stockpile thousands of VK and stop engaging with trade/crafting).
- **Health Metrics to Track** (even in single-player playtests/simulations):
  - **Sink-to-Faucet Ratio** (healthy late-game target approaches `~0.8–1.0` so resources stay tense).
  - **Inflation Rate** (net balance growth over chapter/step).
  - **Currency Velocity** (how rapidly earned VK/materials re-enter shops & crafting).
  - **Days/Hours-of-Currency-on-Hand** (detects hoarding early).
- **Golden rule**: *it is far easier to loosen an economy that feels too tight than to tighten one that is already flooded.*
- **Common Mistakes**: too-generous early rewards (skips core loop), missing late-game sinks, broken converter exchange rates (creates infinite money exploits via town-to-town arbitrage).
