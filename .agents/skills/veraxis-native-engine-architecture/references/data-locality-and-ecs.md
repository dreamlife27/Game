# Data Locality, Cache Efficiency & ECS-Lite in C++17

> Primary reference: Robert Nystrom, *Game Programming Patterns* — *Data Locality* chapter (drawing on Tony Albrecht's *Pitfalls of Object-Oriented Programming* and Richard Fabian's *Data-Oriented Design*).

## 1. Why Data Layout Beats Micro-Syntax Tricks
Modern CPUs stall for **hundreds of cycles** on a main-memory cache miss. Reading 1 byte loads an entire **64–128 byte cache line**. Pointer chasing (`entities[i]->ai()->update()`) can be **10×–50× slower** than walking contiguous flat arrays.

## 2. Three High-Leverage Patterns for VERAXIS
1. **Contiguous Flat Component Arrays**:
   - Store homogeneous `NpcHot`, `Foe`, `Particle`, `Projectile`, and `Light` records contiguously by value (`struct T arr[N]`), NOT arrays of heap pointers.
   - Avoid virtual methods in hot per-frame loops (VERAXIS already compiles with `-fno-exceptions -fno-rtti` — keep it data-oriented!).
2. **Packed Active Pool (Swap-Remove, Zero Branching)**:
   - Keep active items packed at `[0 .. numActive - 1]`; remove by swapping with `arr[--numActive]`.
   - Eliminates `if (active)` checks, cache waste on dead slots, and branch mispredictions.
   - Ideal for replacing `foes[2]` (`MAX_FOES = 8`), particles, combat beams, and active rumors.
3. **Hot / Cold Splitting**:
   - Split per-frame fields (**hot**: `pos`, `vel`, `hp`, `state`, `timer`, `yaw`) from rare fields (**cold**: `name`, `backstory`, `questLines`, `lootTable`, `portraitId`).
   - Example: VERAXIS's **108 NPCs** (`life75*`) only need compact hot structs during movement/vision updates; biography text belongs in cold parallel arrays indexed by `npcId`.

## 3. Profiling Before Optimizing
- Never guess cache bottlenecks. Measure with **Cachegrind**:
  ```bash
  valgrind --tool=cachegrind ./Veraxis --test-86 --hafif --sessiz
  cg_annotate cachegrind.out.<pid> | head -n 40
  ```
- Remember: **single-threaded contiguous writes** win; if multi-threading later, pad per-thread writable structs to 64-byte cache-line boundaries to avoid false sharing.

## 4. Taming the 184-Header Unity Build
- God-node audit from `graphify` (`V`: 320, `message()`: 132, `norm()`: 127, `keyDown()`: 108, `decide()`: 101, `checkpoint()`: 97) confirms high coupling in `src/game.hpp` (1,419 lines).
- Refactor incrementally: extract pure data headers (`*_types.hpp`) + decoupled subsystems rather than rewriting everything at once.
- When compiling slows down, keep new heavy math/parsers in separate `.cpp` translation units or guard slow test suites behind a build flag.
