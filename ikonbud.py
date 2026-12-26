import os
# Ikony budynkow: obrazki 256x256 ze swiatlem, cieniem i terenem frakcji -> 3 atlasy 1024 (4x4)
import sys,math,numpy as np
from concurrent.futures import ProcessPoolExecutor
from PIL import Image,ImageFilter
from czesci import tex
import ikony
O='E:/Claude/gothic-rts/out/'
LISTA=[f'RTS_{b}{f}' for f in range(4) for b in('HQ','DOM','DOMB','DOMC','KOP','KOS','MAG','LES','WIE') if not(b=='KOS' and f==3)]+['RTS_SUP0']
MIP={}; ZN=float(__import__('os').environ.get('ZN','-1'))
def mip(n,l):
    if n not in MIP:
        a=np.asarray(tex(n)).astype(float); L=[a]
        while min(L[-1].shape[:2])>4 and all(q%2==0 for q in L[-1].shape[:2]): b=L[-1]; L.append((b[::2,::2]+b[1::2,::2]+b[::2,1::2]+b[1::2,1::2])/4)
        MIP[n]=L
    return MIP[n][min(l,len(MIP[n])-1)]
def probka(t,u,v):
    h,w=t.shape[:2]; x=u*w-.5; y=v*h-.5; x0=np.floor(x).astype(int); y0=np.floor(y).astype(int); a=(x-x0)[...,None]; b=(y-y0)[...,None]
    return (t[y0%h,x0%w]*(1-a)+t[y0%h,(x0+1)%w]*a)*(1-b)+(t[(y0+1)%h,x0%w]*(1-a)+t[(y0+1)%h,(x0+1)%w]*a)*b
def raster(X,Y,D,S,fn):
    for i in range(len(X)):
        a,b=X[i],Y[i]; x0,x1=max(0,int(a.min())),min(S-1,int(a.max())+1); y0,y1=max(0,int(b.min())),min(S-1,int(b.max())+1); q=(b[1]-b[2])*(a[0]-a[2])+(a[2]-a[1])*(b[0]-b[2])
        if abs(q)<1e-6 or x1<x0 or y1<y0: continue
        gx,gy=np.meshgrid(np.arange(x0,x1+1),np.arange(y0,y1+1)); l0=((b[1]-b[2])*(gx-a[2])+(a[2]-a[1])*(gy-b[2]))/q; l1=((b[2]-b[0])*(gx-a[2])+(a[0]-a[2])*(gy-b[2]))/q; l2=1-l0-l1
        m=(l0>=-.002)&(l1>=-.002)&(l2>=-.002)
        if m.any(): fn(i,slice(y0,y1+1),slice(x0,x1+1),m,l0,l1,l2,l0*D[i][0]+l1*D[i][1]+l2*D[i][2],abs(q))
def baza(d): # uklad patrzacy wzdluz d
    d=d/np.linalg.norm(d); r=np.cross([0,1,0],d); r/=np.linalg.norm(r); return r,np.cross(d,r),d
