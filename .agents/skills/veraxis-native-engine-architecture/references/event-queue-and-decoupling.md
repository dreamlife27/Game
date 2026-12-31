# Ring-Buffer Event Queue & System Decoupling

> Primary reference: Robert Nystrom, *Game Programming Patterns* — *Event Queue* chapter.

## 1. When to Use an Event Queue
Use an Event Queue when you need to decouple **when** an event happens from **when** it is processed (push vs pull):
- **Combat → Audio / SFX**: aggregate simultaneous hits in the same frame so playing 2 identical hit sounds doesn't clip at 2× volume (play loudest once!).
- **Combat / Ritual → Rumors / Politics / Tutorials / Spirit Loyalty**: keep `age84_combat.hpp` and `realm86.hpp` free of direct calls into UI banners, rumor tables, and town economy.
- **Audio thread safety**: game thread pushes sound commands; audio callback pulls without blocking rendering.

## 2. Minimal Zero-Allocation C++17 Ring Buffer
No heap allocations, no linked lists, cache-friendly:
```cpp
enum class EventKind : uint8_t {
    EnemyKilled, HitImpact, RitualCast, RumorSeeded,
    FactionShift, QuestFlagChanged, PlaySfx
};

struct GameEvent {
    EventKind kind;
    int16_t a, b;      // IDs (npcId, foeIdx, factionId, sfxId)
    float x, y, z, val; // Captured snapshot! World may change before processing
};

template<size_t N> // N = power of two or fixed cap (e.g., 128)
struct EventQueue {
    GameEvent buf[N];
    size_t head = 0, tail = 0;

    bool push(const GameEvent& e) {
        size_t next = (tail + 1) % N;
        if (next == head) return false; // Overflow guard
        buf[tail] = e;
        tail = next;
        return true;
    }
    bool pop(GameEvent& out) {
        if (head == tail) return false;
        out = buf[head];
        head = (head + 1) % N;
        return true;
    }
};
```

## 3. Three Classic Pitfalls to Guard Against
1. **Stale world state**: Because events execute later, **capture snapshot values** (enemy type, damage, position) at enqueue time instead of storing raw pointers/indices that might be reused or dead.
2. **Feedback loops**: System A emits → System B handles and emits → System A re-triggers infinitely. Rule: **avoid emitting new events from inside an event handler**, or cap drain count per tick + log event chains in debug mode.
3. **One giant global bus**: Prefer small domain-scoped queues (`AudioQueue`, `WorldEventQueue`) over an unbounded god-singleton.

## 4. Ownership Rule (No Leaks)
For VERAXIS's fixed POD `GameEvent` structs, **the queue owns the data by value** — zero `new`/`delete`, zero `shared_ptr`, 100% compatible with `-fno-exceptions -fno-rtti`.
