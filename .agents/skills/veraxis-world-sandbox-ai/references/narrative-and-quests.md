# Branching Narrative, Quests & Dialogue Architecture

> Primary references: StraySpark (*Designing Dialogue Trees That Don't Suck*), Emily Short interactive storytelling patterns, and *Game Narrative Design* best practices.

## 1. Avoiding the False Choice Problem
A choice where A, B, and C all lead to the exact same quest step trains players to mash skip. Every *meaningful* decision needs:
1. **Visible consequences** (NPC returns, faction banner/patrol changes, price/supply shifts, combat modifier).
2. **Information-driven dilemma** (enough context to care, no obvious "correct" answer).
3. **Delayed / irreversible weight** (some payoffs immediate, some hours later, some at the finale).

*Flavor dialogue* (personality/lore questions) is fine as non-branching — just don't disguise it as a fake moral choice.

## 2. The 90 / 9 / 1 Branching Budget
| Model | Target Share | Structure | Scope Cost |
|---|---|---|---|
| **Hub-and-Spoke** | ~90% | Central node → explore spokes in any order → return | Linear (safe) |
| **Diamond** | ~9% | Diverge on choice → reconverge at resolution with **changed world state** | Moderate |
| **Waterfall** | ~1% | Permanent irreversible split (e.g., final faction/power path) | Exponential |

## 3. Flat Flags Over Spaghetti Trees
Never encode game state inside nested dialogue trees. Keep trees flat and gate individual nodes with external flags:
- Quest flags (`realm86_choice`: 0=none, 1=freed, 2=archived)
- Knowledge flags (`knows_eren_echo`, `heard_embargo_rumor`)
- Relationship/reputation flags (`Polity23::s.rep[Outnodes] > 50`)
- Inventory/material checks (`rpg.material[3] >= 2`)

**Anti-softlock rule**: Gate *critical* progression info behind story progress/world flags, never behind a single missable dialogue option.

## 4. High-Impact NPC Memory (Low Engineering Cost)
- **Track**: met before? (1 bit), key quest outcomes, learned secrets, faction allegiance.
- **Don't track**: minor weather chatter or exact wording of every reply.

## 5. Dialogue Writing & Verification Rules
- **NPC lines**: 1–3 concise sentences per bubble. **Player options**: 5–10 words showing clear intent.
- **Show, don't exposit**: let burned huts, sparse market stalls, or patrol armor show the crisis; dialogue adds *why it hurts*.
- **4-Test Rule per Branch Point**: (1) Option A, (2) Option B, (3) revisiting quest giver after each, (4) secondary NPC reactions referencing the choice. (Already note: V86's `archive` choice and defeat-return should both have automated test coverage!)
- **Concrete V86 → V87 hook**: tie `Realm86::s.choice` (`1=Outnodes freed`, `2=Techmenders archived`) to Vapora NPC barks, patrol alertness, AND a tangible mechanic inside V87's boss fight.
