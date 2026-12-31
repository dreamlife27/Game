#!/usr/bin/env python3
"""Offline baker: Mesh2Motion CC0 BVH combat/action clips -> src/m2m_actions_data.hpp.

Applies the verified Blender Z-up -> VERAXIS Y-up transform (x, z, -y) before
computing Mocap36/Rig-aligned local features (non-cyclic one-shot actions:
Slash, Block, Roll).
"""
from __future__ import annotations

import re
from pathlib import Path
import numpy as np
from scipy.spatial.transform import Rotation

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "SanatKaynaklari" / "Mesh2Motion"

# (enum_name, filename, clamp_pelvis_min, pelvis_scale)
CLIPS = [
    ("Slash", "m2m_sword-regular-a-30hz.bvh", -0.14, 0.55),
    ("Block", "m2m_sword-block-30hz.bvh", -0.12, 0.55),
    ("Roll", "m2m_roll-30hz.bvh", -0.32, 0.45),
    ("SlashB", "m2m_sword-regular-b-30hz.bvh", -0.14, 0.55),
    ("SlashC", "m2m_sword-regular-c-30hz.bvh", -0.16, 0.55),
    ("HitChest", "m2m_hit-chest-30hz.bvh", -0.10, 0.50),
    ("HeavySlam", "m2m_two-handed-overhead-slam-30hz.bvh", -0.18, 0.55),
]
SAMPLES = 32
FEATURES = 18


def parse_m2m_bvh_y_up(path: Path) -> dict[str, object]:
    header, motion = path.read_text(encoding="utf-8").split("MOTION", 1)
    tokens = re.findall(r"\{|\}|[^\s{}]+", header)
    i = 1
    joints = []
    channels = 0

    def read_joint(parent: int) -> None:
        nonlocal i, channels
        tag, name = tokens[i : i + 2]
        i += 2
        if tag == "End":
            name = f"End{len(joints)}"
        assert tokens[i] == "{"
        i += 1
        idx = len(joints)
        joints.append({"name": name, "parent": parent, "offset": None, "begin": channels, "ch": []})
        while tokens[i] != "}":
            if tokens[i] == "OFFSET":
                joints[idx]["offset"] = np.array([float(t) for t in tokens[i + 1 : i + 4]])
                i += 4
            elif tokens[i] == "CHANNELS":
                n = int(tokens[i + 1])
                joints[idx]["begin"] = channels
                channels += n
                joints[idx]["ch"] = tokens[i + 2 : i + 2 + n]
                i += 2 + n
            else:
                read_joint(idx)
        i += 1

    read_joint(-1)
    lines = [ln.strip() for ln in motion.strip().splitlines() if ln.strip()]
    n = int(lines[0].split(":")[1])
    dt = float(lines[1].split(":")[1])
    v = np.array([[float(t) for t in row.split()] for row in lines[2:]], dtype=float)
    assert v.shape == (n, channels)

    p = np.zeros((n, len(joints), 3))
    r = np.zeros((n, len(joints), 3, 3))
    identity = np.eye(3)
    for j, a in enumerate(joints):
        offset = np.tile(a["offset"], (n, 1))
        angles = []
        seq = ""
        for k, c in enumerate(a["ch"]):
            if c.endswith("position"):
                offset[:, "XYZ".index(c[0])] += v[:, a["begin"] + k]
            else:
                seq += c[0]
                angles.append(v[:, a["begin"] + k])
        rot = (
            Rotation.from_euler(seq, np.stack(angles, axis=1), degrees=True).as_matrix()
            if angles
            else np.tile(identity, (n, 1, 1))
        )
        par = a["parent"]
        if par < 0:
            p[:, j] = offset
            r[:, j] = rot
        else:
            p[:, j] = p[:, par] + np.einsum("nij,nj->ni", r[:, par], offset)
            r[:, j] = r[:, par] @ rot

    # Verified Blender Z-up (x right, y back, z up) -> VERAXIS Y-up (x right, y up, z forward)
    p = np.stack([p[..., 0], p[..., 2], -p[..., 1]], axis=-1)

    names = {a["name"]: idx for idx, a in enumerate(joints)}
    get = lambda s: p[1:, names[s]]
    x = get("RightUpLeg") - get("LeftUpLeg")
    x[:, 1] = 0.0
    x /= np.maximum(1e-6, np.linalg.norm(x, axis=1, keepdims=True))
    y = np.broadcast_to([0.0, 1.0, 0.0], x.shape)
    z = np.cross(y, x)
    axes = np.stack((x, y, z), axis=1)

    leg = np.mean([np.linalg.norm(joints[names[s]]["offset"]) for s in ("LeftLeg", "LeftFoot", "RightLeg", "RightFoot")]) * 2.0
    scale = 0.86 / max(1e-5, leg)
    local = lambda a: np.einsum("nij,nj->ni", axes, a) * scale

    out: dict[str, object] = {"root": get("Hips") * scale, "dt": dt, "scale": scale}
    for side in ("Left", "Right"):
        wrist = local(get(side + "Hand") - get(side + "Arm"))
        armlen = sum(np.linalg.norm(joints[names[side + s]]["offset"]) for s in ("ForeArm", "Hand")) * scale
        wrist *= 0.614 / max(1e-5, armlen)
        bend = local(get(side + "ForeArm") - get(side + "Arm"))
        out[side] = {"wrist": wrist, "bend": bend}

    spine = local(get("Neck1") - get("Hips"))
    shoulder = local(get("RightArm") - get("LeftArm"))
    hip = local(get("RightUpLeg") - get("LeftUpLeg"))
    head = local(get("Head") - get("Neck1"))
    out["torso"] = np.stack(
        [
            np.arctan2(spine[:, 2], spine[:, 1]),
            np.arctan2(spine[:, 0], spine[:, 1]),
            np.arctan2(shoulder[:, 2], shoulder[:, 0]),
            np.arctan2(hip[:, 1], hip[:, 0]),
            np.arctan2(head[:, 2], head[:, 1]),
        ],
        axis=1,
    )
    return out


