# Mapy: wysokosci, gory, woda, drogi, mosty (src/teren.h) + ziemia wypieczona w teksturach, swiat, woda i Bariera. Uklady wlasne.
import hashlib,pickle,json,os
import math,heapq,sys,io,struct,glob,json,numpy as np,gen
from PIL import Image,ImageDraw
from multiprocessing import Pool
Q=50; CELL=200
R2=lambda x,z:[(x,z),(1-x,1-z)]
MX=lambda x,z:[(x,z),(1-x,z)]
M4=lambda x,z:[(x,z),(1-x,1-z),(1-x,z),(x,1-z)]
R4=lambda x,z:[(x,z),(1-z,x),(1-x,1-z),(z,1-x)]
# jez: x,z,promien,gleboko; rz: lamana,polowa szerokosci; gor: lamana,promien,wysokosc; brod: punkt
D=[dict(n='Dolina Rudy',S=20000,k=5,op=R2,st=[(.16,.16),(.84,.84)],ore=[(.28,.72),(.72,.28),(.5,.5)],cel=2,
  jez=[(.19,.41,900,1),(.40,.13,520,0),(.63,.55,480,0)],rz=[([(-.03,.62),(.12,.58),(.26,.50),(.36,.40),(.44,.29),(.52,.15),(.61,-.03)],330)],
  gor=[([(.05,.92),(.14,.88)],2000,1250),([(.36,.67),(.43,.60)],950,850),([(.31,.30),(.33,.27)],620,520),([(.02,.30),(.03,.36)],800,700)],brod=[(.065,.60),(.57,.055)],tr=('OCODFLGRAS','NCODFLGRASDA','OCODFLSAND','OWODWAMOUNTAINCLOSE'),wo='OWODSEA_A0'),
 dict(n='Mokradła',S=20000,k=5,op=R2,st=[(.5,.14),(.5,.86)],ore=[(.22,.5),(.78,.5),(.5,.5)],cel=2,
  jez=[(.27,.29,1150,1),(.75,.32,1000,1),(.10,.66,900,1),(.48,.375,560,0),(.36,.53,480,0),(.10,.40,560,0),(.62,.43,420,0),(.90,.16,700,0)],rz=[],
  gor=[([(.05,.14),(.10,.07)],1500,1000),([(.62,.62),(.66,.56)],750,650),([(.03,.50),(.05,.53)],800,700)],brod=[],tr=('NCODFLGRASDA','OCODFLGRAS','NCODPASTONEMUD','OWODWAMOUNTAINCLOSE'),wo='SWAMP_A0'),
 dict(n='Trzy Obozy',S=24000,k=5,op=MX,st=[(.5,.15),(.15,.8),(.85,.8)],ore=[(.5,.5),(.36,.48),(.64,.48),(.5,.74)],cel=0,
  jez=[(.27,.31,1100,1),(.5,.90,1100,1),(.42,.62,520,0),(.08,.56,560,0)],rz=[([(-.03,.47),(.07,.45),(.16,.41),(.25,.33)],330),([(.5,1.03),(.5,.9)],300)],
  gor=[([(.05,.20),(.10,.27)],1500,1200),([(.33,.62),(.36,.70)],900,850),([(.43,.36),(.45,.33)],620,560),([(.30,.05),(.34,.02)],1100,900)],brod=[(.04,.46)],tr=('NCODFLGRAS','OWODFLGRASSMI','OCODFLSAND','OWODWADARKSTONE'),wo='OWODSEA_A0'),
 dict(n='Kocioł',S=26000,k=5,op=M4,st=[(.15,.15),(.85,.85),(.85,.15),(.15,.85)],ore=[(.5,.5),(.5,.22),(.5,.78),(.22,.5),(.78,.5)],cel=0,
  jez=[(.335,.215,950,1),(.13,.40,800,1),(.42,.09,520,0),(.40,.50,450,0)],rz=[([(.35,-.03),(.33,.07),(.345,.14),(.335,.2)],310)],
  gor=[([(.43,.34),(.37,.37),(.34,.43)],1000,1300),([(.5,.0),(.5,.05)],1300,1000),([(.0,.5),(.05,.5)],1300,1000),([(.25,.30),(.28,.33)],560,500)],brod=[(.335,.05)],tr=('OWODFLGRASSMI','NCODFLGRAS','ORKODFLFLOORWAY06','NCODPAGREYROCKI01'),wo='OWODSEA_A0'),
 dict(n='Cztery Krainy',S=36000,k=5,op=R4,st=[(.5,.14),(.86,.5),(.5,.86),(.14,.5)],ore=[(.36,.17),(.83,.36),(.64,.83),(.17,.64),(.5,.35),(.65,.5),(.5,.65),(.35,.5)],cel=-1,
  jez=[(.5,.5,2700,1),(.21,.10,1300,1),(.67,.15,650,0),(.41,.27,600,0),(.60,.38,520,0),(.93,.06,900,1)],rz=[([(.5,.5),(.43,.43),(.37,.36),(.29,.30),(.25,.21),(.14,.16),(.06,.05),(-.03,-.03)],370)],
  gor=[([(.60,.25),(.66,.31)],1500,1400),([(.05,.27),(.10,.34)],1700,1400),([(.33,.02),(.37,.05)],1400,1100),([(.42,.38),(.45,.36)],620,560),([(.74,.21),(.77,.26)],1100,1000)],brod=[(.19,.185),(.40,.395)],tr=('OCODFLGRAS','OWODFLGRASSMI','OCODFLSAND','OWODWAMOUNTAINCLOSE'),wo='OWODSEA_A0')]
