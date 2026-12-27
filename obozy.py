# Kwatery Nowego Obozu, Bagna i Orkow: prawdziwe miejsca z mapy gry, przyciete i pomniejszone
import math,re,numpy as np
from kaw import tri,P,T,TM,MT,mn,mx
CC=(mn+mx)/2; NAZ=np.array([m[1].rsplit('.',1)[0] for m in MT])
def wyb(x,z,r,y0=-9999,y1=9999,bez=None):
    ok=(mx[:,0]>x-r)&(mn[:,0]<x+r)&(mx[:,2]>z-r)&(mn[:,2]<z+r)&(mx[:,1]>y0)&(mn[:,1]<y1)&(NAZ[TM]!='')
    if bez: q=re.compile(bez); ok&=~np.array([bool(q.search(n)) for n in NAZ])[TM]
    return tri(np.where(ok)[0])
def klip(tr,pl): # zostaje n.p<=d dla kazdej plaszczyzny (n,d)
    for n,d in pl:
        n=np.asarray(n,float); R=[]
        for p,u,t in tr:
            h=p@n-d
            if (h<=1e-3).all(): R.append((p,u,t)); continue
            if (h>=-1e-3).all(): continue
            A=[]; u=np.asarray(u,float)
            for i in range(3):
                j=(i+1)%3
                if h[i]<=0: A.append((p[i],u[i]))
                if (h[i]<0)!=(h[j]<0) and h[i]!=h[j]: k=h[i]/(h[i]-h[j]); A.append((p[i]+(p[j]-p[i])*k,u[i]+(u[j]-u[i])*k))
            for k in range(1,len(A)-1): R.append((np.array([A[0][0],A[k][0],A[k+1][0]]),np.array([A[0][1],A[k][1],A[k+1][1]]),t))
        tr=R
    return tr
def krag(x,z,r,n=20,sz=1.): return [((math.cos(a),0,math.sin(a)),x*math.cos(a)+z*math.sin(a)+r) for a in (2*math.pi*(i+.5)/n for i in range(n))]
def spojne(tr): # grupy trojkatow stykajacych sie wierzcholkami
    par={}
    def fd(a):
        while par.setdefault(a,a)!=a: par[a]=par[par[a]]; a=par[a]
        return a
    K=[[tuple(np.round(p).astype(int)) for p in t[0]] for t in tr]
    for k in K:
        a=fd(k[0]); par[fd(k[1])]=a; par[fd(k[2])]=fd(k[0])
    G={}
    for k,t in zip(K,tr): G.setdefault(fd(k[0]),[]).append(t)
    return sorted(G.values(),key=len,reverse=True)
def cokol(tr,pl,dol,tx,sr,roz=.5,mak=700.,kaf=700.,N=72): # ciagly skalny stok dookola: obrys biegunowy calego wycinka
    Q=[]
    for p,u,t in tr: # geste probki trojkatow
        m=min(24,int(max(np.linalg.norm(p[1]-p[0]),np.linalg.norm(p[2]-p[0]),np.linalg.norm(p[2]-p[1]))/90)+1)
        Q+=[p[0]+(p[1]-p[0])*a/m+(p[2]-p[0])*b/m for a in range(m+1) for b in range(m+1-a)]
    Q=np.array(Q); Q=Q[Q[:,1]>=dol]; D=Q[:,[0,2]]-np.array(sr); rr=np.hypot(D[:,0],D[:,1]); an=(np.arctan2(D[:,1],D[:,0])/(2*np.pi)*N)%N
    B=[]
    for k in range(N):
        d=np.abs((an-k+N/2)%N-N/2)<.6; r0=rr[d].max(); w=d&(rr>r0-130); B.append((r0,float(np.percentile(Q[w][:,1],35))))
    B=[(B[k][0],sorted((B[k-1][1],B[k][1],B[(k+1)%N][1]))[1]) for k in range(N)] # mediana sasiadow usuwa kolce
    Z=np.array([r-15+min(max(0,y-dol)*roz,mak) for r,y in B]); Z=np.max([np.roll(Z,i) for i in range(-2,3)],0); Z=np.mean([np.roll(Z,i) for i in range(-2,3)],0) # gladka podstawa bez szczelin
    def st(k,f):
        r,y=B[k%N]; h=max(0,y-dol); g=math.sin(k*2.1)*.6+math.sin(k*.9+1)*.4; a=2*math.pi*k/N
        q=r-15+(Z[k%N]-r+15)*(f+(.25*g if f==.5 else 0)); return np.array([sr[0]+math.cos(a)*q,y-h*(f if f!=.5 else .5+.14*g),sr[1]+math.sin(a)*q])
    R=[]; dl=0.
    for k in range(N):
        e=float(np.linalg.norm(st(k+1,0)-st(k,0))); sr3=np.array([sr[0],0,sr[1]])
        for f0,f1 in((0,.5),(.5,1)):
            A,B2,C2,D2=(st(k,f0),dl),(st(k+1,f0),dl+e),(st(k+1,f1),dl+e),(st(k,f1),dl)
            for w in((A,B2,C2),(A,C2,D2)):
                p=np.array([x[0] for x in w]); u=np.array([(x[1]/kaf,-x[0][1]/kaf) for x in w]); c=np.cross(p[1]-p[0],p[2]-p[0])
                if np.linalg.norm(c)<1: continue
                p=p[[0,2,1]]; u=u[[0,2,1]] # stala kolejnosc: zawsze na zewnatrz
                R.append((p,u,tx))
        dl+=e
    return R
