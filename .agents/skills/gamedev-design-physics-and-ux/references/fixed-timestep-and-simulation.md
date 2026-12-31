# Deterministic Fixed Timestep & Simulation Loop

> Primary source (verified): Glenn Fiedler, [*Fix Your Timestep!*](https://gafferongames.com/post/fix_your_timestep/) (Gaffer On Games, 2004).

## 1. Why Variable `dt = frameTime` Breaks Games
Passing raw variable frame times into physics, springs, timers, or collision causes:
- Different jump heights / dodge distances / hit-windows at 30 FPS vs 60 FPS vs 144 FPS.
- Spring explosions, tunneling through walls/floors, and flaky automated tests.
- Non-reproducible bugs between software GL (low FPS) and hardware GPU (high FPS).

## 2. The Gold-Standard Pattern: Accumulator + State Interpolation
**Key mental flip**: *"The renderer produces time; the simulation consumes it in discrete fixed `dt`-sized steps."*

```cpp
double t = 0.0;
constexpr double dt = 1.0 / 60.0; // or 0.01 (100 Hz) for crisp physics
double currentTime = hires_time_in_seconds();
double accumulator = 0.0;

State previousState, currentState;

while (running) {
    double newTime = hires_time_in_seconds();
    double frameTime = newTime - currentTime;
    // Clamp against "spiral of death" (debugger pause, alt-tab, lag spike)
    if (frameTime > 0.25) frameTime = 0.25;
    currentTime = newTime;

    pollInputs(); // Capture raw events cleanly outside the fixed loop
    accumulator += frameTime;

    while (accumulator >= dt) {
        previousState = currentState;
        stepSimulation(currentState, t, dt); // Always exact dt!
        t += dt;
        accumulator -= dt;
    }

    const double alpha = accumulator / dt; // [0.0 .. 1.0)
    State renderState = lerp(previousState, currentState, alpha); // slerp for quaternions
    render(renderState);
}
```

## 3. Guarding Against the "Spiral of Death"
If simulating `dt` seconds takes *longer* than `dt` real seconds (e.g., on slow CPUs or software OpenGL), the accumulator grows forever.
- **Mitigation 1**: Clamp incoming `frameTime` (e.g., `<= 0.25 s`).
- **Mitigation 2**: Keep simulation cost well below the tick budget (profile hot loops with Cachegrind!).
- **Mitigation 3**: Cap max sub-steps per render frame (e.g., `4–8`) so the game temporarily slows rather than freezing completely.

## 4. Practical Checklist for VERAXIS
- **Physics / Hitboxes / Cooldowns / Boss FSM**: advance strictly with fixed `dt`.
- **Transient FX / Camera Shake / Hitstop (`Feel21::realTick`)**: real unscaled time for crisp hit-freeze feel (hitstop pauses simulation `dt` while camera shake decays smoothly).
- **Kam Drum Rhythm**: sync beat phase to the **audio hardware sample cursor**, not accumulated render frames.
- **Tests (`--test-86`)**: deterministic fixed `dt` guarantees identical combat/collision outcomes on every machine!
