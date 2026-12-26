# wspolne: czesci budynkow bez gruntu + prosty renderer z teksturami
import numpy as np,pickle,zenkit,re,math
from PIL import Image
Z=np.load('E:/Claude/gothic-rts/build/swiat.npz'); P,UV,T,TU,TM=(Z[k] for k in('P','UV','T','TU','TM')); MT=pickle.load(open('E:/Claude/gothic-rts/build/mat.pkl','rb'))
vt=zenkit.Vfs(); vt.mount_disk('D:/Steam/steamapps/common/Gothic/Data/Textures.vdf')
GR=re.compile(r'GRAS|MOUNTAIN|SWAMP|STRAND|UNDERWATER|SEA_A|WAT_A|WFALL|OCODPA|OWODPA|NCODPA|PCODPA|OWODFL|DIRT(?!Y)|ROCK|BAUM|TREE|TRNC|WAWANDDA$|FELS|LAKE|OCODFL(?!.*(WOOD|STONE))')
GM=np.array([bool(GR.search(m[1].split('.')[0])) or not m[1] for m in MT])
def split(sel):
    par={}
    def fd(a):
        while par.setdefault(a,a)!=a: par[a]=par[par[a]]; a=par[a]
        return a
    for a,b,c in T[sel].tolist():
        x=fd(a); par[fd(b)]=x; x=fd(a); par[fd(c)]=x
    return np.array([fd(a) for a in T[sel][:,0].tolist()])
_tx={}
def tex(n):
    n=n and n.replace('RTS_LISC','MOWOTREETOP')
    if n not in _tx:
        f=vt.find(n.rsplit('.',1)[0]+'-C.TEX') if n else None
        if f is None: _tx[n]=np.full((4,4,4),160,np.uint8)
        else:
            t=zenkit.Texture.load(f); _tx[n]=np.array(t.to_image(0).convert('RGBA') if hasattr(t,'to_image') else Image.frombytes('RGBA',(t.width,t.height),bytes(t.mipmap_rgba(0))))
    return _tx[n]
def render(tr,size=360,yaw=.0,pit=.9,gain=2.2):
    """tr: lista (p 3x3, uv 3x2, tekstura); widok z gory od -z"""
    A=np.array([t[0] for t in tr],float); c=(A.reshape(-1,3).min(0)+A.reshape(-1,3).max(0))/2; Q=A-c; cy,sy=math.cos(yaw),math.sin(yaw)
    x=Q[...,0]*cy+Q[...,2]*sy; z=-Q[...,0]*sy+Q[...,2]*cy; y=Q[...,1]; u=y*math.cos(pit)+z*math.sin(pit); d=z*math.cos(pit)-y*math.sin(pit)
    s=size*.95/max(np.ptp(x),np.ptp(u),1); X=(x-(x.min()+x.max())/2)*s+size/2; Y=size/2-(u-(u.min()+u.max())/2)*s
    im=np.full((size,size,3),(70,80,60),float); zb=np.full((size,size),1e9)
    for k,(p,uv,tn) in enumerate(tr):
        a,b=X[k],Y[k]; x0,x1=max(0,int(a.min())),min(size-1,int(a.max())+1); y0,y1=max(0,int(b.min())),min(size-1,int(b.max())+1)
        D=(b[1]-b[2])*(a[0]-a[2])+(a[2]-a[1])*(b[0]-b[2])
        if abs(D)<1e-6 or x1<=x0 or y1<=y0: continue
        gx,gy=np.meshgrid(np.arange(x0,x1+1),np.arange(y0,y1+1)); l0=((b[1]-b[2])*(gx-a[2])+(a[2]-a[1])*(gy-b[2]))/D; l1=((b[2]-b[0])*(gx-a[2])+(a[0]-a[2])*(gy-b[2]))/D; l2=1-l0-l1
        dd=l0*d[k][0]+l1*d[k][1]+l2*d[k][2]; t=tex(tn); h,w=t.shape[:2]; uu=((l0*uv[0][0]+l1*uv[1][0]+l2*uv[2][0])*w).astype(int)%w; vv=((l0*uv[0][1]+l1*uv[1][1]+l2*uv[2][1])*h).astype(int)%h; px=t[vv,uu]
        ok=(l0>=0)&(l1>=0)&(l2>=0)&(dd<zb[y0:y1+1,x0:x1+1])&(px[...,3]>100)
        n=np.cross(p[1]-p[0],p[2]-p[0]); n=n/(np.linalg.norm(n)+1e-9); L=.6+.4*abs(n[1])
        im[y0:y1+1,x0:x1+1][ok]=np.clip(px[ok][:,:3]*L*gain,0,255); zb[y0:y1+1,x0:x1+1][ok]=dd[ok]
    return Image.fromarray(im.astype(np.uint8))
def tri(ix): return [(P[T[i]],UV[TU[i]],MT[TM[i]][1]) for i in ix]
