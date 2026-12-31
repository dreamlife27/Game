"""Build the editable V20 Blender asset from the exact game mesh and bind data.
Usage: blender -b -t 4 --python tools/rig20_blender.py
"""
import bpy, json, math, pathlib, numpy as np
from mathutils import Vector, Matrix, Quaternion
root=pathlib.Path(__file__).resolve().parent.parent
out=root/'SanatKaynaklari'
meta=json.loads((out/'mesh20-metrics.json').read_text())
B=json.loads((out/'bind20.json').read_text())
A=np.load(out/'mesh20-source.npz')
bpy.ops.object.select_all(action='SELECT');bpy.ops.object.delete(use_global=False)
for c in list(bpy.data.collections):
    if c.name!='Collection':bpy.data.collections.remove(c)
base=bpy.data.collections.get('Collection');base.name='00 | Preview'
def collection(name):
    c=bpy.data.collections.new(name);bpy.context.scene.collection.children.link(c);return c
rigcol=collection('01 | RIG - 100 game joints + IK controls')
lods=[collection(f'0{i+2} | RETOPO - LOD{i}') for i in range(3)]
high=collection('05 | HIGH POLY - surface source')
details=collection('06 | Head and original details')
# coordinate conversion preserves handedness
C=Matrix(((1,0,0,0),(0,0,-1,0),(0,1,0,0),(0,0,0,1)))
def cv(p):return Vector((float(p[0]),-float(p[2]),float(p[1])))
def mx(b):
    m=Matrix.Identity(4)
    for i,k in enumerate(('x','y','z','p')):
        for j in range(3):m[j][i]=b[k][j]
    return C@m@C.inverted()
names=['Root','Pelvis','Spine','Chest','Neck','Head','Clavicle.L','Clavicle.R','UpperArm.L','Forearm.L','Wrist.L','Hand.L','UpperArm.R','Forearm.R','Wrist.R','Hand.R','Thigh.L','Shin.L','Ankle.L','Toe.L','Thigh.R','Shin.R','Ankle.R','Toe.R','Heel.L','Heel.R','GripGuide.L','GripGuide.R','ThumbGuide.L','ThumbGuide.R','WeaponMount','WeaponGrip','WeaponTip']
for side in ('L','R'):
    for d in ('Index','Middle','Ring','Little'):
        for seg in (1,2,3):names.append(f'{d}.{seg:02}.{side}')
    names.extend([f'Thumb.01.{side}',f'Thumb.02.{side}'])
names+=['UpperArmTwist.L','ForearmTwist.L','ElbowCorrect.L','UpperArmTwist.R','ForearmTwist.R','ElbowCorrect.R','ThighTwist.L','ShinTwist.L','KneeCorrect.L','ThighTwist.R','ShinTwist.R','KneeCorrect.R','Foot.L','Foot.R','ToeFlex.L','ToeFlex.R','Coat.01.L','Coat.02.L','Coat.03.L','Coat.01.R','Coat.02.R','Coat.03.R']
for side in ('L','R'):
    for d in ('Index','Middle','Ring','Little','Thumb'):names.append(f'{d}.Tip.{side}')
