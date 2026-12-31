# Sprzety, przy ktorych siedza mieszkancy obozow: lawy i fajka wodna, prosto z anims.VDF gracza
from kuznia import mob,GRA
import numpy as np,zenkit
def skora(n): # fajka jest siatka na szkielecie: bierzemy ja w pozie spoczynkowej
    v=zenkit.Vfs(); v.mount_disk(GRA); R=[]
    for s in zenkit.Model.load(v.find(n+'.MDL').data).mesh.meshes:
        m=s.mesh; Q=np.array([(p.x,p.y,p.z) for p in m.positions],float)
        for b in m.submeshes:
            W=b.wedges
            for t in b.triangles: w=[W[i] for i in t.wedges]; R.append((Q[[q.index for q in w]],np.array([(q.texture.x,1-q.texture.y) for q in w]),b.material.texture))
    return R
if __name__=='__main__':
    import bud
    for n,o in(('BENCH_1_OC','RTS_LAW0'),('BENCH_1_NC','RTS_LAW1'),('SMOKE_WATERPIPE','RTS_FAJ0'),('ORCDRUM_1','RTS_BEB0')):
        t=mob(n) or skora(n); A=np.concatenate([x[0] for x in t]); t=[(p-[0,A[:,1].min(),0],u,m) for p,u,m in t] # spod na ziemi, srodek jak w modelu Gothica
        print(o,len(t),A.min(0).astype(int),A.max(0).astype(int),bud.zapisz(t,o))
