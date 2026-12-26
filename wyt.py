# wczytuje siatke swiata z gry uzytkownika, dzieli na spojne czesci -> build/swiat.npz
import zenkit,numpy as np,pickle
G='D:/Steam/steamapps/common/Gothic/'; v=zenkit.Vfs(); v.mount_disk(G+'Data/worlds.VDF')
w=zenkit.World.load(v.find('WORLD.ZEN')); m=w.mesh
P=np.array([(p.x,p.y,p.z) for p in m.positions],np.float32); UV=np.array([(f.texture.x,f.texture.y) for f in m.features],np.float32)
MT=[(a.name,a.texture,tuple(getattr(a.color,k) for k in 'rgb') if hasattr(a.color,'r') else a.color) for a in m.materials]
T=[];TU=[];TM=[]
import sys
B=w.bsp_tree; print([a for a in dir(B) if a[0]!='_'])
LI=set(int(i) for i in B.leaf_polygon_indices) # tylko wielokaty lisci BSP; reszta to uproszczone bryly widoku z daleka
print('lisci',len(LI),'z',len(m.polygons))
for pi,p in enumerate(m.polygons):
    if pi not in LI: continue
    if p.is_ghost_occluder or p.is_portal or p.is_occluder and 0: continue
    i=p.position_indices; f=p.feature_indices
    for k in range(1,len(i)-1): T.append((i[0],i[k],i[k+1])); TU.append((f[0],f[k],f[k+1])); TM.append(p.material_index)
T=np.array(T);TU=np.array(TU);TM=np.array(TM)
par=list(range(len(P)))
def fd(a):
    while par[a]!=a: par[a]=par[par[a]]; a=par[a]
    return a
for a,b,c in T.tolist():
    x,y,z=fd(a),fd(b),fd(c); par[y]=x; par[fd(z)]=x
C=np.array([fd(a) for a in T[:,0].tolist()])
np.savez('build/swiat.npz',P=P,UV=UV,T=T,TU=TU,TM=TM,C=C); pickle.dump(MT,open('build/mat.pkl','wb'))
print(len(T),'trojkatow',len(set(C.tolist())),'czesci'); print(MT[:3])
u,n=np.unique(C,return_counts=True); o=np.argsort(-n)
for k in o[:45]:
    t=C==u[k]; q=P[T[t].ravel()]; mi,ma=q.min(0),q.max(0); tx,tn=np.unique(TM[t],return_counts=True)
    print(u[k],n[k],'sr',*((mi+ma)/2).astype(int),'wym',*(ma-mi).astype(int),[MT[x][1][:-4] for x in tx[np.argsort(-tn)[:4]]])
