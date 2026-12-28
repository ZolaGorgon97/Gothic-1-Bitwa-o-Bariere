# czytanie tekstur z gry (skrot z czesci.py)
import numpy as np,zenkit
from PIL import Image
vt=zenkit.Vfs(); vt.mount_disk('D:/Steam/steamapps/common/Gothic/Data/Textures.vdf')
_tx={}
def tex(n):
    n=n and n.replace('RTS_LISC','MOWOTREETOP')
    if n not in _tx:
        f=vt.find(n.rsplit('.',1)[0]+'-C.TEX') if n else None
        if f is None: _tx[n]=np.full((4,4,4),160,np.uint8)
        else:
            t=zenkit.Texture.load(f); _tx[n]=np.array(t.to_image(0).convert('RGBA') if hasattr(t,'to_image') else Image.frombytes('RGBA',(t.width,t.height),bytes(t.mipmap_rgba(0))))
    return _tx[n]
