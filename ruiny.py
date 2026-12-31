# Uszkodzone wersje budynkow i odlamki, wyciete z gotowych modeli (out/RTS_*.3DS): bez nowej grafiki, te same tekstury gry.
# RTS_U1x lekko zniszczony, RTS_U2x mocno; RTS_ODLfk kawalki, ktore w grze odpadaja
import struct,os,random,math,zlib,numpy as np,gen,sys
O=gen.O
def czytaj(n):
    d=open(O+n+'.3DS','rb').read(); R=[]; st={'v':None,'u':None,'f':None,'m':[]}
    def ob():
        if st['f'] is None: return
        v,u,f=st['v'],st['u'],st['f']
        for m,ix in st['m']:
            for i in ix: a=f[i]; R.append((v[a].copy(),u[a].copy(),m))
        st.update(v=None,u=None,f=None,m=[])
    def ch(a,b):
        while a+6<=b:
            i,l=struct.unpack_from('<HI',d,a); p=a+6; e=a+l
            if i in(0x4D4D,0x3D3D): ch(p,e)
            elif i==0x4000: ob(); q=d.index(b'\0',p)+1; ch(q,e); ob()
            elif i==0x4100: ch(p,e)
            elif i==0x4110: k=struct.unpack_from('<H',d,p)[0]; st['v']=np.frombuffer(d,'<f4',k*3,p+2).reshape(-1,3)[:,[0,2,1]].astype(float)
            elif i==0x4140: k=struct.unpack_from('<H',d,p)[0]; st['u']=np.frombuffer(d,'<f4',k*2,p+2).reshape(-1,2).astype(float)
            elif i==0x4120: k=struct.unpack_from('<H',d,p)[0]; st['f']=np.frombuffer(d,'<u2',k*4,p+2).reshape(-1,4)[:,:3].astype(int); ch(p+2+k*8,e)
            elif i==0x4130: q=d.index(b'\0',p); k=struct.unpack_from('<H',d,q+1)[0]; st['m'].append((d[p:q].decode(),np.frombuffer(d,'<u2',k,q+3).astype(int)))
            a=e
    ch(0,len(d)); return R
def dziel(t,mx):
    p,u,m=t; L=[np.linalg.norm(p[i]-p[(i+1)%3]) for i in range(3)]; i=int(np.argmax(L))
    if L[i]<=mx: return [t]
    a,b,c=i,(i+1)%3,(i+2)%3; q=(p[a]+p[b])/2; w=(u[a]+u[b])/2
    return dziel((np.array([p[a],q,p[c]]),np.array([u[a],w,u[c]]),m),mx)+dziel((np.array([q,p[b],p[c]]),np.array([w,u[b],u[c]]),m),mx)
def obrot(p,r): # losowy obrot kawalka
    q=r.normal(size=4); q/=np.linalg.norm(q); w,x,y,z=q
    return p@np.array([[1-2*(y*y+z*z),2*(x*y-z*w),2*(x*z+y*w)],[2*(x*y+z*w),1-2*(x*x+z*z),2*(y*z-x*w)],[2*(x*z-y*w),2*(y*z+x*w),1-2*(x*x+y*y)]])
# wysokosc pomostu, na ktorym stoja strzelcy: tej podlogi nie wolno wyrwac
POM={'WIE':(800,864,751,503),'MR':(228,236,212,335)}
def rob(typ,f): # skompilowany model >1 MB wywala silnik (kompilacja powieksza plik okolo 3 razy): w razie potrzeby grubsze ciecie
    for g in(1,.7,.45,.2,0):
        w=probuj(typ,f,g)
        if w: return w
    raise SystemExit("za duzy model %s%d"%(typ,f))
