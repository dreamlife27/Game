#!/usr/bin/env python3
"""Blender 4.0 headless converter: Mesh2Motion CC0 GLB -> VERAXIS Mocap36 BVH (30 Hz).

Mesh2Motion (https://github.com/Mesh2Motion/mesh2motion-app) ships CC0 animations
encoded with EXT_meshopt_compression. Blender 4.0's built-in glTF importer needs
uncompressed GLB, so this script automatically decompresses via `gltf-transform`
when available (or accepts already-decompressed GLB/GLTF files directly).

Usage:
  blender --background --python tools/import_mesh2motion.py -- \
      --in /path/to/walk.glb \
      --out SanatKaynaklari/Mocap36/m2m_walk-30hz.bvh \
      --fps 30

Self-test:
  blender --background --python tools/import_mesh2motion.py -- --selftest
"""
from __future__ import annotations

import argparse
import json
import re
import shutil
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

REQUIRED_JOINTS = (
    "Hips",
    "RightUpLeg",
    "RightLeg",
    "RightFoot",
    "RightToeBase",
    "LeftUpLeg",
    "LeftLeg",
    "LeftFoot",
    "LeftToeBase",
    "Neck1",
    "Head",
    "LeftArm",
    "LeftForeArm",
    "LeftHand",
    "RightArm",
    "RightForeArm",
    "RightHand",
)

# Exact mapping verified against Mesh2Motion static/assets/human/animations/walk.glb
MESH2MOTION_TO_MOCAP36 = {
    "pelvis": "Hips",
    "spine_01": "Spine",
    "spine_02": "Spine1",
    "spine_03": "Spine2",
    "neck_01": "Neck1",
    "head": "Head",
    "clavicle_l": "LeftShoulder",
    "upperarm_l": "LeftArm",
    "lowerarm_l": "LeftForeArm",
    "hand_l": "LeftHand",
    "clavicle_r": "RightShoulder",
    "upperarm_r": "RightArm",
    "lowerarm_r": "RightForeArm",
    "hand_r": "RightHand",
    "thigh_l": "LeftUpLeg",
    "calf_l": "LeftLeg",
    "foot_l": "LeftFoot",
    "ball_l": "LeftToeBase",
    "thigh_r": "RightUpLeg",
    "calf_r": "RightLeg",
    "foot_r": "RightFoot",
    "ball_r": "RightToeBase",
}


def parse_args() -> argparse.Namespace:
    argv = sys.argv
    argv = argv[argv.index("--") + 1 :] if "--" in argv else []
    p = argparse.ArgumentParser(description="Convert Mesh2Motion CC0 GLB animations to Mocap36 30 Hz BVH.")
    p.add_argument("--in", dest="inp", help="Input Mesh2Motion .glb/.gltf file.")
    p.add_argument("--out", dest="out", help="Output .bvh path.")
    p.add_argument("--fps", type=int, default=30, help="Target sample rate (default: 30).")
    p.add_argument("--report", help="Optional JSON report path.")
    p.add_argument("--gltf-transform", dest="gltf_transform", help="Optional path to gltf-transform CLI.")
    p.add_argument("--keep-root-xz", action="store_true", help="Keep horizontal pelvis translation.")
    p.add_argument("--selftest", action="store_true", help="Run synthetic armature roundtrip test.")
    return p.parse_args(argv)


def uses_meshopt(path: Path) -> bool:
    if path.suffix.lower() != ".glb":
        return False
    raw = path.read_bytes()
    if len(raw) < 20 or raw[:4] != b"glTF":
        return False
    clen, _ = struct.unpack_from("<I4s", raw, 12)
    doc = json.loads(raw[20 : 20 + clen])
    used = set(doc.get("extensionsUsed", [])) | set(doc.get("extensionsRequired", []))
    return "EXT_meshopt_compression" in used


def maybe_decompress_glb(inp: Path, tmp_dir: Path, cli_override: str | None) -> Path:
    if not uses_meshopt(inp):
        return inp
    cli = cli_override or shutil.which("gltf-transform")
    if not cli:
        candidate = Path("/tmp/m2m-tools/node_modules/.bin/gltf-transform")
        if candidate.is_file():
            cli = str(candidate)
    if not cli:
        raise RuntimeError(
            "Input GLB uses EXT_meshopt_compression. Install @gltf-transform/cli "
            "(npm i -g @gltf-transform/cli meshoptimizer) or pass --gltf-transform <path>."
        )
    out = tmp_dir / (inp.stem + "-plain.glb")
    subprocess.run([cli, "copy", str(inp), str(out)], check=True)
    if uses_meshopt(out):
        # Fallback when copy preserves extensions: invoke meshopt decompress step explicitly.
        subprocess.run([cli, "meshopt", str(out), str(out), "--level", "medium"], check=False)
        raise RuntimeError(
            f"{out} still contains EXT_meshopt_compression; use Node @gltf-transform/core "
            "or Mesh2Motion web export / uncompressed mesh2motion-assets .blend files."
        )
    return out


