# arkusz gotowych modeli z gry
from czesci import *; from PIL import ImageDraw; import glob
v=zenkit.Vfs(); v.mount_disk('D:/Steam/steamapps/common/Gothic/Data/meshes.VDF')
def mrm(n):
    m=zenkit.MultiResolutionMesh.load(v.find(n+'.MRM')); Q=np.array([(p.x,p.y,p.z) for p in m.positions],np.float32); R=[]
    for s in m.submeshes:
        W=s.wedges
        for t in s.triangles:
            w=[W[i] for i in t.wedges]; R.append((Q[[a.index for a in w]],np.array([(a.texture.x,a.texture.y) for a in w]),s.material.texture))
    return R
if __name__=='__main__':
    N='OW_FOREST_TREE_V1 OW_FOREST_TREE_V2 OW_FOREST_TREE_V3 OW_FOREST_TREE_V5 OW_LOB_TREE_V2 OW_LOB_TREE_V3 OW_LOB_TREE_V4 OW_LOB_TREE_V5 OW_LOB_TREE_V6 OW_LOB_TREE_V8 OW_LOB_TREE_V11 OW_LOB_BUSH_V1 OC_OLDSAWHOUSE_V1 OW_PLANKHUTII OW_LONEHUT OW_LOOKOUT OW_BROKENHUT ORC_TOWER_V01 ORC_STATUE_01 ORC_STATUE_02 MIN_LOB_STOMPERSTAND MIN_LOB_MELTER MIN_LOB_SOLDIERSHUT NC_OREHEAP OW_O_LAKEHUT OW_PALISSADE OW_FOCUSPLATTFORM OW_TUNNELCOVER ORC_BROKEN_COLUMN TPL_ORCSTATUE'.split()
    im=Image.new('RGB',(6*300,5*300)); d=ImageDraw.Draw(im)
    for i,n in enumerate(N):
        try: im.paste(render(mrm(n),300,yaw=.4),(i%6*300,i//6*300))
        except Exception as e: print(n,repr(e)[:90])
        d.text((i%6*300+4,i//6*300+4),n,fill=(255,255,0))
    im.save('out/modele.png')
