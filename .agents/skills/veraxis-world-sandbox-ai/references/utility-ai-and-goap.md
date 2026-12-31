# Utility AI & GOAP Architecture for Living Worlds

> Primary references: Dave Mark (*Behavioral Mathematics for Game AI*, Infinite Axis Utility System), *The Shaggy Dev — An Introduction to Utility AI*, and Jeff Orkin (*Three States and a Plan: The A.I. of F.E.A.R.*, GDC 2006).

## 1. Utility AI — Living NPCs & Context-Sensitive Decisions
Best for VERAXIS's **108 NPCs** (`life75*`), merchants, rumors (`V78`), faction crises (`V79`), and non-combat routines where rigid FSMs feel robotic.

### Core Pipeline
1. **Context / Clearing House**: Query normalized `[0, 1]` world metrics (hunger/supply, town treasury, local threat/suspicion, player rep, Kara Duvar resonance, rumor age, time of day).
2. **Response Curves**: Shape each input into `[0, 1]` with tunable curves:
   - Linear: `y = m*x + b`
   - Quadratic/Exponential: low urgency until critical threshold (e.g., healing or panic).
   - Inverse logistic / S-curve: crisp transition around crisis level.
   - Example healing curve: `(1 - hpPct) / (2 * hpPct + 1)` — low at 50% HP (`0.25`), steep at 10% HP (`0.75`).
3. **Multiplicative Scoring**: Multiply all consideration scores for an action:
   - Any single `0.0` acts as a **hard gate** (impossible action = zero score, no extra `if` spaghetti).
   - Optional **compensation factor** (`modFactor = 1 - 1/N`) prevents actions with many considerations from losing unfairly to 1-consideration actions.
4. **Weights & Bucketing (Dual Utility AI)**:
   - **Buckets**: group actions by urgency tier (e.g., `Emergency/Flee` > `Combat` > `Work/Trade` > `Idle/Gossip`). Pick highest-scoring bucket first, then pick inside it.
   - **Category weights**: nudge personality traits (e.g., greedy merchant `weight_trade = 1.8`, cautious guard `weight_alert = 2.0`).
5. **Variety (Avoid Robotic Optimality)**: Pick randomly among actions within `Δ` (e.g., `0.10`) of the top score, or scale temperature with urgency (calm NPCs wander/gossip more; desperate NPCs pick strictly optimal survival actions).

## 2. GOAP — Tactical Squad & Patrol Problem Solving
Best for **Veri Rahipleri / security patrols / raid enemies** (`stealth77*`, `raid24*`) where you want emergent multi-step plans with one programmer:
- **Decouple goals from actions**: define declarative goals (`EliminateIntruder`, `ProtectCaravan`, `InvestigateSound`) and atomic actions with **preconditions, effects, and cost**.
- **Key F.E.A.R. differences from classic STRIPS**:
  1. Per-action **cost** (A* shortest/cheapest plan).
  2. No separate add/delete lists — simple world-state key/value mutations.
  3. **Procedural preconditions & effects** (e.g., check live LOS or cover availability before planning).
- **Hybrid Pattern**: Use a tiny **3-state FSM** (`Goto`, `Animate`, `UseSmartObject`) driven by GOAP plans, or a **Utility AI** selector picking which goal/plan to execute.

## 3. VERAXIS Integration Rules
- Keep all 108 NPC decision states deterministic and small (flat SoA/struct arrays) so CRC save serialization stays compact.
- Never let NPCs read cheat knowledge (e.g., player location outside vision cone or rumor propagation hops).
- Connect `World76` real stock/embargo changes directly into Utility AI considerations (e.g., shortage raises `PriceHike` / `Hoard` / `RequestCaravan` scores).