def widok(tr,yaw=-.7854,pit=.7): # bez scian odwroconych od kamery, jak w silniku
    d=np.array([-math.sin(yaw)*math.cos(pit),-math.sin(pit),math.cos(yaw)*math.cos(pit)]); return [t for t in tr if np.cross(t[0][1]-t[0][0],t[0][2]-t[0][0])@d>0]
def _kw(put,tr,obr,szer,pod,xz=(0,0)):
    from kaw import np as _n
    return put(tr,fit=szer,yaw=obr,y=0,base=pod,x=xz[0],z=xz[1])
def dachy(tr): # w grze domy zaslanial strop jaskini: wnetrza dostaja sciany i stropy widoczne z zewnatrz, a domy magow dachy
    DOM=re.compile('^NCODWAPUTZ|^NC.DWAROOF|^OMWAGREEN|^NCODWATILE'); R=list(tr)
    for p,u,t in tr:
        if DOM.search(t): n=np.cross(p[1]-p[0],p[2]-p[0]); n=n/(np.linalg.norm(n)+1e-6); R.append((p[[0,2,1]]+n*3,np.asarray(u)[[0,2,1]],'NCODWAROOF03.TGA' if t=='NCIDWAROOF01.TGA' and n[1]>.7 else t))
    # domy Magow Wody: sciany z zielonego kamienia, bez stropu
    Z=np.concatenate([x[0] for x in tr if x[2].startswith(('NCODWATILE','NCODWAPUTZORN'))])
    for G in spojne([x for x in tr if x[2].startswith('NCODFLKACHELN')]):
        q=np.concatenate([x[0] for x in G]); a,b=q.min(0),q.max(0); w=Z[(Z[:,0]>a[0]-120)&(Z[:,0]<b[0]+120)&(Z[:,2]>a[2]-120)&(Z[:,2]<b[2]+120)&(Z[:,1]>a[1]-50)&(Z[:,1]<a[1]+1500)]
        if len(w)<6 or np.ptp(w[:,1])<300 or min(b[0]-a[0],b[2]-a[2])<150: continue
        a,b=w.min(0),w.max(0); z=sorted(set(map(tuple,np.round(w[:,[0,2]]).tolist())))
        def pol(L):
            h=[]
            for v in L:
                while len(h)>1 and (h[-1][0]-h[-2][0])*(v[1]-h[-2][1])-(h[-1][1]-h[-2][1])*(v[0]-h[-2][0])<=0: h.pop()
                h.append(v)
            return h[:-1]
        H=np.array(pol(z)+pol(z[::-1])); c=H.mean(0); H=c+(H-c)*1.1; y=b[1]+5; s=np.array([c[0],y+min(420.,.4*min(b[0]-a[0],b[2]-a[2])),c[1]]); dl=0.
        for i in range(len(H)):
            e,f=H[i],H[(i+1)%len(H)]; w=float(np.hypot(*(f-e))); v=float(np.hypot(*((e+f)/2-c)))
            t=np.array([[e[0],y,e[1]],[f[0],y,f[1]],s]); u=np.array([[dl/500,v/500],[(dl+w)/500,v/500],[(dl+w/2)/500,0]]); dl+=w
            u=.16+.68*(t[:,[0,2]]-H.min(0))/(H.max(0)-H.min(0)) # sam srodek tekstury, bez bialej ramki
            if np.cross(t[1]-t[0],t[2]-t[0])[1]>0: t,u=t[[0,2,1]],u[[0,2,1]]
            R+=[(t,u,'NCODWAROOF02.TGA'),(t[[0,2,1]],u[[0,2,1]],'NCODWAROOF02.TGA')]
    return R