names+=['Jaw','Brow.L','Brow.R','Lid.L','Lid.R','Eye.L','Eye.R']
assert len(names)==len(B)==100
arm=bpy.data.armatures.new('VERAXIS_V32_Humanoid')
rig=bpy.data.objects.new('VERAXIS | layered hero rig',arm);rigcol.objects.link(rig)
bpy.context.view_layer.objects.active=rig;rig.select_set(True);rig.show_in_front=True;arm.display_type='STICK'
groups={k:arm.collections.new(k) for k in ['01 Body FK','02 Hand phalanges','03 Twist and corrective','04 Coat and foot','05 Facial controls','06 Socket and guides','07 IK targets']}
bpy.ops.object.mode_set(mode='EDIT')
bones=[]
# Blender bones point at functional child in the bind pose; inverse bind is
# independent from the game frame orientation. Real FK hierarchy is preserved.
preferred={0:1,1:2,2:3,3:4,4:5,6:8,7:12,8:9,9:10,10:11,12:13,13:14,14:15,16:17,17:18,18:19,20:21,21:22,22:23,30:31,31:32,77:78,78:79,80:81,81:82}
for i,b in enumerate(B):
    eb=arm.edit_bones.new(names[i]);eb.head=cv(b['p'])
    j=preferred.get(i)
    if 33<=i<61 and ((i-33)%14<12 and ((i-33)%14)%3!=2 or (i-33)%14==12):j=i+1
    if j is not None and (cv(B[j]['p'])-eb.head).length>.009:eb.tail=cv(B[j]['p'])
    else:
        y=cv(b['y']);length=.055 if i>=61 else .10
        if i>=83:length=.022
        if i==5:length=.145
        eb.tail=eb.head+y*length
    if b['parent']>=0:eb.parent=bones[b['parent']]
    if i in (26,27,28,29,30,31,32):eb.use_deform=False
    bones.append(eb)
# Editable IK switches. Controls are never included in game deformation weights.
for side,ank,knee,wr,el in [('L',18,17,10,9),('R',22,21,14,13)]:
    for name,pos in [(f'CTRL_Foot.{side}',cv(B[ank]['p'])),(f'CTRL_KneePole.{side}',cv(B[knee]['p'])+Vector((0,.48,0))),(f'CTRL_Hand.{side}',cv(B[wr]['p'])),(f'CTRL_ElbowPole.{side}',cv(B[el]['p'])+Vector((-.36 if side=='L' else .36,-.24,0)))]:
        eb=arm.edit_bones.new(name);eb.head=pos;eb.tail=pos+Vector((0,0,.095));eb.use_deform=False;eb.parent=bones[0]
bpy.ops.object.mode_set(mode='OBJECT')
for i,b in enumerate(arm.bones):
    if b.name.startswith('CTRL'):g='07 IK targets';b.color.palette='THEME04'
    elif i>=93:g='05 Facial controls';b.color.palette='THEME03'
    elif i>=83 or 33<=i<61:g='02 Hand phalanges';b.color.palette='THEME02'
    elif 73<=i<=82:g='04 Coat and foot';b.color.palette='THEME05'
    elif 61<=i<=72:g='03 Twist and corrective';b.color.palette='THEME06'
    elif 26<=i<=32:g='06 Socket and guides';b.color.palette='THEME09'
    else:g='01 Body FK';b.color.palette='THEME01'
    groups[g].assign(b)
for side in ('L','R'):
    for limb,basebone,target,pole in [('Leg','Shin','Foot','KneePole'),('Arm','Forearm','Hand','ElbowPole')]:
        key=f'IK_{limb}.{side}';rig[key]=0.0
        rig.id_properties_ui(key).update(min=0,max=1,description='0 = FK/game action, 1 = IK target')
        con=rig.pose.bones[f'{basebone}.{side}'].constraints.new('IK');con.name=f'{limb} IK / switch'
        con.target=rig;con.subtarget=f'CTRL_{target}.{side}';con.pole_target=rig;con.pole_subtarget=f'CTRL_{pole}.{side}';con.chain_count=2
        con.pole_angle=-math.pi/2 if side=='L' else math.pi/2
        fc=con.driver_add('influence');drv=fc.driver;drv.type='SCRIPTED';drv.expression='switch'
        va=drv.variables.new();va.name='switch';va.type='SINGLE_PROP';va.targets[0].id=rig;va.targets[0].data_path=f'["{key}"]'
# IK corrective rotation uses the same helper chain, but only when the IK switch is active.
for side in ('L','R'):
    for limb,corr,target in [('Leg','KneeCorrect','Shin'),('Arm','ElbowCorrect','Forearm')]:
        con=rig.pose.bones[f'{corr}.{side}'].constraints.new('COPY_ROTATION')
        con.name='IK bend volume correction';con.target=rig;con.subtarget=f'{target}.{side}';con.target_space='WORLD';con.owner_space='WORLD'
        fc=con.driver_add('influence');drv=fc.driver;drv.type='SCRIPTED';drv.expression='0.5*switch'
        va=drv.variables.new();va.name='switch';va.type='SINGLE_PROP';va.targets[0].id=rig;va.targets[0].data_path=f'["IK_{limb}.{side}"]'