def obraz(n):
    f=int(n[-1]); tr=ikony.bud3ds(n); P=np.array([t[0] for t in tr],float); UV=np.array([t[1] for t in tr],float); hq=n.startswith('RTS_HQ'); kom=n=='RTS_MAG1'
    if hq:
        N=np.cross(P[:,1]-P[:,0],P[:,2]-P[:,0]); zn=ZN
        vv=np.array([math.sin(.7854)*math.cos(.62),-math.sin(.62),math.cos(.7854)*math.cos(.62)]); z_=(N*zn)@vv<=0; tr=[x for x,q in zip(tr,z_) if q]; P=P[z_]; UV=UV[z_]
    lo,hi=P.reshape(-1,3).min(0),P.reshape(-1,3).max(0); c=(lo+hi)/2; R=max(hi[0]-lo[0],hi[2]-lo[2])*.5; y0=lo[1] if not hq else max(lo[1],0)
    G=R*14; g=np.array([[-G,0,-G],[G,0,-G],[G,0,G],[-G,0,G]])+[c[0],y0+1,c[2]]; gu=(g[:,[0,2]])/900
    P=np.concatenate([P,g[[0,1,2]][None],g[[0,2,3]][None]]); UV=np.concatenate([UV,gu[[0,1,2]][None],gu[[0,2,3]][None]]); T=[t[2] for t in tr]+['@']*2
    yaw=.7854 if hq or kom else .62 ; pit=.62 if hq or kom else .46; view=np.array([math.sin(yaw)*math.cos(pit),-math.sin(pit),math.cos(yaw)*math.cos(pit)]); S=768
    r,u,d=baza(view); Q=np.stack([P@r,P@u,P@d],-1); B=Q[:-2].reshape(-1,3); w=np.ptp(B[:,0]); h=np.ptp(B[:,1]); k=S*(.9 if hq else .84)/max(w,h); mx=(B[:,0].min()+B[:,0].max())/2; my=(B[:,1].min()+B[:,1].max())/2
    X=(Q[...,0]-mx)*k+S/2; Y=S*(.5 if hq else .44)-(Q[...,1]-my)*k
    sun=np.array([.75,-1.0,.12]) if not(hq or kom) else np.array([.95,-1.05,-.1]); lr,lu,ld=baza(sun); sun=sun/np.linalg.norm(sun)
    # mapa cienia
    SL=P[:-2]; q=SL.reshape(-1,3); sx,sy=q@lr,q@lu; ks=(S-8)/max(np.ptp(sx),np.ptp(sy)); ox,oy=sx.min(),sy.min(); SM=np.full((S,S),1e9)
    def cien(i,ys,xs,m,a,b,cc,dd,A):
        z=SM[ys,xs]; m=m&(dd<z)
        t=mip(T[i],2)
        if t[...,3].min()<100 and m.any(): px=probka(t,a*UV[i][0,0]+b*UV[i][1,0]+cc*UV[i][2,0],a*UV[i][0,1]+b*UV[i][1,1]+cc*UV[i][2,1]); m=m&(px[...,3]>110)
        z[m]=dd[m]
    raster((SL@lr-ox)*ks+4,(SL@lu-oy)*ks+4,SL@ld,S,cien)
    im=np.zeros((S,S,3)); zb=np.full((S,S),1e9); czy=np.zeros((S,S),bool); gt=Image.open(O+f'GND_{f}.png') if __import__('os').path.exists(O+f'GND_{f}.png') else None
    GN=['OCODFLOOREARTH','NCODFLOORSTONE','PSIODFLOOR','ORCODFLOOR']; tint=np.array([[96,82,62],[92,88,80],[66,70,46],[74,60,48]][f],float); rn=np.random.default_rng(3); sz=[rn.random((8*2**j,8*2**j)) for j in range(5)]
    def ziemia(x,z):
        v=0
        for j,s in enumerate(sz): v=v+probka(s[...,None],x/(R*4)+.31*j,z/(R*4)+.17*j)[...,0]*[.34,.26,.18,.12,.10][j]
        tr=np.clip((v-.5)*5+.25,0,1)[...,None]; tr2=[[78,80,48],[76,82,60],[52,66,38],[74,68,46]][f]
        return (tint*(1-tr)+np.array(tr2,float)*tr)*(.62+.8*v)[...,None]
    def rys(i,ys,xs,m,a,b,cc,dd,A):
        z=zb[ys,xs]; m=m&(dd<z)
        if not m.any(): return
        W=a[m][:,None]*P[i][0]+b[m][:,None]*P[i][1]+cc[m][:,None]*P[i][2]
        if T[i]=='@': col=ziemia(W[:,0],W[:,2]); n_=np.array([0,1.,0]); gain=1.5
        else:
            U=a[m]*UV[i][0,0]+b[m]*UV[i][1,0]+cc[m]*UV[i][2,0]; V=a[m]*UV[i][0,1]+b[m]*UV[i][1,1]+cc[m]*UV[i][2,1]; t0=mip(T[i],0); e=np.ptp(UV[i],0)*[t0.shape[1],t0.shape[0]]; l=max(0,int(math.log2(max(1,math.sqrt(max(e[0]*e[1],1)/max(A,1)))))); px=probka(mip(T[i],l),U,V); ok=px[:,3]>110
            if not ok.all(): mm=np.zeros_like(m); mm[m]=ok; m=mm; W=W[ok]; px=px[ok]
            if not len(W): return
            col=px[:,:3]; n_=np.cross(P[i][1]-P[i][0],P[i][2]-P[i][0]); n_=n_/(np.linalg.norm(n_)+1e-9); n_=-n_ if n_@view>0 else n_; gain=1.6 if n=='RTS_HQ1' else 2.15
        s=max(0,-(n_@sun)); lx=((W@lr-ox)*ks+4); ly=((W@lu-oy)*ks+4); ld_=W@ld; sh=0; bias=R*.022+8
        for ax,ay in((-1.6,-.6),(.6,-1.6),(1.6,.6),(-.6,1.6),(0,0)):
            jx=(lx+ax).astype(int); jy=(ly+ay).astype(int); inn=(jx>=0)&(jy>=0)&(jx<S)&(jy<S); q=np.ones(len(W)); q[inn]=(SM[jy[inn],jx[inn]]>ld_[inn]-bias); sh=sh+q/5
        niebo=.5+.5*n_[1]; L=(sh*s)[:,None]*np.array([1.18,1.02,.76])+np.array([.30,.33,.42])*(.55+.65*niebo)
        if T[i]=='@': rr=np.hypot(W[:,0]-c[0],W[:,2]-c[2])/R; L=L*np.clip(.62+.38*(rr-.55)/.5,.62,1)[:,None]
        else: L=L*np.clip(.72+.28*(W[:,1]-y0)/(.22*(hi[1]-y0)+1),.72,1)[:,None]
        im[ys,xs][m]=np.clip(col*L*gain,0,400); z[m]=(W@d); czy[ys,xs][m]=T[i]!='@'
    raster(X,Y,Q[...,2],S,rys)
    # niebo i zamglenie w glebi
    yy=np.linspace(0,1,S)[:,None,None]; mg=np.array([[150,112,70],[104,122,138],[96,122,84],[138,84,54]][f],float); tlo=mg*(.30+.75*yy); pus=zb>1e8; im[pus]=np.broadcast_to(tlo,im.shape)[pus]
    if not pus.all(): far=np.clip((zb-(c@d)-R*1.0)/(R*3.2),0,1)*(~czy); far[pus]=0; im=im*(1-far[...,None]*.85)+tlo*far[...,None]*.85
    im=255*(1-np.exp(-im/150)); g_=im.mean(-1,keepdims=True); im=np.clip(g_+(im-g_)*1.08,0,255); im=np.clip((im-10)*1.10,0,255)
    A=Image.fromarray(im.astype(np.uint8)).resize((256,256),Image.LANCZOS).filter(ImageFilter.UnsharpMask(1.1,70,2)); a=np.asarray(A).astype(float)
    x=np.linspace(-1,1,256); vx,vy=np.meshgrid(x,x); ma=Image.fromarray(np.uint8(czy*255)).resize((256,256),Image.BOX); mb=np.asarray(ma.filter(ImageFilter.GaussianBlur(4)))/255.
    win=np.clip(1.28-(np.abs(vx)**3.2+np.abs(vy)**3.2)*.75,0,1)[...,None]; win=np.maximum(win,mb[...,None]*.92); a=a*win
    b=np.clip(np.asarray(A).astype(float),0,255); return Image.fromarray(np.dstack([b,win[...,0]*255]).astype(np.uint8),'RGBA')
