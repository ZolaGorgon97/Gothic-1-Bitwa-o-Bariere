# Twierdza Starego Obozu: prawdziwy zamek z mapy gry (pomniejszony), wokol palisada i chaty Zewnetrznego Pierscienia
import math,random,re,numpy as np,gen
from czesci import split
from kaw import tri,cut,P,T,TM,MT,mn,mx
ZLE=re.compile('HUTROOF|HUTWALL|HUTCEIL|SIFFGRABEN|WOODLI|WOODMI|WOODDA|BIGWOOD|LIGHTWOOD|OLDWOOD|BRETTER|GRAS|INSIDE')
def brama(G,konce):
    # polnocna brama Starego Obozu: dwie baszty z bali, miedzy nimi oryginalna klapa z pni (EVT_OC_MAINGATE01_01) na linach
    BW,KN,DS='OCODWABIGWOODMI','OCODWA4RINGS','OCODWAWOODMI'; b=gen.M()
    ks=lambda m,x,y,z,w,h,d,top=None: b.box(m,x,y,z,w,h,d,top=top,rot=0)
    for k in(-1,1):
        x=k*148; ks(BW,x,-10,0,116,225,150,DS)
        for dx,dz,w,d in((0,-69,116,14),(0,69,116,14),(-52,0,14,126),(52,0,14,126)): ks(BW,x+dx,212,dz,w,36,d,KN)
        ks(BW,k*96,-10,-88,26,205,30,KN) # slup przy klapie
    ks(BW,0,150,52,184,34,40,DS); ks(BW,0,184,68,184,30,10,KN) # pomost nad przejsciem
    R=[(np.array(p,float),np.array(uv,float),m+'.TGA') for m,F in b.f.items() for p,uv in F]
    A=math.radians(56); c,q=math.cos(A),math.sin(A); s=.18; os=np.array([0,172,-84.]) # os klapy
    M=np.array([(1,0,0),(0,c,-q),(0,q,c)]); wr=lambda p:(p-np.array([440,0,0]))@M*s+os # os klapy wzdluz x, skrzydlo ku -z
    R+=[(wr(p),u,m) for p,u,m in G('EVT_OC_MAINGATE01_01')]
    lina=G('EVT_OC_MAINGATE01_03')
    for k in(-1,1):
        a=np.array([k*98,232,-60.]); e=wr(np.array([440+k*330.,60,-690])); d=e-a; l=np.linalg.norm(d); d/=l; bx=np.cross([0,1,0],d); bx/=np.linalg.norm(bx); by=np.cross(d,bx); N=np.array([bx*.14,by*.03,d*l/823])
        R+=[(p@N+(a+e)/2,u,m) for p,u,m in lina]
    r=2**-.5; O=np.array([(r,0,-r),(0,1,0),(r,0,r)]); C=(np.array(konce[0])+np.array(konce[1]))/2
    return [(p@O+np.array([C[0],0,C[1]]),u,m) for p,u,m in R]
def zamek(put,norm,G):
    ix=cut(-6100,4300,-4600,4900,-2500,9999); c=(mn[ix]+mx[ix])/2; zl=np.array([bool(ZLE.search(MT[t][1])) for t in TM[ix]])
    kam=np.array([bool(re.search('TOR(?!FENSTER)|ZIEGEL|STONE',MT[t][1])) for t in TM[ix]]); zl|=~kam&(c[:,2]<-3500)
    ix=ix[~(zl&((c[:,0]<-4300)|(c[:,0]>1900)|(c[:,2]>1900)|(c[:,2]<-3500)|(c[:,1]<-300)))]
    sp=split(ix); u,nr=np.unique(sp,return_counts=True); ma=dict(zip(u.tolist(),nr.tolist())); c=(mn[ix]+mx[ix])/2
    ix=ix[[ma[k]>=14 or (-4600<q[0]<2300 and -3300<q[2]<2600 and q[1]>-200) for k,q in zip(sp.tolist(),c)]] # bez luznych okien i belek po chatach
    t=norm(tri(ix)); t=[(p*np.array([1,1.15,1]),u,x) for p,u,x in t]
    R=put(t,s=.102,y=0,base=-900*1.15)
    R=[(p+np.array([15,0,15]),u,x) for p,u,x in R]; R=[q for q in R if np.hypot(q[0][:,0],q[0][:,2]).max()<800 and abs(q[0][:,[0,2]]).max()<620]
    # palisada: te same deski i skory co w grze, zarys jak prawdziwy krag (kwadrat z zaokraglonymi rogami)
    b=gen.M(); r=random.Random(3); A=655
    def pkt(a): c,q=math.cos(a),math.sin(a); k=(abs(c)**3.6+abs(q)**3.6)**(-1/3.6); return (A*k*c,A*k*q)
    N=720; L=[pkt(math.radians(-121+332*i/N)) for i in range(N+1)] # przerwa = brama w rogu od strony kamery (225 st.)
    def dl(p,q): return math.dist(p,q)
    W=[L[0]]
    for p in L[1:]:
        if dl(W[-1],p)>=84: W.append(p)
    def sc(m,p,q,y0,y1,ku): # ku: 1 na zewnatrz, -1 do srodka
        a,c=(p,q) if ku>0 else (q,p); P1,P2,P3,P4=(a[0],y0,a[1]),(c[0],y0,c[1]),(c[0],y1,c[1]),(a[0],y1,a[1]); b.tri(m,(P1,P2,P3),((0,1),(1,1),(1,0))); b.tri(m,(P1,P3,P4),((0,1),(1,0),(0,0)))
    for i in range(len(W)-1):
        p,q=W[i],W[i+1]; h=r.uniform(-5,7); zw=lambda f:((p[0]*f,p[1]*f),(q[0]*f,q[1]*f))
        for ku,f,d,g in((1,1,('OCODWARINGBRETTERLI','OCODWARINGBRETTERMI'),('OCODWARINGTOPLI','OCODWARINGTOPMI')),(-1,.985,('OCODWARINGBRETTERMI','OCODWARINGBRETTERLI'),('OCODWARINGAI','OCODWARINGDA'))):
            a,c=zw(f); sc(r.choice(d),a,c,-6,72,ku); sc(r.choice(g),a,c,72,154+h,ku)
        if i%3==0: b.box('OCODWADARKWOODMI',p[0]*1.012,-6,p[1]*1.012,11,176+h,11)
    R+=[(np.array(p,float),np.array(uv,float),m+'.TGA') for m,F in b.f.items() for p,uv in F]
    R+=brama(G,(W[0],W[-1]))
    for a,s_ in((.0,.95),(.78,1),(1.4,.9),(2.35,1),(3.1,.95),(5.5,.95)):
        x,z=pkt(a); R+=put(G('OW_LONEHUT'),fit=165*s_,x=x*.85,z=z*.85,yaw=a*1.7)
    return R
