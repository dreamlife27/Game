# Netcode, Serialization & Latency Mitigation

*Primary source: Pierre Vigier — "Beginner's Guide to Game Networking" (https://pvigier.github.io/2019/09/08/beginner-guide-game-networking.html), synthesizing Glenn Fiedler, Gabriel Gambetta, and Valve Source Multiplayer Networking.*

## 1. Architecture & Transport Protocol
- **Client-Server (Authoritative Server) over Peer-to-Peer:** The server simulates truth, validates every input, reduces bandwidth, and stops trivial cheating.
- **Separate three layers:** *Transport* (how bytes travel) ↔ *Application Protocol* (what/how serialized) ↔ *Application Logic* (prediction/reconciliation). Abstract transport so TCP/UDP/libraries stay swappable.
- **TCP vs. UDP:**
  - **TCP** guarantees order/reliability, but lost packets stall unrelated streams (*head-of-line blocking*). Fine for turn-based, LAN, or tolerant genres (disable Nagle's algorithm!).
  - **Custom UDP** separates reliable vs. unreliable messages and independent channels (urgent input never waits behind chat).
  - **Don't reinvent from scratch prematurely:** Prefer proven UDP libraries: **ENet**, **Valve GameNetworkingSockets**, **yojimbo**, or **SLikeNet**.

## 2. Binary Serialization, Compression & Security
- **Avoid JSON/XML on hot ticks:** Pack compact binary packets with explicit **endianness** handling (or portable libraries: FlatBuffers, Cap'n Proto, cereal).
- **Bandwidth reducers (measure before adding):**
  - **Interest filtering:** Only send nearby/visible entities (saves bandwidth *and* blocks map hacks).
  - **Bit packing:** Exact bits needed (e.g., 16-value enum = `4 bits`).
  - **Quantization:** Bounded fixed-point precision for positions/rotations instead of full floats.
  - **Delta compression:** Transmit only changes since the last acknowledged snapshot.
  - **Lossless compression:** Huffman (Quake 3 style), zlib (large assets/terrain), or RLE (tiles/voxels).
- **Encryption & integrity:** Use **libsodium** key exchange per connection to prevent packet sniffing, spoofing, and trivial crafted cheats.

## 3. Latency Mitigation Techniques
| Technique | Where It Runs | Problem Solved | Key Trade-off |
| --- | --- | --- | --- |
| **Client-Side Prediction + Server Reconciliation** | Client (player avatar) | Eliminates input round-trip lag | Must replay unacknowledged inputs on mismatch |
| **Entity Interpolation** | Client (other entities) | Smooths choppy motion between snapshots | Shows others slightly in the past (extra buffer delay) |
| **Entity Extrapolation** | Client (fast movers) | Hides delay without waiting for next snapshot | Big snap errors on sudden direction changes |
| **Lag Compensation (Rewind)** | Server (hitscan/shots) | Fair hits matching shooter's screen under latency | Bounded rewind window to prevent unfair "shot behind wall" |

- **Mandatory test harness:** Always build a local **simulated latency, jitter, and packet-loss injector** plus low-tick-rate mode so netcode is tested under harsh conditions before release.