# mapy dla 5-8 graczy: uklad obrotowy, wszystko podane jako (promien, kat w obrotach) wzgledem pierwszej bazy
def RN(n): return lambda x,z:[(.5+(x-.5)*math.cos(a)-(z-.5)*math.sin(a),.5+(x-.5)*math.sin(a)+(z-.5)*math.cos(a)) for a in(2*math.pi*k/n for k in range(n))]
def B_(r,u): return .5+r*math.sin(2*math.pi*u),.5-r*math.cos(2*math.pi*u)
def krag(n,naz,S,rb,ore,tr,w,jez=(),gor=(),rog=(),**k):
    op=RN(n); f=lambda L:[B_(r,u/n) for r,u in L]
    return dict(n=naz,S=S,k=5,op=op,st=op(*B_(rb,0)),ore=[(.5,.5)]+[p for r,u in ore for p in op(*B_(r,u/n))],cel=0,jez=[(*B_(r,u/n),q,g) for r,u,q,g in jez],rz=[],gor=[(f(L),q,h) for L,q,h in gor],rog=list(rog),brod=[],tr=tr,wo=D[w]['wo'],w=w,**k)
ROG=[([(.02,.02),(.075,.05)],2300,1500),([(.02,.14),(.03,.18)],1100,900),([(.14,.02),(.18,.03)],1100,900)]
D+=[krag(5,'Pięć Szlaków',34000,.36,[(.335,.5)],('OCODFLGRAS','NCODFLGRASDA','OCODFLSAND','OWODWAMOUNTAINCLOSE'),0,jez=[(.205,.5,1150,1),(.425,.70,560,0),(.20,.12,480,0)],gor=[([(.455,.5),(.50,.5)],1500,1300),([(.245,.24),(.275,.29)],850,850),([(.125,.80),(.14,.72)],560,520)],rog=ROG),
 krag(6,'Sześć Wzgórz',36000,.365,[(.325,.5)],('NCODFLGRAS','OWODFLGRASSMI','OCODFLSAND','OWODWADARKSTONE'),2,jez=[(.44,.5,1000,1),(.255,.24,520,0)],gor=[([(.215,.5),(.245,.5)],1300,1300),([(.14,.0),(.155,.0)],700,650),([(.47,.27),(.50,.27)],900,900)],rog=ROG),
 krag(7,'Siedem Źródeł',40000,.375,[(.35,.5)],('NCODFLGRASDA','OCODFLGRAS','NCODPASTONEMUD','OWODWAMOUNTAINCLOSE'),1,jez=[(.225,.5,1250,1),(.45,.5,700,0),(.135,.0,560,0),(.285,.22,480,0)],gor=[([(.18,.14),(.20,.10)],720,700),([(.475,.70),(.50,.72)],900,900)],rog=ROG),
 krag(8,'Górnicza Dolina',44000,.385,[(.36,.5),(.19,.5)],('OWODFLGRASSMI','NCODFLGRAS','ORKODFLFLOORWAY06','NCODPAGREYROCKI01'),3,jez=[(.45,.5,900,1),(.25,.12,620,0)],gor=[([(.255,.5),(.29,.5)],1050,1200),([(.13,.0),(.145,.0)],720,700),([(.48,.27),(.50,.27)],900,900)],rog=ROG)]
GOT=len(D) # tyle map jest w modzie, dalsze to mapy gracza
# wlasne mapy z edytora: mapy/*.json, najwyzej 3; 'w' wskazuje mape, z ktorej pochodzi styl ziemi i wody
for _i,_c in enumerate(D): _c.setdefault('w',_i); _c['z']=_i
WLM=6 # tyle wlasnych map miesci sie w grze
for _p in sorted(glob.glob(os.environ['MAPY_GRACZA']+'/mapa*.json'))[:WLM] if os.environ.get('MAPY_GRACZA') else []: # tylko przy budowaniu map gracza (wlasne.py)
    _j=json.load(open(_p,encoding='utf-8'))
    if not _j.get('gotowa',1): continue # niedokonczona
    _w=_j['styl']; _f=lambda L:[(x/_j['S'],z/_j['S']) for x,z in L]
    D.append(dict(n=_j['nazwa'],S=_j['S'],k=5,op=lambda x,z:[(x,z)],st=_f(_j['bazy']),ore=_f(_j['ruda']),cel=0,jez=[],rz=[],gor=[],brod=[],tr=D[_w]['tr'],wo=D[_w]['wo'],w=_w,wl=_j,plik=_p,z=100+int(hashlib.md5(json.dumps(_j,sort_keys=True).encode()).hexdigest()[:6],16))) # z: ziarno z tresci mapy, zeby u kazdego gracza wyszla taka sama
