# Backend Architecture, Matchmaking & Fleet Scaling

*Primary source: Black Coffee — "Game Server Programming: Matchmaking, Fleets, and Live Ops" (https://www.blackcoffee.app/blog/game-server-programming).*

## 1. Split Stateless Services from Stateful Hosts
| Tier | State Model | Responsibilities | Scaling Unit |
| --- | --- | --- | --- |
| **Auth & Profile API** | Stateless REST / gRPC | Login tokens, inventory reads, store validation | Horizontal containers behind load balancer |
| **Lobby & Matchmaker** | In-memory + Redis queue | Party state, MMR skill matching, ping region buckets | Regional matcher workers per shard |
| **Dedicated Game Server** | Stateful headless loop | Fixed-tick physics, hit validation, match state | One container/VM process per active match |
| **Persistence Store** | SQL + distributed cache | Currency, XP, cosmetics, leaderboards | Partitioned DB shards + write batching |

- **Instanced Match Server** (short-lived session, e.g., 20-min arena) vs. **World Shard** (persistent continuous zone holding hundreds of players).
- Match compiled server simulation language (e.g., C++/C#) to the game engine when shared physics/hitboxes are critical.

## 2. Matchmaking Queue Design
Balance three competing constraints: **wait time**, **MMR fairness**, and **regional ping**.
- Use **expanding search windows**: start tight (e.g., `±50 MMR`, `<50 ms` ping). Every ~10 s without a match, widen allowed MMR spread and permit secondary nearby regions.
- Once locked, the fleet orchestrator reserves an idle headless server (e.g., Kubernetes + Agones or cloud fleet manager) and hands short-lived signed join tickets to each client.

## 3. Fleet Capacity Math (Template)
Compute safe host density from measured per-match CPU *and* RAM budgets (taking the tighter bound), reserving OS/sidecar headroom:
- Example (`60 Hz` = `16.67 ms/tick`, 10-player match using `0.45 vCPU` & `350 MB RAM`, 8 vCPU / 16 GB node leaving 1 vCPU + 2 GB for OS):
  - CPU limit: `floor(7.0 / 0.45) = 15` matches
  - RAM limit: `floor(14336 / 350) = 40` matches
  - **Safe density:** `15` active matches (`150` players/node)
  - For `30,000 CCU`: `30,000 / 150 = 200` active nodes + **`~10%` warm standby (`+20` nodes)** so lobbies never stall on cold VM boots.

## 4. Preventing Launch Outages & Thundering Herds
- **Exponential backoff with jitter:** Client retries scatter randomly instead of hammering Auth APIs simultaneously after a patch/disconnect.
- **Write-behind batching:** Buffer rapid XP/stat updates in memory; flush final match summaries once per round instead of hitting SQL on every kill/hit.
- **Graceful drain:** During patch deploys, mark old game servers as `draining` so active matches finish cleanly while new lobbies route to updated hosts.
- **Load test before launch:** Spawn headless bots (e.g., 200+ simulated clients) to profile tick variance and DB lock contention.
