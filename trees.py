import zenkit,glob,collections
v=zenkit.Vfs()
for f in glob.glob('D:/Steam/steamapps/common/Gothic/Data/*.VDF')+glob.glob('D:/Steam/steamapps/common/Gothic/Data/*.vdf'):
    try: v.mount_disk(f)
    except Exception as e: print(f,e)
def tex(n):
    f=v.find(n.rsplit('.',1)[0]+'-C.TEX')
    if not f: return None
    t=zenkit.Texture.load(f); return t.width,t.height,'#%02x%02x%02x'%tuple(t.average_color>>s&255 for s in(16,8,0)) if isinstance(t.average_color,int) else t.average_color
M=[l.split()[0] for x in open('models.txt').read().split('|') for l in [x.strip()] if l and ('TREE' in l.split()[0] or 'BUSH' in l.split()[0])]
for n in dict.fromkeys(M):
    f=v.find(n+'.MRM')
    if not f: continue
    m=zenkit.MultiResolutionMesh.load(f); print(n,[(x.texture,tex(x.texture)) for x in [s.material for s in m.submeshes]], sum(len(s.triangles) for s in m.submeshes))
