# zbiera z mapy gry uzytkownika obiekty miasta orkow z obrotami -> build/orkobj.pkl
import zenkit,pickle,math,re,numpy as np
G='D:/Steam/steamapps/common/Gothic/Data/'; v=zenkit.Vfs(); [v.mount_disk(G+a) for a in('worlds.VDF','meshes.VDF','anims.VDF')]
W=zenkit.World.load(v.find('WORLD.ZEN')); R=[]
def idz(l):
    for o in l:
        p=o.position; n=(o.visual.name if o.visual else '').upper()
        if n and math.hypot(p.x+22800,p.z+21500)<4300 and '.' in n and 'PFX' not in n:
            r=o.rotation; M=np.array([[r.columns[c][k] if hasattr(r.columns[c],'__getitem__') else getattr(r.columns[c],'xyz'[k]) for c in range(3)] for k in range(3)]) if hasattr(r,'columns') else np.array(r).reshape(3,3)
            R.append((n,np.array([p.x,p.y,p.z]),M))
        idz(o.children)
try: idz(W.root_objects)
except Exception as e:
    import traceback; traceback.print_exc(); o=W.root_objects[0]; print(type(o.rotation),[a for a in dir(o.rotation) if a[0]!='_'])
pickle.dump(R,open('build/orkobj.pkl','wb')); import collections; print(len(R),collections.Counter(a[0] for a in R).most_common(40))
for a in R:
    if 'GATE' in a[0] or 'LAMP' in a[0]: print(a[0],a[1].astype(int),a[2].round(2).tolist())
for n in('ORCDRUM_1','VWHEEL_1_OC','ORC_STANDING_LAMP','EVT_OC_MAINGATE01_01','ORC_SKULLSONSTAFF','OW_LOB_DEADTREE_04'):
    print(n,[e for e in('.MRM','.MDM','.MDL','.MMB','.MSH') if v.find(n+e)])
x=v.find('ORCDRUM_1.MDL')
if x: m=zenkit.Model.load(x); print([a for a in dir(m) if a[0]!='_'],[a for a in dir(m.mesh) if a[0]!='_'],m.mesh.meshes and len(m.mesh.meshes),list(m.mesh.attachments)[:5])