def clear_scene(bpy) -> None:
    bpy.ops.wm.read_factory_settings(use_empty=True)


def find_armature(bpy):
    arms = [obj for obj in bpy.data.objects if obj.type == "ARMATURE"]
    if not arms:
        raise RuntimeError("No armature found in imported GLB.")
    return arms[0]


def normalize_bones(armature) -> dict[str, str]:
    mapping: dict[str, str] = {}
    for bone in armature.data.bones:
        raw = bone.name
        target = MESH2MOTION_TO_MOCAP36.get(raw, raw)
        if raw != target:
            bone.name = target
        mapping[raw] = bone.name
    present = {b.name for b in armature.data.bones}
    missing = [j for j in REQUIRED_JOINTS if j not in present]
    if missing:
        raise RuntimeError(f"Missing required Mocap36 joints: {', '.join(missing)}")
    return mapping


def get_frame_range(armature) -> tuple[int, int]:
    action = armature.animation_data.action if armature.animation_data else None
    if action is not None:
        start, end = int(round(action.frame_range[0])), int(round(action.frame_range[1]))
        if end > start:
            return start, end
    return 1, 30


def zero_root_xz(armature, start: int) -> None:
    action = armature.animation_data.action if armature.animation_data else None
    if action is None:
        return
    for fc in action.fcurves:
        if fc.data_path == 'pose.bones["Hips"].location' and fc.array_index in (0, 2):
            base = fc.evaluate(start)
            for kp in fc.keyframe_points:
                kp.co.y -= base
                kp.handle_left.y -= base
                kp.handle_right.y -= base


def export_bvh(bpy, armature, out_path: Path, fps: int, start: int, end: int) -> None:
    bpy.ops.object.select_all(action="DESELECT")
    armature.select_set(True)
    bpy.context.view_layer.objects.active = armature
    bpy.context.scene.render.fps = fps
    bpy.context.scene.frame_start = start
    bpy.context.scene.frame_end = end
    out_path.parent.mkdir(parents=True, exist_ok=True)
    bpy.ops.export_anim.bvh(
        filepath=str(out_path),
        frame_start=start,
        frame_end=end,
        root_transform_only=False,
        rotate_mode="NATIVE",
    )


def verify_bvh(bvh_path: Path) -> dict[str, object]:
    text = bvh_path.read_text(encoding="utf-8", errors="strict")
    if "MOTION" not in text or "Frames:" not in text or "Frame Time:" not in text:
        raise RuntimeError(f"Invalid BVH output: {bvh_path}")
    header, motion = text.split("MOTION", 1)
    names = set(re.findall(r"(?:ROOT|JOINT)\s+(\S+)", header))
    missing = [j for j in REQUIRED_JOINTS if j not in names]
    if missing:
        raise RuntimeError(f"Exported BVH missing joints: {', '.join(missing)}")
    lines = [ln.strip() for ln in motion.strip().splitlines() if ln.strip()]
    report: dict[str, object] = {
        "bvh": str(bvh_path),
        "frames": int(lines[0].split(":")[1]),
        "frame_time": float(lines[1].split(":")[1]),
        "joint_count": len(names),
        "required_joints_ok": True,
    }
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    try:
        import mocap36  # type: ignore

        parsed = mocap36.parse(bvh_path)
        report["mocap36_parse_ok"] = True
        report["mocap36_scale"] = float(parsed["scale"])
        report["mean_speed"] = float(parsed["speed"].mean())
    except Exception as exc:
        report["mocap36_parse_ok"] = False
        report["mocap36_parse_error"] = str(exc)
    return report


