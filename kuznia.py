# Kuznie czterech frakcji: palenisko, kowadlo, kadz i szlifierka z anims.VDF plus domy i stojaki z gry gracza
import math,numpy as np,zenkit
from functools import lru_cache
GRA='D:/Steam/steamapps/common/Gothic/Data/anims.VDF'
@lru_cache(None)
def mob(n):
    import bud
    v=zenkit.Vfs(); v.mount_disk(GRA); m=zenkit.Model.load(v.find(n+'.MDL').data); H=m.hierarchy.nodes
    def mac(i):
        M=np.eye(4)
        while i is not None and 0<=i<len(H):
            c=H[i].transform.columns; T=np.array([[q.x,q.y,q.z,q.w] for q in c],float).T if hasattr(c[0],'x') else np.array(c,float).T
            M=T@M; i=H[i].parent
        return M
    R=[]
    def dod(Q,subs):
        for b in subs:
            W=b.wedges
            for t in b.triangles:
                w=[W[i] for i in t.wedges]; R.append((Q[[q.index for q in w]],np.array([(q.texture.x,1-q.texture.y) for q in w]),b.material.texture)) # silnik odwraca v przy wczytywaniu 3DS
    for i,h in enumerate(H):
        a=m.mesh.attachments.get(h.name)
        if a is None: continue
        M=mac(i); Q=np.array([(p.x,p.y,p.z) for p in a.positions],float); dod(Q@M[:3,:3].T+M[:3,3],a.submeshes)
    return R
def kuznia(f): return [(p+[0,0,25],u,t) for p,u,t in _kuznia(f)]
def _kuznia(f):
    import bud; from bud import put,G,C,g,ork,deg,O1,O2
    q=lambda n,s,x,z,yaw=0,y=0: put(mob(n),s=s,x=x,z=z,yaw=deg(yaw),y=y)
    # warsztat na przodzie (-z): palenisko, kowadlo, kadz, szlifierka
    w=q('BSFIRE_OC',1.55,-270,-150,180)+q('BSANVIL_OC',1.6,-60,-330,30)+q('BSCOOL_OC',1.5,-270,-400)+q('BSSHARP_OC',1.6,140,-370,-20)
    if f==0: return put(G('OC_OLDSAWHOUSE_V1'),fit=880,x=40,z=170)+w+g('OC_WEAPON_SHELF_NEW_V1',1.25,350,-250,20)+g('OC_WEAPON_ARMORHOLDER',1.5,380,-390,20)+g('OC_LOB_FLAG_SMALL',.8,-420,40,0)
    if f==1: return put(G('OW_PLANKHUTII'),fit=820,x=50,z=170)+w+g('OC_WEAPON_SHELF_NEW_V2',1.25,350,-250,20)+g('MIN_ORE_BIG_V1',.5,390,-400)+g('OM_OREBOX_01',1.2,290,-420,20)
    if f==2: return put(C('b_dom'),fit=690,yaw=deg(25),x=70,z=170)+w+g('OC_WEAPON_SHELF_OLD_V1',1.25,350,-270,20)+g('PC_LOB_FIREBOWL',1.1,400,-410)
    return put(ork(*O2),fit=690,x=80,z=170)+w+g('OC_WEAPON_SHELF_OLD_V2',1.25,360,-250,20)+g('ORC_SKULLSONSTAFF',2.,400,-410,20)+g('ORC_SKULLSONSTAFF',2.,-430,-10,-20)
if __name__=='__main__':
    import bud; from PIL import Image
    o=Image.new('RGB',(4*480,480))
    for f in range(4):
        t=kuznia(f); A=np.concatenate([x[0] for x in t]); print(f,len(t),A.min(0).astype(int),A.max(0).astype(int),bud.zapisz(t,'RTS_KUZ%d'%f))
        o.paste(bud.render(t,480,pit=.75),(f*480,0))
    o.save('out/b.png')