def mapka(m): # miniatura mapy ze sklejonych tekstur ziemi, obrocona jak na minimapie
    import zenkit; q=Image.new('RGB',(320,320))
    for a in range(5):
        for b in range(5):
            t=zenkit.Texture.load(open(O+f'RTS_M{m}_{a}{b}-C.TEX','rb').read()); l=max(0,int(math.log2(t.width))-6); w=max(1,t.width>>l); q.paste(Image.frombytes('RGBA',(w,w),bytes(t.mipmap_rgba(l))).convert('RGB').resize((64,64)),(a*64,(4-b)*64))
    r=q.convert('RGBA').rotate(45,Image.BICUBIC,expand=True).resize((250,250),Image.LANCZOS); a=np.asarray(r).astype(float); a[...,:3]=np.clip(a[...,:3]*1.45,0,255); o=Image.new('RGBA',(256,256)); o.paste(Image.fromarray(a.astype(np.uint8)),(3,3)); return o
def main():
    from swiat import zapisz1
    L=[n for n in LISTA if not sys.argv[1:] or n in sys.argv[1:]]
    from mapa import D as MP; C=O+'../build/ikb_%d.png'
    if L==[] and sys.argv[1:]==['mapy'] and os.path.exists(C%(len(LISTA)-1)): L=LISTA; R=[Image.open(C%i).convert('RGBA') for i in range(len(LISTA))] # same miniatury map, budynki z poprzedniego razu
    else:
        if sys.argv[1:]==['mapy']: L=LISTA
        with ProcessPoolExecutor(6) as ex: R=list(ex.map(obraz,L))
        if len(L)==len(LISTA): [r.save(C%i) for i,r in enumerate(R)]
    if len(L)==len(LISTA):
        R+=[mapka(m) for m in range(len(MP))]
        for k in range(3):
            A=np.zeros((1024,1024,4),np.uint8)
            for i,r in enumerate(R[k*16:k*16+16]): A[i//4*256:i//4*256+256,i%4*256:i%4*256+256]=np.asarray(r)
            zapisz1(Image.fromarray(A,'RGBA'),'RTS_ICB%d'%k,'DXT3')
        print(len(R),'ikon budynkow i map')
    s=Image.new('RGB',(9*200,5*200))
    for i,r in enumerate(R): q=r.resize((198,198),Image.LANCZOS); s.paste(q,(i%9*200,i//9*200),q)
    s.save(O+'a.png')
if __name__=='__main__': main()
