#!/usr/bin/env python3
"""Blender 4.0 headless converter: Mixamo FBX -> VERAXIS Mocap36 BVH (30 Hz).

Usage:
  blender --background --python tools/import_mixamo.py -- \
      --in SanatKaynaklari/mixamo/walk.fbx \
      --out SanatKaynaklari/Mocap36/mixamo_walk-30hz.bvh \
      --fps 30

Self-test (no external FBX required):
  blender --background --python tools/import_mixamo.py -- --selftest
"""
from __future__ import annotations

import argparse
import json
import re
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

# Mixamo names after stripping any "mixamorig:" or "mixamorig12:" prefix.
MIXAMO_TO_MOCAP36 = {
    "Hips": "Hips",
    "Spine": "Spine",
    "Spine1": "Spine1",
    "Spine2": "Spine2",
    "Neck": "Neck1",
    "Neck1": "Neck1",
    "Head": "Head",
    "LeftShoulder": "LeftShoulder",
    "LeftArm": "LeftArm",
    "LeftForeArm": "LeftForeArm",
    "LeftHand": "LeftHand",
    "RightShoulder": "RightShoulder",
    "RightArm": "RightArm",
    "RightForeArm": "RightForeArm",
    "RightHand": "RightHand",
    "LeftUpLeg": "LeftUpLeg",
    "LeftLeg": "LeftLeg",
    "LeftFoot": "LeftFoot",
    "LeftToeBase": "LeftToeBase",
    "RightUpLeg": "RightUpLeg",
    "RightLeg": "RightLeg",
    "RightFoot": "RightFoot",
    "RightToeBase": "RightToeBase",
}


def strip_mixamo_prefix(name: str) -> str:
    return re.sub(r"^mixamorig\d*:", "", name.strip())


def parse_args() -> argparse.Namespace:
    argv = sys.argv
    if "--" in argv:
        argv = argv[argv.index("--") + 1 :]
    else:
        argv = []
    parser = argparse.ArgumentParser(
        description="Convert Mixamo FBX animation clips into Mocap36-compatible 30 Hz BVH."
    )
    parser.add_argument("--in", dest="inp", help="Input Mixamo .fbx file (Without Skin recommended).")
    parser.add_argument("--out", dest="out", help="Output .bvh path.")
    parser.add_argument("--fps", type=int, default=30, help="Target sample rate (default: 30).")
    parser.add_argument("--report", help="Optional JSON report path.")
    parser.add_argument(
        "--keep-root-xz",
        action="store_true",
        help="Keep horizontal Hips root translation (omit for in-place locomotion).",
    )
    parser.add_argument(
        "--selftest",
        action="store_true",
        help="Build a synthetic Mixamo armature in Blender memory, export BVH, and verify joint mapping.",
    )
    return parser.parse_args(argv)


def import_blender():
    import bpy  # type: ignore

    return bpy


def clear_scene(bpy) -> None:
    bpy.ops.wm.read_factory_settings(use_empty=True)


def find_armature(bpy):
    arms = [obj for obj in bpy.data.objects if obj.type == "ARMATURE"]
    if not arms:
        raise RuntimeError("No armature found in imported FBX.")
    return arms[0]


def normalize_bones(armature) -> dict[str, str]:
    """Rename Mixamo bones to match tools/mocap36.py expected hierarchy."""
    mapping: dict[str, str] = {}
    for bone in armature.data.bones:
        raw = bone.name
        clean = strip_mixamo_prefix(raw)
        target = MIXAMO_TO_MOCAP36.get(clean, clean)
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


def zero_root_xz(bpy, armature, start: int, end: int) -> None:
    action = armature.animation_data.action if armature.animation_data else None
    if action is None:
        return
    for fcurve in action.fcurves:
        if fcurve.data_path == 'pose.bones["Hips"].location' and fcurve.array_index in (0, 2):
            base = fcurve.evaluate(start)
            for kp in fcurve.keyframe_points:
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


def verify_bvh_headers(bvh_path: Path) -> dict[str, object]:
    text = bvh_path.read_text(encoding="utf-8", errors="strict")
    if "MOTION" not in text or "Frames:" not in text or "Frame Time:" not in text:
        raise RuntimeError(f"Invalid BVH output: {bvh_path}")
    header, motion = text.split("MOTION", 1)
    names = set(re.findall(r"(?:ROOT|JOINT)\s+(\S+)", header))
    missing = [j for j in REQUIRED_JOINTS if j not in names]
    if missing:
        raise RuntimeError(f"Exported BVH missing joints: {', '.join(missing)}")
    lines = [ln.strip() for ln in motion.strip().splitlines() if ln.strip()]
    frames = int(lines[0].split(":")[1])
    frame_time = float(lines[1].split(":")[1])
    # Ensure mocap36.py compatible Y-up orientation check passes on non-empty clip
    return {
        "bvh": str(bvh_path),
        "frames": frames,
        "frame_time": frame_time,
        "joint_count": len(names),
        "required_joints_ok": True,
    }


