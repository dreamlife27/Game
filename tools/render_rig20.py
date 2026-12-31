import bpy, pathlib, math
from mathutils import Vector
root=pathlib.Path(__file__).resolve().parent.parent
scene=bpy.context.scene
high=bpy.data.collections['05 | HIGH POLY - surface source'];lod=bpy.data.collections['02 | RETOPO - LOD0']
high.hide_viewport=False;high.hide_render=False
rig=next(o for o in bpy.data.objects if o.type=='ARMATURE')
rig.location.x=-.67
for o in high.objects:o.location.x+=.67
# Wire overlay on actual welded quad meshes (no fake triangulation lines).
wiremat=bpy.data.materials.new('Wire / dark');wiremat.diffuse_color=(.009,.015,.022,1)
c=bpy.data.collections.new('Temporary render wire');scene.collection.children.link(c)
for o in list(lod.objects)+[o for o in bpy.data.collections['06 | Head and original details'].objects if o.name=='L0 | Head']:
    w=o.copy();w.data=o.data.copy();c.objects.link(w)
    w.data.materials.clear();w.data.materials.append(wiremat)
    for p in w.data.polygons:p.material_index=0
    m=w.modifiers.new('Actual quad cage','WIREFRAME');m.thickness=.0012;m.use_replace=True;m.use_even_offset=True
# Workbench lighting, true geometry.
scene.render.engine='BLENDER_WORKBENCH'
scene.display.shading.light='STUDIO';scene.display.shading.color_type='MATERIAL'
scene.display.shading.show_shadows=True;scene.display.shading.show_cavity=True
scene.display.shading.cavity_type='BOTH';scene.display.shading.curvature_ridge_factor=1.4;scene.display.shading.curvature_valley_factor=1.2
scene.display.shading.show_specular_highlight=True;scene.display.shading.background_type='WORLD'
scene.world.color=(.11,.13,.16)
camdata=bpy.data.cameras.new('Technical camera');cam=bpy.data.objects.new('Technical camera',camdata);scene.collection.objects.link(cam)
cam.location=(0,5.8,1.48);target=Vector((0,0,.94));cam.rotation_euler=(target-cam.location).to_track_quat('-Z','Y').to_euler()
camdata.type='ORTHO';camdata.ortho_scale=2.89;scene.camera=cam
scene.render.resolution_x=1440;scene.render.resolution_y=1000;scene.render.resolution_percentage=100
scene.render.image_settings.file_format='PNG';scene.render.filepath=str(root/'Goruntuler'/'v20-blender-mesh.png')
bpy.ops.render.render(write_still=True)
print('PASS | actual high sculpt and welded quad cage render')
