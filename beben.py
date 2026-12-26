# beben orkow (model z animacja) -> build/beben.pkl
import zenkit,pickle,numpy as np
v=zenkit.Vfs(); v.mount_disk('D:/Steam/steamapps/common/Gothic/Data/anims.VDF')
md=zenkit.Model.load(v.find('ORCDRUM_1.MDL')); ms=md.mesh; A=ms.attachments; print(list(A)); R=[]
for k,m in A.items():
    Q=np.array([(p.x,p.y,p.z) for p in m.positions],np.float32)
    for z in m.submeshes:
        W=z.wedges
        for t in z.triangles: w=[W[i] for i in t.wedges]; R.append((Q[[q.index for q in w]],np.array([(q.texture.x,q.texture.y) for q in w]),z.material.texture))
print(len(R)); pickle.dump(R,open('build/beben.pkl','wb'))