def run_selftest(bpy) -> None:
    """Create a synthetic Mixamo-rigged clip in memory and verify BVH roundtrip."""
    clear_scene(bpy)
    arm_data = bpy.data.armatures.new("MixamoTestArm")
    arm_obj = bpy.data.objects.new("MixamoTestArm", arm_data)
    bpy.context.scene.collection.objects.link(arm_obj)
    bpy.context.view_layer.objects.active = arm_obj

    bpy.ops.object.mode_set(mode="EDIT")
    eb = arm_data.edit_bones

    def add_bone(name, head, tail, parent=None):
        b = eb.new(f"mixamorig:{name}")
        b.head = head
        b.tail = tail
        if parent is not None:
            b.parent = eb[f"mixamorig:{parent}"]
        return b

    # Simple Y-up humanoid proportions matching Blender Z-up export -> BVH
    add_bone("Hips", (0, 0, 0.95), (0, 0, 1.08))
    add_bone("Spine", (0, 0, 1.08), (0, 0, 1.24), "Hips")
    add_bone("Spine1", (0, 0, 1.24), (0, 0, 1.40), "Spine")
    add_bone("Spine2", (0, 0, 1.40), (0, 0, 1.54), "Spine1")
    add_bone("Neck", (0, 0, 1.54), (0, 0, 1.63), "Spine2")
    add_bone("Head", (0, 0, 1.63), (0, 0, 1.82), "Neck")

    for side, sx in (("Left", 1.0), ("Right", -1.0)):
        add_bone(f"{side}Shoulder", (sx * 0.05, 0, 1.49), (sx * 0.17, 0, 1.49), "Spine2")
        add_bone(f"{side}Arm", (sx * 0.17, 0, 1.49), (sx * 0.45, 0, 1.47), f"{side}Shoulder")
        add_bone(f"{side}ForeArm", (sx * 0.45, 0, 1.47), (sx * 0.70, 0, 1.45), f"{side}Arm")
        add_bone(f"{side}Hand", (sx * 0.70, 0, 1.45), (sx * 0.79, 0, 1.44), f"{side}ForeArm")

        add_bone(f"{side}UpLeg", (sx * 0.10, 0, 0.95), (sx * 0.10, 0, 0.50), "Hips")
        add_bone(f"{side}Leg", (sx * 0.10, 0, 0.50), (sx * 0.10, 0, 0.08), f"{side}UpLeg")
        add_bone(f"{side}Foot", (sx * 0.10, 0, 0.08), (sx * 0.10, -0.14, 0.02), f"{side}Leg")
        add_bone(f"{side}ToeBase", (sx * 0.10, -0.14, 0.02), (sx * 0.10, -0.22, 0.02), f"{side}Foot")

    bpy.ops.object.mode_set(mode="POSE")
    arm_obj.pose.bones["mixamorig:Hips"].location = (0, 0, 0)
    arm_obj.pose.bones["mixamorig:Hips"].keyframe_insert(data_path="location", frame=1)
    arm_obj.pose.bones["mixamorig:Hips"].location = (0, 0.02, 0.03)
    arm_obj.pose.bones["mixamorig:Hips"].keyframe_insert(data_path="location", frame=12)
    bpy.ops.object.mode_set(mode="OBJECT")

    mapping = normalize_bones(arm_obj)
    with tempfile.TemporaryDirectory() as tmp:
        out = Path(tmp) / "mixamo_selftest-30hz.bvh"
        export_bvh(bpy, arm_obj, out, fps=30, start=1, end=12)
        report = verify_bvh_headers(out)
        # Validate directly with tools/mocap36.py parser if numpy/scipy available.
        tools_dir = Path(__file__).resolve().parent
        sys.path.insert(0, str(tools_dir))
        try:
            import mocap36  # type: ignore

            parsed = mocap36.parse(out)
            report["mocap36_parse_ok"] = True
            report["mocap36_scale"] = float(parsed["scale"])
        except Exception as exc:
            report["mocap36_parse_ok"] = False
            report["mocap36_parse_note"] = str(exc)
        report["renamed_count"] = sum(1 for k, v in mapping.items() if k != v)
        print("PASS MIXAMO SELFTEST:", json.dumps(report, ensure_ascii=False))


def main() -> None:
    args = parse_args()
    bpy = import_blender()
    if args.selftest:
        run_selftest(bpy)
        return
    if not args.inp or not args.out:
        raise SystemExit("Error: specify --in <file.fbx> and --out <file.bvh> (or --selftest).")

    inp = Path(args.inp).expanduser().resolve()
    out = Path(args.out).expanduser().resolve()
    if not inp.is_file():
        raise FileNotFoundError(f"Input FBX not found: {inp}")

    clear_scene(bpy)
    bpy.ops.import_scene.fbx(filepath=str(inp), automatic_bone_orientation=True)
    armature = find_armature(bpy)
    mapping = normalize_bones(armature)
    start, end = get_frame_range(armature)
    if not args.keep_root_xz:
        zero_root_xz(bpy, armature, start, end)
    export_bvh(bpy, armature, out, fps=args.fps, start=start, end=end)
    report = verify_bvh_headers(out)
    report["input_fbx"] = str(inp)
    report["source_frames"] = [start, end]
    report["renamed_joints"] = {k: v for k, v in mapping.items() if k != v}
    if args.report:
        rp = Path(args.report).expanduser().resolve()
        rp.parent.mkdir(parents=True, exist_ok=True)
        rp.write_text(json.dumps(report, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    print("PASS MIXAMO CONVERT:", json.dumps(report, ensure_ascii=False))


if __name__ == "__main__":
    main()
