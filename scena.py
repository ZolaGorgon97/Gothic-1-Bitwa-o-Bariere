# Scena 3D z modeli gry: ustawianie stworow w pozach z animacji, rasteryzacja partiami, swiatla, cienie i mgla (dla tlo_menu.py)
import math,re,numpy as np,zenkit
GRA='D:/Steam/steamapps/common/Gothic/Data/'
A=zenkit.Vfs(); A.mount_disk(GRA+'anims.VDF'); MS=zenkit.Vfs(); MS.mount_disk(GRA+'meshes.VDF'); TX=zenkit.Vfs(); TX.mount_disk(GRA+'Textures.vdf')
_tx={}
def tex(n): # lista poziomow, od najwiekszego
    n=(n or '').upper()
    if n not in _tx:
        f=TX.find(n.rsplit('.',1)[0]+'-C.TEX') if n else None
        if f is None: _tx[n]=[np.full((4,4,4),120,np.float32)]
        else:
            t=zenkit.Texture.load(f); a=np.frombuffer(bytes(t.mipmap_rgba(0)),np.uint8).reshape(t.height,t.width,4).astype(np.float32); L=[a]
            while min(L[-1].shape[:2])>4: b=L[-1]; L.append((b[::2,::2]+b[1::2,::2]+b[::2,1::2]+b[1::2,1::2])/4)
            _tx[n]=L
    return _tx[n]
def probka(t,u,v):
    h,w=t.shape[:2]; x=u*w-.5; y=v*h-.5; x0=np.floor(x).astype(int); y0=np.floor(y).astype(int); a=(x-x0)[:,None]; b=(y-y0)[:,None]
    return (t[y0%h,x0%w]*(1-a)+t[y0%h,(x0+1)%w]*a)*(1-b)+(t[(y0+1)%h,x0%w]*(1-a)+t[(y0+1)%h,(x0+1)%w]*a)*b
class Siatka: # trojkaty: P (n,3,3), UV (n,3,2), T (n) numer tekstury, N normalne wierzcholkow
    def __init__(s,P,UV,T,N=None):
        s.P=np.asarray(P,np.float64).reshape(-1,3,3); s.UV=np.asarray(UV,np.float64).reshape(-1,3,2); s.T=np.asarray(T,object); s.N=gladkie(s.P) if N is None else N
    def ustaw(s,poz=(0,0,0),obrot=0,skala=1,poch=0):
        c,q=math.cos(obrot),math.sin(obrot); R=np.array([[c,0,-q],[0,1,0],[q,0,c]]); d,e=math.cos(poch),math.sin(poch); R=R@np.array([[1,0,0],[0,d,-e],[0,e,d]]).T if poch else R.T.T
        return Siatka(s.P@R.T*skala+np.array(poz,float),s.UV,s.T,s.N@R.T)
def gladkie(P,kat=.35):
    n=np.cross(P[:,1]-P[:,0],P[:,2]-P[:,0]); key=np.round(P.reshape(-1,3),1); _,ix=np.unique(key,axis=0,return_inverse=True); ix=ix.reshape(-1); S=np.zeros((ix.max()+1,3)); np.add.at(S,ix,np.repeat(n,3,0)); S/=np.linalg.norm(S,axis=1,keepdims=True)+1e-9
    V=S[ix].reshape(-1,3,3); f=n/(np.linalg.norm(n,axis=1,keepdims=True)+1e-9); ostre=(V*f[:,None]).sum(-1)<kat; V[ostre]=np.repeat(f[:,None],3,1)[ostre]; return V
def z_listy(L): return Siatka([t[0] for t in L],[t[1] for t in L],[(t[2] or '').upper() for t in L])
def polacz(L): return Siatka(np.concatenate([s.P for s in L]),np.concatenate([s.UV for s in L]),np.concatenate([s.T for s in L]),np.concatenate([s.N for s in L]))
def _tris(m,Q,tn=lambda t:t):
    R=[]
    for s in m.submeshes:
        W=s.wedges; t=tn(s.material.texture or '')
        for x in s.triangles: w=[W[i] for i in x.wedges]; R.append((Q[[a.index for a in w]],[(a.texture.x,a.texture.y) for a in w],t))
    return R
def rzecz(n):
    m=zenkit.MultiResolutionMesh.load(MS.find(n+'.MRM')); return _tris(m,np.array([(p.x,p.y,p.z) for p in m.positions],float))