rig['game_joint_count']=100;rig['description']='FK actions from runtime, IK switchable, 4 weights / DQ. Auxiliary controls are authoring-only.'
# Shared theme materials with baked tangent maps. Each surface has an independent image.
mats={}
def source_material(m,key,coord='UV',tint=None,bake=None):
    m.use_nodes=True;nodes=m.node_tree.nodes;links=m.node_tree.links;p=nodes.get('Principled BSDF')
    uv=nodes.new('ShaderNodeTexCoord');src=uv.outputs[coord]
    def tex(kind,linear):
        img=bpy.data.images.load(str(out/'PBR32'/(key+'-'+kind+'.png')),check_existing=True)
        img.colorspace_settings.name='Non-Color' if linear else 'sRGB';img.pack()
        tx=nodes.new('ShaderNodeTexImage');tx.image=img;links.new(src,tx.inputs['Vector']);return tx
    color=tex('basecolor',False)
    if tint:
        mix=nodes.new('ShaderNodeMixRGB');mix.blend_type='MULTIPLY';mix.inputs[0].default_value=1;mix.inputs[2].default_value=tint
        links.new(color.outputs['Color'],mix.inputs[1]);links.new(mix.outputs[0],p.inputs['Base Color'])
    else:links.new(color.outputs['Color'],p.inputs['Base Color'])
    nr=tex('normal',True);rough=tex('roughness',True)
    links.new(rough.outputs['Color'],p.inputs['Roughness'])
    nm=nodes.new('ShaderNodeNormalMap');nm.inputs['Strength'].default_value=.34 if key.startswith('40') else .58
    links.new(nr.outputs['Color'],nm.inputs['Color'])
    if bake:
        mixn=nodes.new('ShaderNodeVectorMath');mixn.operation='ADD'
        links.new(nm.outputs['Normal'],mixn.inputs[0]);links.new(bake.outputs['Normal'],mixn.inputs[1])
        norm=nodes.new('ShaderNodeVectorMath');norm.operation='NORMALIZE';links.new(mixn.outputs['Vector'],norm.inputs[0]);links.new(norm.outputs['Vector'],p.inputs['Normal'])
    else:links.new(nm.outputs['Normal'],p.inputs['Normal'])
    if key.startswith('40'):p.inputs['Subsurface Weight'].default_value=.075
def mat_for(i,kind,hi=False):
    key=(i,hi)
    if key in mats:return mats[key]
    colors={'leg':(.035,.061,.072,1),'arm':(.11,.045,.033,1),'torso':(.09,.025,.016,1),'skirt':(.14,.04,.026,1),'boot':(.062,.038,.022,1),'palm':(.08,.048,.028,1),'digit':(.073,.042,.025,1),'neck':(.34,.17,.095,1)}
    m=bpy.data.materials.new(('SCULPT ' if hi else 'BAKED ')+meta['parts'][i]['name']);m.diffuse_color=(.31,.34,.36,1) if hi else colors[kind]
    m.use_nodes=True;p=m.node_tree.nodes.get('Principled BSDF');p.inputs['Base Color'].default_value=m.diffuse_color;p.inputs['Roughness'].default_value=.72 if kind not in ('boot','palm','digit') else .46
    if not hi:
        img=bpy.data.images.load(str(out/'Bakes'/f'{i:02d}.png'),check_existing=True);img.colorspace_settings.name='Non-Color';img.pack()
        tx=m.node_tree.nodes.new('ShaderNodeTexImage');tx.image=img;tx.location=(-580,-50)
        nm=m.node_tree.nodes.new('ShaderNodeNormalMap');nm.inputs['Strength'].default_value=.36;nm.location=(-300,-40)
        m.node_tree.links.new(tx.outputs['Color'],nm.inputs['Color']);m.node_tree.links.new(nm.outputs['Normal'],p.inputs['Normal'])
        key='39-teknik-deri' if kind=='boot' else '40-ten-mikro' if kind in ('palm','digit','neck') else '37-balistik-doku'
        source_material(m,key,tint=(.92,.94,.98,1) if kind in ('palm','digit','neck') else (.31,.40,.43,1),bake=nm)
    mats[key]=m;return m
