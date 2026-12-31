import bpy,numpy as np,sys
o=bpy.data.objects['Hamster']; bpy.context.view_layer.objects.active=o; o.select_set(True)
for m in list(o.modifiers): o.modifiers.remove(m)
if o.data.shape_keys: o.shape_key_clear()
bpy.ops.object.mode_set(mode='EDIT'); bpy.ops.mesh.select_all(action='SELECT'); bpy.ops.mesh.separate(type='LOOSE'); bpy.ops.object.mode_set(mode='OBJECT')
D={}; k=0
for p in sorted([x for x in bpy.data.objects if x.type=='MESH'],key=lambda x:-len(x.data.polygons)):
    n=len(p.data.polygons); W=np.array([p.matrix_world@v.co for v in p.data.vertices])
    vg={}
    for v in p.data.vertices:
        for g in v.groups: vg[p.vertex_groups[g.group].name]=vg.get(p.vertex_groups[g.group].name,0)+g.weight/len(W)
    mats=sorted({p.data.materials[f.material_index].name for f in p.data.polygons})
    c=W.mean(0); print('CZ',k,'poly',n,'sr',c.round(3),'roz',(W.max(0)-W.min(0)).round(3),mats,{a:round(b,2) for a,b in vg.items()},len(p.data.uv_layers))
    if n>300:
        m=p.modifiers.new('d','DECIMATE'); m.ratio=max(.004,min(1,(1500 if n>20000 else 90 if n>1500 else 56 if n>1000 else 40)/(2*n)))
    d=p.evaluated_get(bpy.context.evaluated_depsgraph_get()).to_mesh(); d.calc_loop_triangles()
    uv=d.uv_layers.active.data if d.uv_layers.active else None
    P=np.array([p.matrix_world@v.co for v in d.vertices],np.float32); T=np.array([t.vertices[:] for t in d.loop_triangles],np.int32)
    U=np.array([[uv[l].uv[:] if uv else (0,0) for l in t.loops] for t in d.loop_triangles],np.float32)
    M=np.array([t.material_index for t in d.loop_triangles],np.int32); N=np.array([p.matrix_world.to_3x3()@v.normal for v in d.vertices],np.float32)
    D[f'P{k}'],D[f'T{k}'],D[f'U{k}'],D[f'M{k}'],D[f'N{k}']=P,T,U,M,N; D[f'c{k}']=c; print('   po',len(T)); k+=1
D['ile']=k; D['mat']=np.array([m.name for m in o.data.materials]); np.savez(sys.argv[-1],**D)