def _M(t): return np.array([[t.columns[c][r] for c in range(4)] for r in range(4)],float) if hasattr(t,'columns') else np.array(t,float).reshape(4,4).T
def _mq(w,x,y,z): return np.array([[1-2*(y*y+z*z),2*(x*y-z*w),2*(x*z+y*w)],[2*(x*y+z*w),1-2*(x*x+z*z),2*(y*z-x*w)],[2*(x*z-y*w),2*(y*z+x*w),1-2*(x*x+y*y)]])
def postac(d,anim=None,faza=.5,bron=None,wezel='ZS_RIGHTHAND',czesc=None): # czesc: tylko trojkaty zwiazane z koscmi pasujacymi do wzorca
    import ikony
    mds=d['mds'].upper().replace('.MDS',''); h=zenkit.ModelHierarchy.load(A.find(mds+'.MDH')); N=h.nodes; L=[ikony.M(n.transform) for n in N]
    if anim:
        a=zenkit.ModelAnimation.load(A.find(mds+'-'+anim+'.MAN')); ni=list(a.node_indices); k=int(faza*(a.frame_count-1)); sm=a.samples
        for j,i in enumerate(ni):
            # zenkit podaje skladowe obrotu przesuniete o jedna: w jest w polu z
            s=sm[k*len(ni)+j]; r=s.rotation; p=s.position; m=np.eye(4); m[:3,:3]=_mq(r.z,r.w,r.x,r.y).T; m[:3,3]=(p.x,p.y,p.z)
            if N[i].parent<0: m[0,3]=L[i][0,3]; m[2,3]=L[i][2,3]
            L[i]=m
    G=[]
    for n,m in zip(N,L): G.append((G[n.parent] if 0<=n.parent<len(G) else np.eye(4))@m)
    body=re.sub(r'\.\w+$','',d.get('pancerz') or d['body']).upper(); m=zenkit.ModelMesh.load(A.find(body+'.MDM')); R=[]
    tn=lambda t:re.sub(r'_V0_C0',f"_V{d['btex']}_C{d['skin']}",t) if 'NAKED' in t.upper() else t
    for s in m.meshes:
        W=s.weights; Q=np.zeros((len(W),3))
        for i,ws in enumerate(W):
            for w in ws: Q[i]+=w.weight*(G[w.index]@np.array([w.position.x,w.position.y,w.position.z,1]))[:3]
        if czesc:
            kw=np.array([sum(w.weight for w in ws if re.search(czesc,N[w.index].name.upper())) for ws in W]); Q[kw<.5]=np.nan
        R+=[t for t in _tris(s.mesh,Q,tn) if not np.isnan(t[0]).any()]
    ix={n.name.upper():i for i,n in enumerate(N)}
    def przy(mesh,g,tn=lambda t:t): q=np.array([(p.x,p.y,p.z,1) for p in mesh.positions],float)@G[g].T; return _tris(mesh,q[:,:3],tn)
    for k,a in m.attachments.items():
        if k.upper() in ix: R+=przy(a,ix[k.upper()])
    if d.get('head'): R+=przy(zenkit.MorphMesh.load(A.find(d['head'].upper()+'.MMB')).mesh,ix['BIP01 HEAD'],lambda t:re.sub(r'(HUM_HEAD)_V0_C0',lambda z:f"{z[1]}_V{d['htex']}_C{d['skin']}",t.upper()))
    if bron and wezel in ix: R+=przy(zenkit.MultiResolutionMesh.load(MS.find(bron+'.MRM')),ix[wezel])
    s=z_listy(R); y=s.P[...,1].min(); s.P[...,1]-=y; return s
class Kamera:
    def __init__(k,oko,cel,fov,W,H,sx=0,sy=0):
        k.o=np.array(oko,float); d=np.array(cel,float)-k.o; k.d=d/np.linalg.norm(d); r=np.cross([0,1,0],k.d); k.r=r/np.linalg.norm(r); k.u=np.cross(k.d,k.r); k.W,k.H=W,H; k.f=W/2/math.tan(fov/2); k.cx=W/2+sx*W; k.cy=H/2+sy*H; k.persp=True
    def rzut(k,P):
        q=P-k.o; z=q@k.d; m=np.maximum(z,1e-3); return k.cx+(q@k.r)/m*k.f,k.cy-(q@k.u)/m*k.f,z