def nowy(put,G,F,r=4300,sr=(-55700,4200),pokaz=0): # cala jaskinia: tarasy chat, wykop posrodku, brama w glebi; przod = wejscie
    k=krag(sr[0],sr[1],r); n=klip(wyb(sr[0],sr[1],r+300,1000,5200,'^OW|GRAS|TUNNEL'),k)
    pl=float(np.median(np.concatenate([t[0] for t in n if 'SAND' in t[2]])[:,1])) # poziom piasku przy wejsciu
    if pokaz:
        for g in spojne(n)[:25]: q=np.concatenate([t[0] for t in g]); print(len(g),q.min(0).astype(int),q.max(0).astype(int),sorted({t[2][:-4] for t in g})[:5])
        print('piasek',pl)
    n=[(np.stack([p[:,0],np.where(p[:,1]<pl,pl-(pl-p[:,1])*.35,p[:,1]),p[:,2]],1),u,t) for p,u,t in n] # plytszy wykop = nizsza podstawa
    dol=min(float(np.concatenate([t[0] for t in n])[:,1].min()),pl-250)-20
    n+=cokol(n,k,dol,'NCODWADARKROCK01.TGA',sr)+put(G('NC_OREHEAP'),x=-56287,z=3513,y=dol+25) # kopa rudy magow wody w wykopie
    n=dachy(n)
    return _kw(put,n,2.356+.7854,F,dol+20)
def swiatynia(put,G,F,sr=(48450,-3900),r=4000,prog=-1990.,sc=.3): # caly dziedziniec swiatyni: schody i portal w skale, slupy z misami, krag, kamienne bloki
    import pickle
    from modele import mrm
    k=krag(sr[0],sr[1],r); n=klip(wyb(sr[0],sr[1],r+300,-6000,3000,'^PCODWATR|BAUM|WACHPOSTEN|^SWAMP_A0|^OWODWAT|PANEL|WAWAND|FLBODEN'),k); R=[]
    for p,u,t in n:
        c=p.mean(0)
        if c[0]<46000 and c[2]>-2000 and t[:2]=='OT': continue # wnetrze swiatyni
        p=p.copy()
        if t[:2]!='OT': # nawis nad schodami cofniety za portal
            d=p[:,[0,2]]-np.array(sr); a=d@np.array([-.716,.698]); b=np.abs(d@np.array([.698,.716])); w=np.clip((p[:,1]+2900)/500,0,1)*np.clip((2600-b)/900,0,1); m=np.maximum(0,2750-a)*w*(a>-500); p[:,0]-=.716*m; p[:,2]+=.698*m
        h=p[:,1]>prog; p[h,1]=prog+(p[h,1]-prog)*sc; lo=p[:,1]<-4250; p[lo,1]=-4250+(p[lo,1]+4250)*.4; R.append((p,u,t))
    dol=min(float(np.concatenate([t[0] for t in R])[:,1].min()),-4330.)-10
    R+=cokol(R,k,dol,'OWODWAMOUNTAINCLOSE.TGA',sr)
    Q=np.concatenate([t[0] for t in R if 'GRASSDA' in t[2] and t[0][:,1].max()<-3300])
    BR=np.array([t[0][0]+(t[0][1]-t[0][0])*a/12+(t[0][2]-t[0][0])*b/12 for t in R if t[2][:2]=='OT' for a in range(13) for b in range(13-a)])[:,[0,2]]
    for i in range(-10,10): # ziemia pod dziurami po drzewach i chatach
        for j in range(-10,-3):
            x,z=sr[0]+i*400,sr[1]+j*400
            if np.hypot(x+200-sr[0],z+200-sr[1])>r-150 or np.hypot(BR[:,0]-x-200,BR[:,1]-z-200).min()<450: continue
            y=[]
            for a,b in((x,z),(x,z+400),(x+400,z+400),(x+400,z)): e=np.argsort(np.hypot(Q[:,0]-a,Q[:,2]-b))[:6]; y.append((a,Q[e][:,1].min()-25,b))
            q=np.array(y)
            for w in((0,1,2),(0,2,3)):
                p=q[list(w)]
                if np.cross(p[1]-p[0],p[2]-p[0])[1]>0: p=p[[0,2,1]]
                R.append((p,p[:,[0,2]]/700,'OWODFLGRASSDA.TGA'))
    for nm,x,y,z in pickle.load(open('build/k/voby.pkl','rb')):
        if nm=='PC_CRYSTALLIGHT_02.3DS' and np.hypot(x-sr[0],z-sr[1])<r-200: R+=[(p*1.8+[x,y,z],u,t) for p,u,t in mrm(nm[:-4])]
    return _kw(put,R,.7+.7854,F,dol+10)