def make_mesh(i,l):
    info=meta['parts'][i];lev=info['levels'][l];key=f'{i}_{l}_'
    pts=A[key+'p'];q=A[key+'q'];uv=A[key+'uv'];ids=A[key+'bi'];w=A[key+'w']
    cols=lev['cols'];rows=lev['rows'];remap=np.zeros(len(pts),dtype=int);keep=[]
    for j in range(rows+1):
        for k in range(cols+1):
            a=j*(cols+1)+k
            if info['closed'] and k==cols:remap[a]=remap[a-cols]
            else:remap[a]=len(keep);keep.append(a)
    # Weld the periodic UV seam (UVs stay split in loop space).
    mesh=bpy.data.meshes.new(f'{info["name"]} | {"sculpt" if l==3 else "retopo LOD"+str(l)}')
    rpts=pts[keep][:,[0,2,1]].copy();rpts[:,1]*=-1
    mesh.from_pydata(rpts.tolist(),[],remap[q].tolist());mesh.update()
    name=f'{"HP" if l==3 else "L"+str(l)} | {info["name"]}'
    obj=bpy.data.objects.new(name,mesh);(high if l==3 else lods[l]).objects.link(obj)
    mesh.materials.append(mat_for(i,info['kind'],l==3))
    for poly in mesh.polygons:poly.use_smooth=True
    uv_layer=mesh.uv_layers.new(name='Sculpt transfer UV')
    uv_layer.data.foreach_set('uv',uv[q.reshape(-1)].astype('f4').reshape(-1))
    obj['source_quads']=lev['quads'];obj['part_id']=i;obj['topology']='Welded quad rings; independent garment surfaces'
    if l!=3:
        # Weighted vertices, normalized <=4 influences. Duplicated influences
        # within a row are accumulated rather than replaced.
        indices=ids[keep];weights=w[keep]
        for b in np.unique(indices[weights>1e-6]):
            vg=obj.vertex_groups.new(name=names[int(b)])
            mask=(indices==b);sumw=np.sum(weights*mask,axis=1)
            for v in np.nonzero(sumw>1e-6)[0]:vg.add([int(v)],float(sumw[v]),'REPLACE')
        mod=obj.modifiers.new('DQ skinning / game binding','ARMATURE');mod.object=rig;mod.use_deform_preserve_volume=True
        obj.parent=rig
    return obj
for i in range(len(meta['parts'])):
    for l in range(4):make_mesh(i,l)
    print('Blender mesh',i,meta['parts'][i]['name'],flush=True)
# Optional actual engine poses exported by --export-bind.
poses_path=out/'poses20.json'
if poses_path.exists():
    bind=[mx(b) for b in B];rest=[rig.data.bones[n].matrix_local.copy() for n in names]
    rig.animation_data_create()
    for clip,frames in json.loads(poses_path.read_text()).items():
        ac=bpy.data.actions.new('GAME_'+clip);ac.use_fake_user=True;rig.animation_data.action=ac
        for k,frame in enumerate(frames):
            mats_pose=[mx(b)@bind[i].inverted()@rest[i] for i,b in enumerate(frame)]
            for i,n in enumerate(names):
                pb=rig.pose.bones[n];parent=B[i]['parent']
                basis=rest[i].inverted()@mats_pose[i] if parent<0 else rest[i].inverted()@rest[parent]@mats_pose[parent].inverted()@mats_pose[i]
                loc,rot,scale=basis.decompose();pb.rotation_mode='QUATERNION';pb.location=loc;pb.rotation_quaternion=rot;pb.scale=scale
                for field in ('location','rotation_quaternion','scale'):pb.keyframe_insert(data_path=field,frame=1+k*2,group=n)
        print('Action',ac.name,len(frames),flush=True)
    rig.animation_data.action=None
    for pb in rig.pose.bones:pb.matrix_basis=Matrix.Identity(4)