class Slonce: # rownolegle, na mape cieni
    def __init__(k,kier,P,W):
        k.d=np.array(kier,float); k.d/=np.linalg.norm(k.d); r=np.cross([0,1,0],k.d); k.r=r/np.linalg.norm(r); k.u=np.cross(k.d,k.r); q=P.reshape(-1,3); a,b=q@k.r,q@k.u; k.W=k.H=W; k.s=(W-8)/max(np.ptp(a),np.ptp(b)); k.a=a.min(); k.b=b.min(); k.persp=False
    def rzut(k,P): return (P@k.r-k.a)*k.s+4,(P@k.u-k.b)*k.s+4,P@k.d
def przytnij(S,k,bl=30.): # trojkaty przecinajace plaszczyzne bliska
    z=(S.P-k.o)@k.d; ile=(z>bl).sum(1); ok=ile==3; O=[Siatka(S.P[ok],S.UV[ok],S.T[ok],S.N[ok])]
    P,U,T,N=[],[],[],[]
    for i in np.where((ile>0)&(ile<3))[0]:
        w=[]
        for a in range(3):
            b=(a+1)%3; va=np.concatenate([S.P[i,a],S.UV[i,a],S.N[i,a]]); vb=np.concatenate([S.P[i,b],S.UV[i,b],S.N[i,b]])
            if z[i,a]>bl: w.append(va)
            if (z[i,a]>bl)!=(z[i,b]>bl): w.append(va+(vb-va)*(bl-z[i,a])/(z[i,b]-z[i,a]))
        for j in range(1,len(w)-1): q=np.stack([w[0],w[j],w[j+1]]); P.append(q[:,:3]); U.append(q[:,3:5]); N.append(q[:,5:]); T.append(S.T[i])
    if P: O.append(Siatka(np.array(P),np.array(U),np.array(T,object),np.array(N)))
    return polacz(O)
