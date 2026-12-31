# Boss & Character State Machines (FSM / HSM / Pushdown Automata)

> Primary reference: Robert Nystrom, *Game Programming Patterns* — *State* chapter.

## 1. Replace Scattered Booleans with Explicit States
Scattered flags (`isAttacking`, `isDodging`, `isStaggered`, `isWindingUp`) create illegal combinations (e.g., winding up while dead or jumping while diving). Use a **single `enum class State`** and switch on **state first, input second**.

```cpp
enum class BossState : uint8_t {
    Idle, Stalk, WindupMelee, ActiveMelee, WindupAoE,
    SummonEcho, Staggered, PhaseShift, Recover, Dead
};
```

## 2. Entry & Exit Actions
Centralize VFX, telegraph colors, audio triggers, and hitbox activation inside `onEnter(state)` and `onExit(state)`. This prevents duplicated cleanup bugs when multiple transitions enter `Staggered` or `Dead`.

## 3. Three Scalable Extensions for Action-RPGs
1. **Concurrent State Machines** (`n + m` instead of `n × m` states):
   - Separate **Locomotion/Posture** (`Idle/Walk/Dodge/Stagger`) from **Ritual/Equipment** (`Melee/Ranged/DrumRhythm/Cast`).
   - Add priority consumption rules (e.g., `Stagger` consumes/cancels `DrumRhythm` or `Attack`).
2. **Hierarchical State Machines (HSM)**:
   - Share common transitions (e.g., `Phase1` and `Phase2` sub-states inherit `Alive -> TakeDamage/Stagger/Die`).
3. **Pushdown Automata (Stack)**:
   - Great for temporary interrupts (e.g., `HitReact`, `Roar`, `DrinkPotion`, `DialoguePause`): push interrupt state on top, pop to resume prior state cleanly.

## 4. V87 Mythological Boss Phase Template
- **Phase 1 (100–65% HP)**: Readable 2-move cycle (1 yellow parryable melee + 1 red AoE) — teaches boss cadence safely.
- **Phase 2 (65–30% HP)**: `PhaseShift` invulnerability beat with safe spacing + mixup (faster standalone thrust, 1 echoing hazard/add, ritual-disruptable barrier).
- **Phase 3 (30–0% HP)**: High intensity with shorter recovery *only* if player ignores tells; clear stagger punish window triggered by kam drum or posture break.
- **Checkpoint safety**: Always record safe pre-arena anchor (never allow mid-attack save reload corruption).

## 5. Input Buffering (80–120 ms)
Store `{ActionType action; float ttl;}` when the player presses Attack/Dodge/Parry during recovery frames. Consume immediately on the first valid cancel/idle frame. Dramatically improves responsiveness without touching animation speed.