# Optional original game head overlay exported in local space by engine.
def make_head():
    import struct
    p=out/'head20.bin'
    if not p.exists():return
    with p.open('rb') as f:
        for l,c in enumerate((64,176)):
            n=struct.unpack('<I',f.read(4))[0];pts=np.frombuffer(f.read(n*12),dtype='<f4').reshape(-1,3)
            cols=c;rows=c;remap=np.arange(n);keep=np.ones(n,dtype=bool)
            for j in range(rows+1):remap[j*(cols+1)+cols]=j*(cols+1);keep[j*(cols+1)+cols]=False
            idx=np.cumsum(keep)-1;remap=idx[remap]
            q=[]
            for j in range(rows):
                for k in range(cols):
                    a=j*(cols+1)+k;q.append([a,a+cols+1,a+cols+2,a+1])
            mesh=bpy.data.meshes.new('Face sculpt' if l else 'Face retopo')
            r=pts[keep][:,[0,2,1]].copy();r[:,1]*=-1
            mesh.from_pydata(r.tolist(),[],remap[np.array(q)].tolist());mesh.update()
            o=bpy.data.objects.new('HP | Head' if l else 'L0 | Head',mesh);(high if l else details).objects.link(o)
            mat=bpy.data.materials.new('Face clay' if l else 'Skin');mat.diffuse_color=(.34,.34,.34,1) if l else (.34,.17,.095,1);mesh.materials.append(mat)
            if not l:
                uv=mesh.uv_layers.new(name='FaceUV')
                for poly in mesh.polygons:
                    for li in poly.loop_indices:
                        v=mesh.loops[li].vertex_index;row,col=divmod(v,cols);uv.data[li].uv=(col/cols,row/rows)
                source_material(mat,'40-ten-mikro',tint=(.96,.79,.72,1))
            for poly in mesh.polygons:poly.use_smooth=True
            if l==0:
                # Point weights for jaw, brows and eyelids based on head-local coordinates.
                P=np.array(B[5]['p']);F=np.array([B[5]['x'],B[5]['y'],B[5]['z']])
                local=(pts[keep]-P)@F.T
                for b in [5,93,94,95,96,97]:o.vertex_groups.new(name=names[b])
                for v,(x,y,z) in enumerate(local):
                    jaw=float(np.clip((-y-.06)/.06,0,1))*.85
                    brow=float(np.exp(-((y-.024)/.017)**2-((abs(x)-.043)/.023)**2))*.42 if z>.04 else 0
                    lid=float(np.exp(-((y+.004)/.009)**2-((abs(x)-.043)/.022)**2))*.6 if z>.05 else 0
                    total=min(.98,jaw+brow+lid)
                    for b,w in [(5,1-total),(93,jaw),(94 if x<0 else 95,brow),(96 if x<0 else 97,lid)]:
                        if w>1e-5:o.vertex_groups[names[b]].add([v],w,'REPLACE')
                mod=o.modifiers.new('Face weighting','ARMATURE');mod.object=rig;mod.use_deform_preserve_volume=True;o.parent=rig