def run_selftest(bpy) -> None:
    clear_scene(bpy)
    arm_data = bpy.data.armatures.new("M2MTestArm")
    arm_obj = bpy.data.objects.new("M2MTestArm", arm_data)
    bpy.context.scene.collection.objects.link(arm_obj)
    bpy.context.view_layer.objects.active = arm_obj
    bpy.ops.object.mode_set(mode="EDIT")
    eb = arm_data.edit_bones

    def add(name, head, tail, parent=None):
        b = eb.new(name)
        b.head = head
        b.tail = tail
        if parent is not None:
            b.parent = eb[parent]

    add("pelvis", (0, 0, 0.95), (0, 0, 1.08))
    add("spine_01", (0, 0, 1.08), (0, 0, 1.24), "pelvis")
    add("spine_02", (0, 0, 1.24), (0, 0, 1.40), "spine_01")
    add("spine_03", (0, 0, 1.40), (0, 0, 1.54), "spine_02")
    add("neck_01", (0, 0, 1.54), (0, 0, 1.63), "spine_03")
    add("head", (0, 0, 1.63), (0, 0, 1.82), "neck_01")
    for s, sx in (("l", 1.0), ("r", -1.0)):
        add(f"clavicle_{s}", (sx * 0.05, 0, 1.49), (sx * 0.17, 0, 1.49), "spine_03")
        add(f"upperarm_{s}", (sx * 0.17, 0, 1.49), (sx * 0.45, 0, 1.47), f"clavicle_{s}")
        add(f"lowerarm_{s}", (sx * 0.45, 0, 1.47), (sx * 0.70, 0, 1.45), f"upperarm_{s}")
        add(f"hand_{s}", (sx * 0.70, 0, 1.45), (sx * 0.79, 0, 1.44), f"lowerarm_{s}")
        add(f"thigh_{s}", (sx * 0.10, 0, 0.95), (sx * 0.10, 0, 0.50), "pelvis")
        add(f"calf_{s}", (sx * 0.10, 0, 0.50), (sx * 0.10, 0, 0.08), f"thigh_{s}")
        add(f"foot_{s}", (sx * 0.10, 0, 0.08), (sx * 0.10, -0.14, 0.02), f"calf_{s}")
        add(f"ball_{s}", (sx * 0.10, -0.14, 0.02), (sx * 0.10, -0.22, 0.02), f"foot_{s}")

    bpy.ops.object.mode_set(mode="POSE")
    arm_obj.pose.bones["pelvis"].location = (0, 0, 0)
    arm_obj.pose.bones["pelvis"].keyframe_insert(data_path="location", frame=1)
    arm_obj.pose.bones["pelvis"].location = (0, 0.02, 0.03)
    arm_obj.pose.bones["pelvis"].keyframe_insert(data_path="location", frame=12)
    bpy.ops.object.mode_set(mode="OBJECT")

    mapping = normalize_bones(arm_obj)
    with tempfile.TemporaryDirectory() as tmp:
        out = Path(tmp) / "m2m_selftest-30hz.bvh"
        export_bvh(bpy, arm_obj, out, fps=30, start=1, end=12)
        report = verify_bvh(out)
        report["renamed_count"] = sum(1 for k, v in mapping.items() if k != v)
        print("PASS MESH2MOTION SELFTEST:", json.dumps(report, ensure_ascii=False))


def main() -> None:
    args = parse_args()
    import bpy  # type: ignore

    if args.selftest:
        run_selftest(bpy)
        return
    if not args.inp or not args.out:
        raise SystemExit("Error: pass --in <clip.glb> --out <clip.bvh> (or --selftest).")

    inp = Path(args.inp).expanduser().resolve()
    out = Path(args.out).expanduser().resolve()
    if not inp.is_file():
        raise FileNotFoundError(f"Input file not found: {inp}")

    with tempfile.TemporaryDirectory() as tmp:
        plain = maybe_decompress_glb(inp, Path(tmp), args.gltf_transform)
        clear_scene(bpy)
        bpy.ops.import_scene.gltf(filepath=str(plain))
        armature = find_armature(bpy)
        mapping = normalize_bones(armature)
        start, end = get_frame_range(armature)
        if not args.keep_root_xz:
            zero_root_xz(armature, start)
        export_bvh(bpy, armature, out, fps=args.fps, start=start, end=end)
        report = verify_bvh(out)
        report["input_glb"] = str(inp)
        report["source_frames"] = [start, end]
        report["renamed_count"] = sum(1 for k, v in mapping.items() if k != v)
        if args.report:
            rp = Path(args.report).expanduser().resolve()
            rp.parent.mkdir(parents=True, exist_ok=True)
            rp.write_text(json.dumps(report, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
        print("PASS MESH2MOTION CONVERT:", json.dumps(report, ensure_ascii=False))


if __name__ == "__main__":
    main()