def raster(S,k): # -> glebia, numer trojkata, wspolrzedne barycentryczne (z poprawka na perspektywe)
    W,H=k.W,k.H; X,Y,Z=k.rzut(S.P); iz=1/Z if k.persp else np.ones_like(Z); zb=np.full(W*H,1e12); tid=np.full(W*H,-1,np.int64); ba=np.zeros((W*H,2),np.float32)
    x0=np.clip(np.floor(X.min(1)),0,W).astype(int); x1=np.clip(np.ceil(X.max(1)),-1,W-1).astype(int); y0=np.clip(np.floor(Y.min(1)),0,H).astype(int); y1=np.clip(np.ceil(Y.max(1)),-1,H-1).astype(int)
    q=(Y[:,1]-Y[:,2])*(X[:,0]-X[:,2])+(X[:,2]-X[:,1])*(Y[:,0]-Y[:,2]); ok=(x1>=x0)&(y1>=y0)&(np.abs(q)>1e-7); w=np.maximum(x1-x0,y1-y0)+1
    prz=np.array([tex(t)[0][...,3].min()<100 for t in S.T]) if len(S.T)<1 else None; uq,inv=np.unique(S.T.astype(str),return_inverse=True); dz=np.array([tex(t)[0][...,3].min()<100 for t in uq])[inv]
    gr=[2**i for i in range(1,13)]; pop=0
    for g in gr:
        I=np.where(ok&(w>pop)&(w<=g))[0]; pop=g; por=max(1,int(4e5//(g*g)))
        for c in range(0,len(I),por):
            i=I[c:c+por]; gx,gy=np.meshgrid(np.arange(min(g,(x1-x0)[i].max()+1)),np.arange(min(g,(y1-y0)[i].max()+1))); px=(x0[i][:,None]+gx.ravel()); py=(y0[i][:,None]+gy.ravel()); a,b=X[i],Y[i]; qq=q[i][:,None]; fx=px+.5-a[:,2:3]; fy=py+.5-b[:,2:3]
            l0=((b[:,1]-b[:,2])[:,None]*fx+(a[:,2]-a[:,1])[:,None]*fy)/qq; l1=((b[:,2]-b[:,0])[:,None]*fx+(a[:,0]-a[:,2])[:,None]*fy)/qq; l2=1-l0-l1
            m=(l0>=-1e-4)&(l1>=-1e-4)&(l2>=-1e-4)&(px<W)&(py<H); r,s=np.nonzero(m)
            if not len(r): continue
            t=i[r]; l0,l1,l2=l0[r,s],l1[r,s],l2[r,s]; p=py[r,s]*W+px[r,s]; j=iz[t]; n=l0*j[:,0]+l1*j[:,1]+l2*j[:,2]
            if k.persp: zz=1/n; l0=l0*j[:,0]*zz; l1=l1*j[:,1]*zz
            else: zz=l0*Z[t,0]+l1*Z[t,1]+l2*Z[t,2]
            m=zz<zb[p]; t,l0,l1,p,zz=t[m],l0[m],l1[m],p[m],zz[m]
            d=dz[t]
            if d.any():
                U=S.UV[t[d]]; e,f=l0[d][:,None],l1[d][:,None]; uv=e*U[:,0]+f*U[:,1]+(1-e-f)*U[:,2]; al=np.zeros(len(uv)); it=inv[t[d]]
                for x in np.unique(it): y=it==x; al[y]=probka(tex(uq[x])[0],uv[y,0],uv[y,1])[:,3]
                z=np.ones(len(t),bool); z[np.where(d)[0]]=al>110; t,l0,l1,p,zz=t[z],l0[z],l1[z],p[z],zz[z]
            o=np.argsort(-zz,kind='stable'); p,t,l0,l1,zz=p[o],t[o],l0[o],l1[o],zz[o]
            np.minimum.at(zb,p,zz); m=zz<=zb[p]; tid[p[m]]=t[m]; ba[p[m],0]=l0[m]; ba[p[m],1]=l1[m]
    return zb,tid,ba
def powierzchnia(S,k,zb,tid,ba): # punkt, normalna, kolor i polysk dla zakrytych pikseli
    I=np.where(tid>=0)[0]; t=tid[I]; b=ba[I].astype(float); c=np.stack([b[:,0],b[:,1],1-b[:,0]-b[:,1]],-1)[...,None]; pt=(S.P[t]*c).sum(1); n=(S.N[t]*c).sum(1); n/=np.linalg.norm(n,axis=1,keepdims=True)+1e-9; uv=(S.UV[t]*c).sum(1); v=pt-k.o; v/=np.linalg.norm(v,axis=1,keepdims=True); f=(n*v).sum(1)>0; g=np.cross(S.P[t,1]-S.P[t,0],S.P[t,2]-S.P[t,0]); tyl=(g*v).sum(1); 
    n[f]-=1.02*(n[f]*v[f]).sum(1,keepdims=True)*v[f]
    # poziom tekstury z pola trojkata na ekranie
    X,Y,Z=k.rzut(S.P); pe=np.abs((X[:,1]-X[:,0])*(Y[:,2]-Y[:,0])-(X[:,2]-X[:,0])*(Y[:,1]-Y[:,0]))+1e-6; e=S.UV; pu=np.abs((e[:,1,0]-e[:,0,0])*(e[:,2,1]-e[:,0,1])-(e[:,2,0]-e[:,0,0])*(e[:,1,1]-e[:,0,1]))
    uq,inv=np.unique(S.T.astype(str),return_inverse=True); kol=np.zeros((len(I),3),np.float32); it=inv[t]
    for x in np.unique(it):
        y=np.where(it==x)[0]; L=tex(uq[x]); h,w=L[0].shape[:2]; l=np.clip(np.round(.5*np.log2(np.maximum(pu[t[y]]*h*w/pe[t[y]],1))-.35),0,len(L)-1).astype(int)
        for q in np.unique(l): z=y[l==q]; kol[z]=probka(L[q],uv[z,0],uv[z,1])[:,:3]
    kol/=255; kol**=2.2; return I,pt.astype(np.float32),n.astype(np.float32),v.astype(np.float32),kol.astype(np.float32)
def cien(S,sl,pt,n,W=None,prom=1.5): # 0..1, 9 probek
    zb,_,_=raster(S,sl); zb=zb.reshape(sl.H,sl.W); X,Y,Z=sl.rzut(pt+n*6); s=0; bias=9/sl.s*1.2+4
    for a in(-prom,0,prom):
        for b in(-prom,0,prom): s=s+(zb[np.clip((Y+a).astype(int),0,sl.H-1),np.clip((X+b).astype(int),0,sl.W-1)]>Z-bias)
    return s/9