def edt(M): # odleglosc (w komorkach) od najblizszej komorki spoza maski
    n=M.shape[0]; i=np.arange(n); f=np.where(M,1e6,0.); q=(i[:,None]-i[None])**2; a=np.min(f[:,None,:]+q[None],2); return np.sqrt(np.min(a.T[:,None,:]+q[None],2).T)
def gladko(A,n): return np.asarray(Image.fromarray(np.pad(A,1,mode='edge').astype(np.float32)).resize((n,n),Image.BICUBIC,box=(.5,.5,A.shape[1]+1.5,A.shape[0]+1.5)),float)
def st(v,a,b): t=np.clip((v-a)/(b-a),0,1); return t*t*(3-2*t)
def szum(n,S,cm,sd,okt=4):
    r=np.random.default_rng(sd); o=np.zeros((n,n)); w=0; a=1.
    for k in range(okt):
        q=max(2,int(S/cm*2**k)); o+=a*np.asarray(Image.fromarray(r.random((q+1,q+1)).astype(np.float32)).resize((n,n),Image.BICUBIC)); w+=a; a*=.5
    o/=w; return np.clip((o-.5)*1.9+.5,0,1)
def odl(X,Z,L): # odleglosc od lamanej
    if X.ndim==2 and len(L)>4 and X.size>4000: return odlw(X,Z,[L])
    return _odl(X,Z,L)
def odlw(X,Z,LL): # odleglosc od najblizszej z lamanych; siatka idzie kaflami i bierze tylko odcinki, ktore moga byc tam najblizsze
    o=np.empty(X.shape); a=np.concatenate([np.array(L[:-1],float) for L in LL]); e=np.concatenate([np.array(L[1:],float) for L in LL])-a; l=np.maximum((e*e).sum(1),1)
    for i in range(0,X.shape[0],32):
        for j in range(0,X.shape[1],32):
            x,z=X[i:i+32,j:j+32],Z[i:i+32,j:j+32]; x0,x1,z0,z1=x.min(),x.max(),z.min(),z.max(); cx,cz=(x0+x1)/2,(z0+z1)/2; r=math.hypot(x1-x0,z1-z0)/2
            t=np.clip(((cx-a[:,0])*e[:,0]+(cz-a[:,1])*e[:,1])/l,0,1); q=np.hypot(cx-a[:,0]-t*e[:,0],cz-a[:,1]-t*e[:,1]); k=np.where(q<=q.min()+2*r+1)[0]
            ax,az,dx,dz,w=(v[k][:,None,None] for v in(a[:,0],a[:,1],e[:,0],e[:,1],l)); t=np.clip(((x-ax)*dx+(z-az)*dz)/w,0,1); o[i:i+32,j:j+32]=np.hypot(x-ax-t*dx,z-az-t*dz).min(0)
    return o
def _odl(X,Z,L):
    b=np.full(X.shape,1e9)
    for (ax,az),(bx,bz) in zip(L[:-1],L[1:]):
        dx,dz=bx-ax,bz-az; t=np.clip(((X-ax)*dx+(Z-az)*dz)/max(dx*dx+dz*dz,1),0,1); b=np.minimum(b,np.hypot(X-ax-t*dx,Z-az-t*dz))
    return b