def resample_linear(arr: np.ndarray, count: int) -> np.ndarray:
    n = len(arr)
    if n < 2:
        return np.repeat(arr[:1], count, axis=0)
    idx = np.linspace(0.0, n - 1.0, count)
    lo = np.floor(idx).astype(int)
    hi = np.minimum(lo + 1, n - 1)
    t = (idx - lo).reshape((-1,) + (1,) * (arr.ndim - 1))
    return arr[lo] * (1.0 - t) + arr[hi] * t


def smooth_interior(arr: np.ndarray) -> np.ndarray:
    out = arr.copy()
    if len(arr) >= 3:
        out[1:-1] = 0.25 * arr[:-2] + 0.5 * arr[1:-1] + 0.25 * arr[2:]
    return out


def bake_clip(path: Path, pmin: float, pscale: float) -> tuple[np.ndarray, float]:
    d = parse_m2m_bvh_y_up(path)
    root_y = d["root"][:, 1]  # type: ignore[index]
    base_y = float(np.percentile(root_y, 85))
    pelvis = np.clip((root_y - base_y) * pscale, pmin, 0.08)

    torso = np.array(d["torso"], dtype=float)
    torso[:, 0] = np.clip(torso[:, 0], -0.65, 0.95)
    torso[:, 1] = np.clip(torso[:, 1], -0.40, 0.40)
    torso[:, 2] = np.clip(torso[:, 2], -0.90, 0.90)
    torso[:, 3] = np.clip(torso[:, 3], -0.32, 0.32)
    torso[:, 4] = np.clip(torso[:, 4], -0.50, 0.50)

    feats = [pelvis[:, None], torso]
    for side in ("Left", "Right"):
        wrist = np.array(d[side]["wrist"], dtype=float)  # type: ignore[index]
        wl = np.maximum(1e-4, np.linalg.norm(wrist, axis=1, keepdims=True))
        wrist *= np.minimum(1.0, 0.58 / wl)
        bend = np.array(d[side]["bend"], dtype=float)  # type: ignore[index]
        bl = np.maximum(1e-4, np.linalg.norm(bend, axis=1, keepdims=True))
        bend /= bl
        feats += [wrist, bend]

    raw = np.concatenate(feats, axis=1)
    out = smooth_interior(resample_linear(raw, SAMPLES)).astype(np.float32)

    for si in range(2):
        wi = 6 + si * 6
        ei = wi + 3
        w = out[:, wi : wi + 3]
        wl = np.maximum(1e-4, np.linalg.norm(w, axis=1, keepdims=True))
        w *= np.minimum(1.0, 0.58 / wl)
        e = out[:, ei : ei + 3]
        el = np.maximum(1e-4, np.linalg.norm(e, axis=1, keepdims=True))
        e /= el

    assert out.shape == (SAMPLES, FEATURES) and np.isfinite(out).all()
    dur = float(len(root_y)) * float(d["dt"])  # type: ignore[arg-type]
    return out, dur


def main() -> None:
    baked, durations, names = [], [], []
    for name, fname, pmin, pscale in CLIPS:
        arr, dur = bake_clip(SRC / fname, pmin, pscale)
        baked.append(arr)
        durations.append(dur)
        names.append(name)
        print(
            f"{name:6s} | dur={dur:.2f}s | pelvisY=[{arr[:,0].min():.3f},{arr[:,0].max():.3f}] "
            f"| spineP=[{arr[:,1].min():.2f},{arr[:,1].max():.2f}] | twist=[{arr[:,3].min():.2f},{arr[:,3].max():.2f}] "
            f"| RW={np.round(arr[0,12:15],2)} -> {np.round(arr[SAMPLES//2,12:15],2)} -> {np.round(arr[-1,12:15],2)}"
        )

    lines = [
        "// Generated by tools/bake_m2m_actions.py from CC0 Mesh2Motion BVH clips (Y-up corrected).",
        "// Non-cyclic one-shot combat/action features aligned to Mocap36/Rig axes.",
        "namespace M2MActions {",
        f"constexpr int Clips={len(baked)}, Frames={SAMPLES}, Features={FEATURES};",
        "enum Clip { " + ", ".join(f"{n}={i}" for i, n in enumerate(names)) + " };",
        "constexpr float lengthSeconds[Clips]={" + ",".join(f"{v:.6f}f" for v in durations) + "};",
        "constexpr float samples[Clips][Frames][Features]={",
    ]
    for arr in baked:
        lines.append("{")
        for row in arr:
            lines.append("{" + ",".join(f"{float(v):.5f}f" for v in row) + "},")
        lines.append("},")
    lines += ["};", "}"]
    out_path = ROOT / "src" / "m2m_actions_data.hpp"
    out_path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"Wrote {out_path} ({len(baked)} clips x {SAMPLES} x {FEATURES})")


if __name__ == "__main__":
    main()