make_head()
def overlays():
    import struct
    path=out/'head20-details.bin'
    if not path.exists():return
    with path.open('rb') as f:
        count=struct.unpack('<I',f.read(4))[0];a=np.frombuffer(f.read(),dtype='<f4').reshape(-1,7)
    assert len(a)==count and count%3==0
    mesh=bpy.data.meshes.new('Original face overlays / eyes, lips, hair, paint')
    pts=a[:,:3];r=pts[:,[0,2,1]].copy();r[:,1]*=-1
    q=np.arange(count).reshape(-1,3)[:,::-1]
    mesh.from_pydata(r.tolist(),[],q.tolist());mesh.update()
    obj=bpy.data.objects.new('L0 | Original face details',mesh);details.objects.link(obj)
    colors=mesh.color_attributes.new(name='GameColor',type='FLOAT_COLOR',domain='POINT')
    colors.data.foreach_set('color',np.c_[np.clip(a[:,3:6],0,1),np.ones(count)].astype('f4').reshape(-1))
    mids=np.unique(a[:,6].astype('i4'))
    for mi in mids:
        m=bpy.data.materials.new(f'Original face / mat {mi}')
        c=np.mean(a[a[:,6]==mi,3:6],axis=0);m.diffuse_color=(*np.clip(c,0,1),1)
        m.use_nodes=True;n=m.node_tree.nodes.new('ShaderNodeVertexColor');n.layer_name='GameColor';p=m.node_tree.nodes.get('Principled BSDF');m.node_tree.links.new(n.outputs['Color'],p.inputs['Base Color']);p.inputs['Roughness'].default_value=.66 if mi!=39 else .36
        mesh.materials.append(m)
    by_id={int(mi):i for i,mi in enumerate(mids)}
    for poly in mesh.polygons:poly.material_index=by_id[int(a[poly.vertices[0],6])];poly.use_smooth=True
    base=np.array(B[5]['p']);F=np.array([B[5]['x'],B[5]['y'],B[5]['z']]);local=(pts-base)@F.T
    for b in [5,93,94,95,96,97]:obj.vertex_groups.new(name=names[b])
    for v,(x,y,z) in enumerate(local):
        mi=int(a[v,6])
        if mi in (40,45,46) and z>.045:
            jaw=float(np.clip((-y-.052)/.064,0,1))*.75
            brow=float(np.exp(-((y-.025)/.014)**2-((abs(x)-.044)/.022)**2))*.35
            lid=float(np.exp(-((y+.003)/.009)**2-((abs(x)-.043)/.022)**2))*.6
        else:jaw=brow=lid=0.
        w=[jaw,brow,lid];sm=sum(w)
        if sm>.98:w=[x*.98/sm for x in w];sm=.98
        for b,w in [(5,1-sm),(93,w[0]),(94 if x<0 else 95,w[1]),(96 if x<0 else 97,w[2])]:
            if w>1e-5:obj.vertex_groups[names[b]].add([v],w,'REPLACE')
    mod=obj.modifiers.new('Face weighting','ARMATURE');mod.object=rig;mod.use_deform_preserve_volume=True;obj.parent=rig
overlays()
# Optional preview accessories exported from existing full actor geometry (not merged into retopo counts).
# Set comfortable viewport, collection visibility and metadata.
for l in (1,2):lods[l].hide_viewport=True;lods[l].hide_render=True
high.hide_viewport=True;high.hide_render=True
scene=bpy.context.scene;scene.unit_settings.system='METRIC'
scene.frame_start=1;scene.frame_end=31;scene.render.fps=30
scene['V20 notes']='Original procedural high-poly, explicit joint-loop retopology, projected tangent normal maps. Garments are discrete surface islands. Runtime faces and accessories are separate.'
bpy.ops.object.select_all(action='DESELECT');rig.select_set(True);bpy.context.view_layer.objects.active=rig
for screen in bpy.data.screens:
    for area in screen.areas:
        if area.type=='VIEW_3D':
            sp=area.spaces.active;sp.shading.type='SOLID';sp.shading.color_type='MATERIAL';sp.region_3d.view_location=(0,0,.95);sp.region_3d.view_distance=3.7
            sp.region_3d.view_rotation=Quaternion((1,0,0),math.radians(82)) @ Quaternion((0,0,1),math.radians(166))
            sp.overlay.show_floor=False;sp.overlay.show_axis_x=False;sp.overlay.show_axis_y=False
bpy.ops.wm.save_as_mainfile(filepath=str(out/'VERAXIS-V32-CharacterRig.blend'),compress=True)
print('SAVED',len(arm.bones),'Blender bones',len(bpy.data.objects),'objects',flush=True)