def zbuduj(m):
    c=D[m]; zi=c['z']; S=c['S']; n=S//Q+1; g=np.arange(n)*float(Q); X,Z=np.meshgrid(g,g); G=S//CELL; sn=lambda p:(p[0]*S,p[1]*S); sk=lambda p:((int(p[0]/CELL)+.5)*CELL,(int(p[1]/CELL)+.5)*CELL)
    ST=[sn(p) for p in c['st']]; np_=len(ST); O=[]
    for s in ST: # zrodlo przy kwaterze
        dx,dz=S/2-s[0],S/2-s[1]; l=math.hypot(dx,dz); dx/=l; dz/=l; O.append(sk((s[0]+dx*1700-dz*1500,s[1]+dz*1700+dx*1500)))
    O+=[sk(sn(p)) for p in c['ore']]
    wx=X+(szum(n,S,1700,zi*50+1)-.5)*900; wz=Z+(szum(n,S,1700,zi*50+2)-.5)*900
    wolne=np.full((n,n),1e9) # >0: poza strefami, ktore musza byc rowne
    for s in ST:
        wolne=np.minimum(wolne,np.hypot(X-s[0],Z-s[1])-2900); dx,dz=S/2-s[0],S/2-s[1]; l=math.hypot(dx,dz); dx/=l; dz/=l
        for a,b,r in((dz*3300+dx*400,-dx*3300+dz*400,1100),(-dx*900-dz*3200,-dz*900+dx*3200,1000)): wolne=np.minimum(wolne,np.hypot(X-s[0]-a,Z-s[1]-b)-r)
    for o in O: wolne=np.minimum(wolne,np.hypot(X-o[0],Z-o[1])-900)
    d=np.full((n,n),-1e9); gl=np.zeros((n,n)); jeziora=[]
    def wm(q,deep):
        nonlocal d,gl; gl=np.where(q>-300,np.maximum(gl,deep),gl); d=np.maximum(d,q)
    for x,z,r,deep in c['jez']:
        for p in dict.fromkeys((round(a,4),round(b,4)) for a,b in c['op'](x,z)): p=sn(p); wm(r-np.hypot(wx-p[0],wz-p[1]),deep); jeziora.append((p,r,deep))
    for L,w in c['rz']:
        for k in range(len(c['op'](0,0))): wm(w-odl(wx,wz,[sn(c['op'](*p)[k]) for p in L]),1)
    wl=c.get('wl'); gora=None
    if wl: # teren namalowany w edytorze: 0 lad, 1 plytka woda, 2 gleboka woda, 3 gora
        P_=np.array([int(q) for q in wl['teren']]).reshape(G,G); wo_=(P_==1)|(P_==2); fa=(szum(n,S,900,zi*50+3)-.5)*160
        d=(gladko(np.where(wo_,edt(wo_),-edt(~wo_)),n)*CELL)+fa; gb=gladko(np.where(P_==2,edt(P_==2),-edt(P_!=2)),n)*CELL+fa*.5; gl=np.ones((n,n)); d=np.where(gb>0,np.maximum(d,170+gb),np.minimum(d,245)); gora=gladko(np.where(P_==3,edt(P_==3),-edt(P_!=3)),n)*CELL
    d=np.minimum(d,wolne)
    dep=np.clip(d*.24,0,210); dep=np.where(gl>0,dep,np.minimum(dep,58)); dep=dep if gora is None else np.where(gb>-60,np.maximum(dep,np.where(wolne>300,np.clip(66+gb*.24,0,210),0)*(gb>0)),np.minimum(dep,56))
    for p in c['brod']:
        for q in c['op'](*p): q=sn(q); dep=np.minimum(dep,60+400*st(np.hypot(X-q[0],Z-q[1]),420,900))
    mt=np.zeros((n,n)); gr=1-np.abs(szum(n,S,1500,zi*50+5,5)*2-1); mx_=X+(szum(n,S,1300,zi*50+6)-.5)*900; mz=Z+(szum(n,S,1300,zi*50+7)-.5)*900
    for L,r,h in c['gor']:
        for k in range(len(c['op'](0,0))): q=1-odl(mx_,mz,[sn(c['op'](*p)[k]) for p in L])/r; mt=np.maximum(mt,h*st(q,0,.95)*(.55+.6*gr))
    for L,r,h in c.get('rog',()): # naroza poza kregiem baz
        for k in range(4): q=1-odl(mx_,mz,[sn(M4(*p)[k]) for p in L])/r; mt=np.maximum(mt,h*st(q,0,.95)*(.55+.6*gr))
    if gora is not None: mt=np.clip((gora+60)*1.15,0,1500)*(.6+.55*gr)*st(-d,40,300)*st(wolne,0,400)
    else: mt*=st(wolne,0,700)*st(-d,60,700)
    # drogi: najtansza trasa po komorkach; istniejaca droga jest tansza, wiec trasy sie lacza
    I=lambda A:A[CELL//Q//2::CELL//Q,CELL//Q//2::CELL//Q][:G,:G]
    kos=1+szum(G,S,2200,zi*50+9,3)*3.2+np.where(I(mt)>60,60,0)+np.where(I(dep)>35,3,0)+np.where(I(dep)>62,16,0); e=np.minimum(np.arange(G),G-1-np.arange(G)); kos+=np.where(np.minimum(e[:,None],e[None])<4,20,0)
    for o in O: ax,az=int(o[0]/CELL),int(o[1]/CELL); kos[az-1:az+2,ax-1:ax+2]+=25
    def trasa(a,b):
        s=(int(a[1]/CELL),int(a[0]/CELL)); t=(int(b[1]/CELL),int(b[0]/CELL)); K={s:0}; F={}; H=[(0,s)]
        while H:
            f,u=heapq.heappop(H)
            if u==t: break
            for i,j in((1,0),(-1,0),(0,1),(0,-1),(1,1),(1,-1),(-1,1),(-1,-1)):
                v=(u[0]+i,u[1]+j)
                if not(1<=v[0]<G-1 and 1<=v[1]<G-1): continue
                q=K[u]+kos[v]*(1.414 if i and j else 1)
                if q<K.get(v,1e18): K[v]=q; F[v]=u; heapq.heappush(H,(q+math.hypot(v[0]-t[0],v[1]-t[1]),v))
        p=[t]
        while p[-1]!=s: p.append(F[p[-1]])
        for u in p: kos[u]=min(kos[u],1.)*.55
        p=np.array([((j+.5)*CELL,(i+.5)*CELL) for i,j in p[::-1]],float)
        for _ in range(7): p[1:-1]=(p[:-2]+2*p[1:-1]+p[2:])/4
        return p
    dr=[]; mid=O[np_:]
    if wl:
        if wl['auto']: dr+=[(s,(S/2,S/2)) for s in ST]+[(min(ST,key=lambda s:math.dist(s,o)),o) for o in mid]
    elif c['cel']>=0: dr+=[(s,mid[c['cel']]) for s in ST]
    else: dr+=[(ST[i],ST[(i+1)%np_]) for i in range(np_)]
    for k,o in enumerate(mid):
        if k!=c['cel'] and not wl: dr+=[(ST[i],o) for i in sorted(range(np_),key=lambda i:math.dist(ST[i],o))[:1 if c['cel']<0 else 2]]
    T=[]
    for a,b in dr:
        p=trasa(a,b); q=(np.hypot(*(p-a).T)>1150)&(np.hypot(*(p-b).T)>(1150 if b in ST else 400)); T.append(p[q])
    if wl:
        for L in wl['drogi']:
            if len(L)<2: continue
            p=np.array(L,float)
            for _ in range(3): p=np.vstack([p[:1]]+[np.array([a*.75+b*.25,a*.25+b*.75]) for a,b in zip(p[:-1],p[1:])]+[p[-1:]])
            w=np.r_[0,np.cumsum(np.hypot(*np.diff(p,axis=0).T))]; t=np.arange(0,w[-1],200.); p=np.c_[np.interp(t,w,p[:,0]),np.interp(t,w,p[:,1])]
            q=np.min([np.hypot(*(p-s).T) for s in ST],0)>1150
            for o in O: q&=np.hypot(*(p-o).T)>400
            if q.sum()>2: T.append(p[q])
    rd=np.full((n,n),1e9)
    if any(len(p)>1 for p in T): rd=np.minimum(rd,odlw(X,Z,[p for p in T if len(p)>1]))
    mt*=st(rd,260,900)
    # mosty tam, gdzie droga trafia na glebie
    mo=[]; sam=lambda A,x,z:A[min(n-1,max(0,int(round(z/Q)))),min(n-1,max(0,int(round(x/Q))))]
    for p in T:
        t=np.linspace(0,len(p)-1,(len(p)-1)*8+1); x=np.interp(t,np.arange(len(p)),p[:,0]); z=np.interp(t,np.arange(len(p)),p[:,1]); w=np.array([sam(dep,a,b)>50 for a,b in zip(x,z)]); i=0
        while i<len(w):
            if not w[i]: i+=1; continue
            j=i
            while j<len(w) and w[max(0,j-1):j+12].any(): j+=1
            if any(sam(dep,x[k],z[k])>62 for k in range(i,min(j,len(w)))):
                a=np.array((x[max(0,i-6)],z[max(0,i-6)])); b=np.array((x[min(len(w)-1,j+4)],z[min(len(w)-1,j+4)]))
                if not any(odl(np.array([(a+b)[0]/2]),np.array([(a+b)[1]/2]),[tuple(u),tuple(v)])[0]<450 for u,v in mo): mo.append((a,b))
            i=j+1
    bu=(szum(n,S,3800,zi*50+11,3)-.5)*170+(szum(n,S,1100,zi*50+12,3)-.5)*60; bu*=st(wolne,0,1300)*st(-d,-50,1000)*(.45+.55*st(rd,150,900))
    ed=np.minimum(np.minimum(X,S-X),np.minimum(Z,S-Z)); Y=(bu+mt)*st(ed,0,700)-dep*st(ed,0,150)*1.15
    # klasy komorek: 0 lad, 1 plytka woda, 2 glebia, 3 gora, 4 most
    cx=(np.arange(G)+.5)*CELL; CX,CZ=np.meshgrid(cx,cx); K=np.zeros((G,G),int); K[I(dep)>24]=1; K[I(dep)>62]=2; K[I(mt)>95]=3
    for a,b in mo: K[(odl(CX,CZ,[tuple(a),tuple(b)])<290)&(K!=0)]=4
    ok=K%4<2; ok&=~((K==2)|(K==3)); ok[:1]=ok[-1:]=False; ok[:,:1]=ok[:,-1:]=False
    vis=np.zeros_like(ok); s=(int(ST[0][1]/CELL),int(ST[0][0]/CELL)); H=[s]; vis[s]=1
    while H:
        u=H.pop()
        for i,j in((1,0),(-1,0),(0,1),(0,-1)):
            v=(u[0]+i,u[1]+j)
            if 0<=v[0]<G and 0<=v[1]<G and ok[v] and not vis[v]: vis[v]=1; H.append(v)
    for q in ST+[(o[0]+400,o[1]) for o in O]: 
        if not vis[int(q[1]/CELL),int(q[0]/CELL)]: raise SystemExit('BLAD: na mapie "%s" baza albo ruda w punkcie %d, %d jest odcieta gorami lub woda'%(c['n'],q[0],q[1]))
    zam=ok&~vis; K[zam&(K==1)]=2; K[zam&(K==0)]=3
    # legowiska wodnych bestii: plycizna przy wodzie, daleko od kwater; rodzaj po kolei, po rowno dla kazdego
    leg=[]; op=len(c['op'](0,0)); ty=0; j=0
    lista=[]; 
    for x,z,r,deep in c['jez']:
        w=[sn(p) for p in dict.fromkeys((round(a,4),round(b,4)) for a,b in c['op'](x,z))]; pk=[]
        for p in w:
            q=(K==1)&vis&(np.hypot(CX-p[0],CZ-p[1])<r+500); 
            for s in ST: q&=np.hypot(CX-s[0],CZ-s[1])>4700
            if q.any(): i=np.argmin(np.where(q,np.hypot(CX-S/2,CZ-S/2)+np.hypot(CX-p[0],CZ-p[1])*.5,1e9)); pk.append((CX.flat[i],CZ.flat[i]))
        if len(pk)==len(w): leg+=[(a,b,(0,1,2)[ty%3] if deep else 2) for a,b in pk]; ty+=1
    if wl: # bestie wodne na plyciznach, z dala od baz i od siebie
        q=(K==1)&vis
        for s in ST: q&=np.hypot(CX-s[0],CZ-s[1])>4700
        while len(leg)<2*np_ and q.any(): i=np.argmin(np.where(q,np.hypot(CX-S/2,CZ-S/2),1e9)); leg.append((CX.flat[i],CZ.flat[i],len(leg)%3)); q&=np.hypot(CX-leg[-1][0],CZ-leg[-1][1])>3000
    # biomy: 1 orkowy, 2 bagienny, 3 lesny, 4 cmentarny, 5 obozowy; kazdy ma odbicia dla pozostalych graczy
    # orkowy i obozowy dostaja osade z palisada: rowny, suchy plac blisko drogi, brama patrzy na droge
    bio=[]; gz,gx=np.gradient(gladko(I(Y),G),CELL); dro=I(rd); zly=(K!=0)|(np.hypot(gx,gz)>.24)|(dro<260); zly[:1]=zly[-1:]=True; zly[:,:1]=zly[:,-1:]=True; pla=edt(~zly)*CELL; lad=edt(K==0)*CELL
    odS=np.min([np.hypot(CX-s[0],CZ-s[1]) for s in ST],0); odO=np.min([np.hypot(CX-o[0],CZ-o[1]) for o in O],0); odL=np.min([np.hypot(CX-q[0],CZ-q[1]) for q in leg],0) if leg else np.full((G,G),1e9)
    ID,DD,MT=I(rd),I(d),I(mt); kol=[5,1,4,2,3]; kol=kol[zi%2:2]+kol[:zi%2]+kol[2+zi%3:]+kol[2:2+zi%3]
    for runda in range(1 if S<30000 else 2):
        for t in kol:
            os_=t in(1,5) and not wl; r=1900. if t in(1,5) else 2100.+100*(zi%3)
            ok=(pla>1450)&(odS>5000)&(odO>2000)&(odL>2000) if os_ else (lad>500)&(odS>r+2300)&(np.minimum(np.minimum(CX,S-CX),np.minimum(CZ,S-CZ))>1300)
            for x,z,r2,t2,g_ in bio: ok&=np.hypot(CX-x,CZ-z)>(r+r2)*(.9 if S<30000 else 1.05)
            ce=np.abs(ID-1700)*.6 if os_ else np.abs(DD+500) if t==2 else -np.minimum(ID,2500) if t==3 else np.abs(ID-1300)-np.minimum(edt(K!=3)*-CELL,0)*.2
            ce=ce+szum(G,S,2500,zi*50+20+t+7*runda,2)*900; ob=c['op'](CX/S,CZ/S); w=ok.copy(); su=np.zeros((G,G)); pr=[]
            for x,z in ob:
                i=np.clip((z*S/CELL).astype(int),0,G-1); j=np.clip((x*S/CELL).astype(int),0,G-1); w&=ok[i,j]; su+=ce[i,j]
                for a,b in pr: q=np.hypot(x*S-a,z*S-b); w&=(q>2*r)|(q<250)
                pr.append((x*S,z*S))
            if not w.any(): continue
            k=np.argmin(np.where(w,su,1e18))
            for a,b in dict.fromkeys((int(a.flat[k]/CELL),int(b.flat[k]/CELL)) for a,b in pr):
                x,z=(a+.5)*CELL,(b+.5)*CELL; g_=-99.
                if any(math.hypot(x-q[0],z-q[1])<600 for q in bio): continue # odbicie w tym samym miejscu
                if os_: q=min((q for L in T for q in L),key=lambda q:math.dist(q,(x,z)),default=(S/2,S/2)); g_=math.atan2(q[0]-x,q[1]-z)
                bio.append((x,z,r,t,g_))
    return dict(c=c,m=m,S=S,n=n,G=G,ST=ST,O=O,T=T,mo=mo,Y=Y,K=K,leg=leg,bio=bio,dep=dep,mt=mt,rd=rd,d=d,wolne=wolne,bu=bu)
def wezly(Y,dep): # wezly siatki 400; dno pod woda nie moze wystawac nad tafle
    a=Y[::8,::8].round(); g=np.pad(dep,4,mode='edge'); m=np.max([g[4+i:4+i+Y.shape[0]:8,4+j:4+j+Y.shape[1]:8] for i in(-4,-2,0,2,4) for j in(-4,-2,0,2,4)],0)
    return np.where(m>38,np.minimum(a,-60),a)
def siatka4(Y,dep): # siatka swiata ma oczka 400; wezly co 200 leza dokladnie na jej trojkatach
    a=wezly(Y,dep); h=np.zeros((a.shape[0]*2-1,)*2); h[::2,::2]=a; h[::2,1::2]=(a[:,1:]+a[:,:-1])/2; h[1::2,::2]=(a[1:]+a[:-1])/2; h[1::2,1::2]=(a[1:,1:]+a[:-1,:-1])/2; return h.round().astype(int)
def naglowek(W):
    o=['// wygenerowane przez mapa.py: uklad map']; j=lambda v:','.join('%g'%round(x,1) for x in v)
    for w in W:
        m=w['m']; h=siatka4(w['Y'],w['dep'])
        o.append('static const short HT%d[]={%s};'%(m,','.join(map(str,h.ravel())))); s=''.join(map(str,w['K'].ravel())); o.append('static const char TK%d[]=%s;'%(m,'\n'.join('"%s"'%s[i:i+2000] for i in range(0,len(s),2000))))
        o.append('static const float KS%d[]={%s};static const float KO%d[]={%s};static const float KL%d[]={%s};'%(m,j(v for p in w['ST'] for v in p),m,j(v for p in w['O'] for v in p),m,j(v for p in w['leg'] for v in p) or '0'))
        r=[]; 
        for p in w['T']: r+=[len(p)]+[v for q in p for v in q]
        o.append('static const float KR%d[]={%s,0};'%(m,j(r)))
    wl=lambda w,k:(w['c'].get('wl') or {}).get(k,[])
    for w in W: o.append('static const float KG%d[]={%s};static const float KF%d[]={%s};'%(w['m'],j(v for p in wl(w,'drzewa') for v in p) or '0',w['m'],j(v for p in wl(w,'flagi') for v in p) or '0'))
    for w in W: o.append('static const float KBI%d[]={%s};'%(w['m'],','.join('%.5g'%v for p in w['bio'] for v in p) or '0'))
    f=lambda n,t:'static const %s*%s[16]={%s};'%(t,n,','.join('%s%d'%(n,w['m']) for w in W))
    o+=['// tabele maja 16 miejsc: za mapami z moda dopisuja sie mapy gracza (src/mapywl.h)']+[f('KBI','float'),f('HT','short'),f('TK','char'),f('KS','float'),f('KO','float'),f('KL','float'),f('KR','float'),f('KG','float'),f('KF','float')]
    o.append('static int NB_[16]={%s};'%j(len(w['bio']) for w in W))
    N=len(W); o.append('static const int GOT=%d;static int NMAP=%d;static int MS[16]={%s},MP[16]={%s},NO[16]={%s},NL_[16]={%s},NG_[16]={%s},NF_[16]={%s},MW[16]={%s};'%(N,N,j(w['S'] for w in W),j(len(w['ST']) for w in W),j(len(w['O']) for w in W),j(len(w['leg']) for w in W),j(len(wl(w,'drzewa')) for w in W),j(len(wl(w,'flagi')) for w in W),j(w['c']['w'] for w in W)))
    o.append('static const char*MN[16]={%s};'%','.join('"%s"'%w['c']['n'] for w in W)); open('src/teren.h','w',encoding='utf-8').write('\n'.join(o)+'\n')
def dane(W,LW,MO): # uklad map gracza dla gry, czyta go src/mapywl.h
    I=lambda *v:struct.pack('<%di'%len(v),*v); F=lambda v:(lambda v:I(len(v))+struct.pack('<%df'%len(v),*v))([float('%g'%round(float(x),1)) for x in v]); B=lambda b:I(len(b))+b; o=b'RTSMAPY2'+I(len(W))
    for w,l,q in zip(W,LW,MO):
        c=w['c']; g=lambda k:[v for p in c['wl'].get(k,[]) for v in p]; r=[]
        for p in w['T']: r+=[len(p)]+[v for a in p for v in a]
        o+=B(c['n'].encode()[:60])+B(open(c['plik'],'rb').read())+I(w['S'],len(w['ST']),len(w['O']),len(w['leg']),len(c['wl'].get('drzewa',[])),len(c['wl'].get('flagi',[])),c['w'])
        o+=B(siatka4(w['Y'],w['dep']).astype('<i2').tobytes())+B(''.join(map(str,w['K'].ravel())).encode())
        for v in([v for p in w['ST'] for v in p],[v for p in w['O'] for v in p],[v for p in w['leg'] for v in p],r+[0],g('drzewa'),g('flagi'),[v for p in l for v in p],[v for p in q for v in p],[v for p in w['bio'] for v in p]): o+=F(v)
    open('out/RTS_MAPY.DAT','wb').write(o)
def klucz(m,*pliki): # zmienia sie, gdy zmieni sie mapa albo skrypt, ktory ja liczy
    h=hashlib.md5(repr((m,json.dumps(D[m].get('wl'),sort_keys=True))).encode())
    for p in('mapa.py',)+pliki: h.update(open(os.path.join(os.path.dirname(os.path.abspath(__file__)),p),'rb').read())
    return h.hexdigest()
def gotowa(m): # uklad mapy z poprzedniego budowania, jesli nic sie nie zmienilo
    try:
        k,w=pickle.load(open('build/mapa%d.pkl'%m,'rb'))
        if k==klucz(m) and os.path.exists('build/mapa%d.npz'%m): w['c']=D[m]; return w
    except Exception: pass
def uklad(m): return gotowa(m) or zbuduj(m)
def rob(m):
    w=gotowa(m)
    if w: w['c']=None; return w
    w=zbuduj(m); w['c']=None; np.savez('build/mapa%d.npz'%m,**{k:w[k] for k in('Y','dep','mt','rd','d','bu')},bio=np.array(w['bio'],float).reshape(-1,5)); pickle.dump((klucz(m),w),open('build/mapa%d.pkl'%m,'wb')); return w
if __name__=='__main__' and 'wlasne' in sys.argv:
    with Pool(max(1,min(5,len(D)-GOT))) as p: p.map(rob,range(GOT,len(D)))
elif __name__=='__main__':
    with Pool(5) as p: W=p.map(rob,range(len(D))); [w.update(c=D[w['m']]) for w in W]
    naglowek(W); im=Image.new('RGB',(2400,1800)); d=ImageDraw.Draw(im)
    for w in W:
        Y=w['Y']; gz,gx=np.gradient(Y,Q); sh=np.clip(135+(gx+gz)*150,30,255); r=np.dstack([sh*.75,sh*.85,sh*.5]); s=np.clip(w['mt']/150,0,1)[...,None]; r=r*(1-s)+np.dstack([sh]*3)*s
        r[w['dep']>24]=(90,140,170); r[w['dep']>62]=(30,70,130); r[w['rd']<170]=(200,170,110); q=Image.fromarray(r.astype(np.uint8)[::-1]).resize((590,590)); e=ImageDraw.Draw(q); k=590/w['S']; f=lambda p:(p[0]*k,590-p[1]*k)
        for a,b in w['mo']: e.line([f(a),f(b)],fill=(255,60,0),width=5)
        for p in w['ST']: x,y=f(p); e.ellipse((x-9,y-9,x+9,y+9),fill=(255,0,0))
        for p in w['O']: x,y=f(p); e.ellipse((x-5,y-5,x+5,y+5),fill=(70,70,255))
        for x,z,t in w['leg']: x,y=f((x,z)); e.text((x-3,y-5),'TWK'[t],fill=(255,255,0))
        for x,z,r,t,g_ in w['bio']: x,y=f((x,z)); r*=k; e.ellipse((x-r,y-r,x+r,y+r),outline=[0,(255,60,0),(0,255,120),(20,120,0),(230,230,230),(255,190,0)][int(t)],width=3); e.text((x-10,y-5),' OBLCX'[int(t)]+('#' if g_>-9 else ''),fill=(255,255,255))
        im.paste(q,(w['m']%4*600,w['m']//4*600)); print(w['m'],'mosty',len(w['mo']),[int(math.dist(a,b)) for a,b in w['mo']],'drogi',len(w['T']),'legowiska',len(w['leg']),'klasy',np.bincount(w['K'].ravel()),'Y',int(Y.min()),int(Y.max()))
    im.save('out/a.png')
