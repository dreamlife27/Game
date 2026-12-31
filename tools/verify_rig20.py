import bpy,json,pathlib,numpy as np
from mathutils import Vector
root=pathlib.Path(__file__).resolve().parent.parent
rig=next(o for o in bpy.data.objects if o.type=='ARMATURE')
assert len(rig.data.bones)==108 and len(rig.data.collections)==7
assert len([a for a in bpy.data.actions if a.name.startswith('GAME_')])==5
lods=[bpy.data.collections[f'0{i+2} | RETOPO - LOD{i}'] for i in range(3)]
high=bpy.data.collections['05 | HIGH POLY - surface source']
counts=[sum(len(o.data.polygons) for o in col.objects)*2 for col in lods]
metrics=json.loads((root/'SanatKaynaklari'/'mesh20-metrics.json').read_text())
assert counts==metrics['lod_triangles']
assert sum(len(o.data.polygons) for o in high.objects)*2==metrics["high_triangles"]+176*176*2
for col in lods:
 for o in col.objects:
    assert all(len(p.vertices)==4 for p in o.data.polygons)
    assert any(m.type=='ARMATURE' and m.object==rig and m.use_deform_preserve_volume for m in o.modifiers)
    for v in o.data.vertices:
        assert len(v.groups)<=4 and abs(sum(g.weight for g in v.groups)-1)<.001
rig.animation_data.action=bpy.data.actions['GAME_Run']
bpy.context.scene.frame_set(1);a=rig.pose.bones['Ankle.L'].head.copy()
bpy.context.scene.frame_set(9);b=rig.pose.bones['Ankle.L'].head.copy()
assert (a-b).length>.03
# Test IK actual constrained ankle displacement from target offset.
rig.animation_data.action=None
from mathutils import Matrix
for p in rig.pose.bones:p.matrix_basis=Matrix.Identity(4)
rig['IK_Leg.L']=1.;rig.update_tag();bpy.context.view_layer.update()
a=rig.pose.bones['Shin.L'].tail.copy()
rig.pose.bones['CTRL_Foot.L'].location+=Vector((0,.09,.10));rig.update_tag();bpy.context.view_layer.update()
b=rig.pose.bones['Shin.L'].tail.copy()
assert (a-b).length>.02,(a,b)
print('PASS | Blender 108 bones, 7 bone collections, five playable actions, LOD0/1/2 quad meshes, normalized weights, active IK target')
print('BODY triangles:',counts,'SCULPT incl face:',sum(len(o.data.polygons) for o in high.objects)*2,'IK displacement:',(a-b).length)