def probuj(typ,f,g):
    cz=[c for c in('','B','C','D')] if typ=='HQ' else ['']; T=[]
    for c in cz: T+=czytaj('RTS_%s%d%s'%(typ,f,c))
    r=np.random.default_rng(zlib.crc32(b'%s%d'%(typ.encode(),f))); A=np.concatenate([t[0] for t in T]); lo,hi=np.percentile(A,1,axis=0),np.percentile(A,99,axis=0); lo[1]=max(lo[1],0); roz=hi-lo; H=max(roz[1],1)
    bok=130 if typ in('MR','BR') else 170 if typ!='HQ' else 330; n=int(np.clip(roz[0]*roz[1]*roz[2]/bok**3,14,170)); S=lo+r.random((n,3))*roz
    def kom(P): return np.argmin(((P[:,None]-S[None])**2).sum(-1),1)
    D=[]; mx=bok*(.62 if typ!='HQ' else .75)*(1+(1-g))
    for t in T: # tylko trojkaty lezace w kilku komorkach trzeba pociac
        k=kom(np.vstack([t[0],t[0].mean(0)])); D+=dziel(t,mx) if len(set(k))>1 else [t]
    C=np.array([t[0].mean(0) for t in D]); K=np.concatenate([kom(C[i:i+4000]) for i in range(0,len(C),4000)]); pole=np.array([np.linalg.norm(np.cross(t[0][1]-t[0][0],t[0][2]-t[0][0]))/2 for t in D])
    # najpierw odpadaja wysokie i zewnetrzne czesci; sasiedzi dziury chetniej niz reszta, wiec powstaja wyrwy, a nie sito
    wys=(S[:,1]-lo[1])/H; zew=np.abs((S[:,[0,2]]-(lo+roz/2)[[0,2]])/(roz[[0,2]]/2+1)).max(1); w=1.5*wys+.5*zew+.5*r.random(n); w[wys<.2]-=9
    sr=[S[i] for i in np.argsort(-w)[:3 if typ=='HQ' else 2]]; w+=1.1*np.exp(-np.min([np.linalg.norm(S-s,axis=1) for s in sr],0)/(bok*1.6))
    kol=np.argsort(-w); ch=np.zeros(len(D),bool)
    if typ in POM: y=POM[typ][f]; ch=(C[:,1]>y-75)&(C[:,1]<y+25)
    W=[]
    for et,cel in((1,.17),(2,.42)):
        us=np.zeros(n,bool); s=0; cal=pole.sum()
        for k in kol:
            if s>=cel*cal or w[k]<-5: break
            us[k]=1; s+=pole[(K==k)&~ch].sum()
        zn=us[K]&~ch; R=[D[i] for i in np.where(~zn)[0]]; B=[]
        if zn.any(): # przez wyrwe widac wnetrze: sciany obok niej dostaja druga strone
            Z=C[zn][::max(1,zn.sum()//300)]; bl=np.zeros(len(D),bool)
            for i in range(0,len(C),3000): bl[i:i+3000]=(((C[i:i+3000,None]-Z[None])**2).sum(-1).min(1)<(bok*1.5*g)**2)
            R+=[(D[i][0][[0,2,1]],D[i][1][[0,2,1]],D[i][2]) for i in np.where(bl&~zn)[0]]
            kaw=[k for k in np.where(us)[0] if ((K==k)&zn).sum()>=2]; r.shuffle(kaw)
            for j,k in enumerate(kaw[:{1:5,2:12}[et]]): # gruz: czesc kawalkow lezy pod scianami i w srodku
                ix=np.where((K==k)&zn)[0]; P=np.concatenate([D[i][0] for i in ix]); c=P.mean(0); a=r.random()*6.283; wn=j%3==0; q=(.15+.3*r.random()) if wn else (.42+.14*r.random())
                M=obrot(np.eye(3),r); sk=.75; dol=((P-c)@M*sk)[:,1].min(); o=np.array([(lo[0]+hi[0])/2+math.cos(a)*roz[0]*q,-dol-14,(lo[2]+hi[2])/2+math.sin(a)*roz[2]*q])
                for i in ix: p=(D[i][0]-c)@M*sk+o; R+=[(p,D[i][1],D[i][2]),(p[[0,2,1]],D[i][1][[0,2,1]],D[i][2])]
        W.append(R)
        nz='RTS_U%d%s%d'%(et,typ,f); R.sort(key=lambda t:t[2]); k=len(R)//len(cz)+1
        for i,c in enumerate(cz):
            m=gen.M()
            for p,u,t in R[i*k:(i+1)*k]: m.tri(t,tuple(map(tuple,p.tolist())),tuple(map(tuple,u.tolist())))
            m.write(nz+c)
            if os.path.getsize(O+nz+c+'.3DS')>235000: return
    # odlamki tej frakcji: z domu i muru
    return D,K,pole,W
def odlamki(f):
    r=np.random.default_rng(7+f); nr=0
    for typ,il in(('DOM',3),('MR',3)):
        T=czytaj('RTS_%s%d'%(typ,f)); A=np.concatenate([t[0] for t in T]); lo,hi=A.min(0),A.max(0); lo[1]=max(lo[1],0); D=[]
        for t in T: D+=dziel(t,75)
        C=np.array([t[0].mean(0) for t in D]); kand=[]
        for _ in range(60):
            s=lo+r.random(3)*(hi-lo); ix=np.where(((C-s)**2).sum(1)<78**2)[0]
            if len(ix)>=4: P=np.concatenate([D[i][0] for i in ix]); e=np.sort(np.ptp(P,0)); kand.append((e[1]*e[2]+e[0]*60,ix))
        kand.sort(key=lambda x:-x[0]); uz=set(); k=0
        for _,ix in kand:
            if k>=il or len(uz&set(ix.tolist()))>2: continue
            uz|=set(ix.tolist()); P=np.concatenate([D[i][0] for i in ix]); c=(P.min(0)+P.max(0))/2; m=gen.M()
            n0=sum((np.cross(D[i][0][1]-D[i][0][0],D[i][0][2]-D[i][0][0]) for i in ix),np.zeros(3)); n0=n0/(np.linalg.norm(n0)+1e-6)*9 # grubosc kawalka
            for i in ix:
                p,u,t=D[i]; p=p-c; w=lambda a:tuple(map(tuple,a.tolist())); m.tri(t,w(p),w(u)); m.tri(t,w(p[[0,2,1]]+n0),w(u[[0,2,1]]))
            m.write('RTS_ODL%d%d'%(f,nr)); nr+=1; k+=1
    print('odlamki',f,nr); assert nr>=5
TYPY=('DOM','DOMB','DOMC','KOP','KOS','MAG','LES','WIE','KUZ','MR','BR','HQ')
def jeden(a):
    typ,f=a
    if not os.path.exists(O+'RTS_%s%d.3DS'%(typ,f)) or (f==3 and typ in('KOS','MAG')): return
    D,K,pole,W=rob(typ,f); return typ,f,len(D),[len(x) for x in W]
if __name__=='__main__':
    from concurrent.futures import ProcessPoolExecutor as E
    with E(4) as e:
        for w in e.map(jeden,[(t,f) for t in TYPY[::-1] for f in range(4)]):
            if w: print(*w)
        list(e.map(odlamki,range(4)))