def grunt(tr,x,z): # wysokosc ziemi w punkcie
    y=0.
    for p,u,t in tr:
        a,b,c=p[:,[0,2]]; D=(b[0]-a[0])*(c[1]-a[1])-(c[0]-a[0])*(b[1]-a[1])
        if abs(D)<1e-6: continue
        s=((x-a[0])*(c[1]-a[1])-(c[0]-a[0])*(z-a[1]))/D; q=((b[0]-a[0])*(z-a[1])-(x-a[0])*(b[1]-a[1]))/D
        if s>=0 and q>=0 and s+q<=1: y=max(y,p[0,1]+(p[1,1]-p[0,1])*s+(p[2,1]-p[0,1])*q)
    return y
def beben():
    import pickle; return pickle.load(open('build/beben.pkl','rb')) # z beben.py
def orkowie(put,G,F,jurta=None,sr=(-22500,-21500),r=4100): # miasto orkow z gry: most z klow nad fosa, brama, wieza, namioty; przod = most
    import pickle
    from modele import mrm
    k=krag(sr[0],sr[1],r); n=klip(wyb(sr[0],sr[1],r+300,500,6500,'^SWAMP_A0'),k); R=[]
    for p,u,t in n:
        p=p.copy()
        if not re.search('^OT',t): # skaly od strony widza nizsze, fosa plytsza
            w=np.clip((p[:,0]+22900)/900,0,1); hi=p[:,1]>2650; p[hi,1]-=((p[:,1]-2650)*.72*w)[hi]
            lo=p[:,1]<2350; p[lo,1]=2350-(2350-p[lo,1])*.4
        R.append((p,u,t))
    dol=min(float(np.concatenate([t[0] for t in R])[:,1].min()),2150)-10
    R+=cokol(R,k,dol,'OWODWAMOUNTAINCLOSE.TGA',sr)
    X={'ORC_STANDING_LAMP':2.2,'ORC_SKULLSONSTAFF':2.2,'ORCDRUM_1':2.2,'ORC_E_DEKO_02':1.6,'EVT_OC_MAINGATE01_01':1,'OW_LOB_DEADTREE_07':1,'OW_LOB_DEADTREE_04':1,'BARBQ_SCAV':0}
    for nm,o,M in pickle.load(open('build/orkobj.pkl','rb')):
        e=X.get(nm.split('.')[0],0)
        if not e or np.hypot(o[0]-sr[0],o[2]-sr[1])>r-100: continue
        T=beben() if nm[:7]=='ORCDRUM' else mrm(nm[:-4]); b=min(t[0][:,1].min() for t in T) if e>1 else 0
        for p,u,t in T: q=p.copy(); q[:,1]-=b; q=(q*e+[0,b,0])@M.T+o; R.append((q,u,t))
    for x,z in((-24600,-23900),(-25250,-18950)): # ogniska przy namiotach
        y=[t[0][:,1].mean() for t in n if np.hypot(*(t[0].mean(0)[[0,2]]-[x,z]))<500 and 'FLOOR' in t[2]]; R+=put(G('ORC_FIREPLACE_V1'),s=2,x=x,z=z,y=(np.median(y) if y else 2720)-10)
    for i in range(-8,8): # skalny spod widoczny w szczelinach miedzy skalami
        for j in range(-8,8):
            x,z=sr[0]+i*480,sr[1]+j*480
            if np.hypot(x+240-sr[0],z+240-sr[1])>r-450 or x>-21100 and -22300<z<-18300: continue
            q=np.array([[x,2480.,z],[x,2480.,z+480],[x+480,2480.,z+480],[x+480,2480.,z]]); 
            for w in((0,1,2),(0,2,3)):
                w=list(w); p=q[w]
                if np.cross(p[1]-p[0],p[2]-p[0])[1]>0: p=p[[0,2,1]]
                R.append((p,p[:,[0,2]]/700,'OWODWAMOUNTAINCLOSE.TGA'))
    return _kw(put,R,2.356+.7854,F,dol+10)
