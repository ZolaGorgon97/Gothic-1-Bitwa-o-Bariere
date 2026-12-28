# banery dowodcow: drzewce, plotna i znaki z Gothica 1, plotno w kolorze gracza
import gen,teren,numpy as np
from gen import *
from PIL import Image,ImageDraw,ImageFilter
import random
PAL='E04030 4080FF 30C848 F8D028 A050F0 FF8018 30D8D8 FFA0D0 F4F4F4 96582C E81898 1E7840 3038B8 B8F838'.split()
def paleta(): # te same kolory co PAL w src/gra/opcje.h (instalator ma caly kod zlaczony w src/plugin.cpp)
    import re,glob
    k=''.join(open(f,encoding='utf-8').read() for f in ['src/plugin.cpp']+sorted(glob.glob('src/gra/*.h')))
    assert re.findall(r'0xFF([0-9A-F]{6})',re.search(r'\bPAL\[\]\s*=\s*\{(.*?)\}',k,re.S)[1])==PAL,'inne kolory w grze'
    return [tuple(int(h[i:i+2],16) for i in(0,2,4)) for h in PAL]
# flagi: wlasny wzor lekko zniszczonego plotna i malowane znaki obozow, oddzialow i niczyich posterunkow
_mem={}
def symbol(f,w=256): # okragly znak obozu do ikon w menu
    import znaki_obozow; return znaki_obozow.kolo(f,w)
def _orkowy(): # rogata czaszka namalowana jak przez orka: grube, krzywe pociagniecia farby
    r=np.random.default_rng(9); n=1200; m=Image.new('L',(n,n)); d=ImageDraw.Draw(m)
    def maz(P,w0,w1,v=255): # pociagniecie pedzla: drzy i zmienia grubosc
        P=np.array(P,float); t=np.linspace(0,len(P)-1,90); X=np.interp(t,range(len(P)),P[:,0]); Y=np.interp(t,range(len(P)),P[:,1])
        for q in range(2): X[1:-1]=(X[:-2]+X[1:-1]*2+X[2:])/4; Y[1:-1]=(Y[:-2]+Y[1:-1]*2+Y[2:])/4
        W=np.linspace(w0,w1,90)*(1+.16*np.interp(t,np.linspace(0,len(P)-1,14),r.normal(size=14))); X+=5*np.interp(t,np.linspace(0,len(P)-1,18),r.normal(size=18)); Y+=5*np.interp(t,np.linspace(0,len(P)-1,18),r.normal(size=18))
        for x,y,w in zip(X,Y,W): d.ellipse((x-w/2,y-w/2,x+w/2,y+w/2),fill=v)
    maz([(430,470),(300,430),(170,340),(110,215)],92,30); maz([(765,465),(905,440),(1035,335),(1085,240)],88,26) # gorne rogi
    maz([(420,560),(270,580),(120,540)],80,26); maz([(775,570),(930,575),(1070,520)],84,24)
    maz([(440,650),(310,740),(215,850)],72,22); maz([(760,650),(880,725),(990,835)],70,24)
    d.polygon([(405,455),(520,405),(690,412),(800,460),(790,640),(716,730),(690,935),(600,965),(505,925),(480,735),(412,650)],fill=255) # czaszka
    maz([(420,470),(600,415),(780,470)],70,64); maz([(505,740),(520,930)],44,40); maz([(695,740),(680,930)],42,44)
    d.polygon([(455,560),(560,600),(545,680),(470,655)],fill=0); d.polygon([(745,550),(640,602),(652,684),(738,648)],fill=0) # oczodoly
    maz([(585,760),(577,820)],24,18,0); maz([(622,755),(628,822)],22,18,0); maz([(560,985),(558,895)],20,16,0); maz([(628,985),(630,900)],20,16,0) # nos i zeby
    maz([(612,425),(588,490),(622,535),(600,590)],15,7,0); maz([(600,500),(560,530)],10,5,0) # pekniecie na czole
    maz([(735,440),(705,485),(722,520)],11,5,0); maz([(520,690),(545,725)],12,6,0); maz([(690,690),(668,722)],12,6,0) # rysy i policzki
    for P in(((355,425),(330,480)),((285,385),(250,440)),((215,325),(180,375)),((850,425),(872,480)),((925,380),(958,430)),((990,320),(1030,362)),((330,545),(322,605)),((240,540),(222,592)),((865,548),(872,606)),((955,540),(972,585)),((352,680),(388,722)),((850,672),(815,716))): maz(P,8,5,0) # naciecia na rogach
    for x,h_ in((522,60),(592,78),(662,74)): maz([(x,975),(x+4,975-h_)],15,9,0) # wyrazniejsze zeby
    maz([(500,868),(600,884),(695,866)],11,9,0)
    q=np.asarray(m.filter(ImageFilter.GaussianBlur(4))).astype(float); g=np.asarray(Image.fromarray((r.random((9,150))*255).astype(np.uint8)).resize((n,n),Image.BICUBIC)).astype(float)/255 # smugi suchego pedzla
    al=np.clip((q-118)/20,0,1)*np.where((g>.86)&(q<252),.0,1); t=np.array((226,208,170))*(.80+.28*g)[...,None]
    return _utnij(Image.fromarray(np.dstack([t,al*255]).clip(0,255).astype(np.uint8),'RGBA'))
def _znak(f):
    if f<3: import znaki_obozow; return znaki_obozow.znak(f)
    if f==3: return _orkowy()
    if f==4: return _neutralny()
def _utnij(z): return z.crop(z.getchannel('A').point(lambda v:255*(v>90)).getbbox())
class _Rys: # reczny rysunek znaku na plotnie 1000x1000: a to farba, t to ciemny tusz
    def __init__(o,seed,ork=0): o.r=np.random.default_rng(seed); o.ork=ork; o.a=Image.new('L',(1000,1000)); o.t=Image.new('L',(1000,1000))
    def pol(o,P,tusz=0):
        Q=[]; d=7 if o.ork else 3 # krawedz lekko drzy
        for (x,y),(X,Y) in zip(P,P[1:]+P[:1]):
            n=max(2,int(np.hypot(X-x,Y-y)/45)); Q+=[(x+(X-x)*i/n+o.r.normal()*d,y+(Y-y)*i/n+o.r.normal()*d) for i in range(n)]
        ImageDraw.Draw(o.t if tusz else o.a).polygon(Q,fill=255)
    def maz(o,P,w0,w1,tusz=0): # pociagniecie pedzla
        P=np.array(P,float); N=140; t=np.linspace(0,len(P)-1,N); X=np.interp(t,range(len(P)),P[:,0]); Y=np.interp(t,range(len(P)),P[:,1]); r=o.r; k=1 if o.ork else .4
        for q in range(14 if len(P)>2 else 0): X[1:-1]=(X[:-2]+X[1:-1]*2+X[2:])/4; Y[1:-1]=(Y[:-2]+Y[1:-1]*2+Y[2:])/4
        W=np.linspace(w0,w1,N)*(1+.14*k*np.interp(t,np.linspace(0,len(P)-1,12),r.normal(size=12))); X=X+5*k*np.interp(t,np.linspace(0,len(P)-1,14),r.normal(size=14)); d=ImageDraw.Draw(o.t if tusz else o.a)
        for x,y,w in zip(X,Y,W): d.ellipse((x-w/2,y-w/2,x+w/2,y+w/2),fill=255)
    def kresk(o,P,co=34,g=13,kat=(1,-.75)): # kreskowanie cienia, jak na zamku i krysztalach
        m=Image.new('L',(1000,1000)); ImageDraw.Draw(m).polygon(P,fill=255); q=Image.new('L',(1000,1000)); d=ImageDraw.Draw(q)
        for b in range(-1000,2000,co):
            b+=o.r.normal()*4; x0,x1=0,1000; d.line((x0,b,x1,b+1000*kat[1]/kat[0]),fill=255,width=max(4,round(g*o.r.uniform(.7,1.3))))
        o.t.paste(255,(0,0),Image.fromarray(np.minimum(np.asarray(m),np.asarray(q))))
    def obr(o,kat,lustro=0,os=(500,560)):
        n=_Rys(1,o.ork); f=lambda i:i.rotate(kat,Image.BICUBIC,center=os); n.a,n.t=f(o.a),f(o.t)
        if lustro: n.a,n.t=n.a.transpose(Image.FLIP_LEFT_RIGHT),n.t.transpose(Image.FLIP_LEFT_RIGHT)
        return n
def _maluj(C,kol=None,obw=31): # sklada czesci (kolejna przykrywa poprzednia ciemna obwodka) i kladzie farbe
    A=np.zeros((1000,1000)); T=np.zeros((1000,1000)); ork=C[0].ork
    for c in C:
        a=np.asarray(c.a).astype(float)/255; R=np.asarray(c.a.filter(ImageFilter.MaxFilter(obw))).astype(float)/255; T=np.maximum(T,R*(A>.5)); T=T*(1-a)+a*np.asarray(c.t).astype(float)/255; A=np.maximum(A,a)
    r=np.random.default_rng(5); sz=lambda nx,ny:np.asarray(Image.fromarray((r.random((ny,nx))*255).astype(np.uint8)).resize((1000,1000),Image.BICUBIC)).astype(float)/255
    g=sz(130,8) if ork else sz(70,70)*.6+sz(9,9)*.4; k=np.array(kol or ((226,208,170) if ork else (222,190,150)),float)*(.80+.30*g)[...,None]; T=T[...,None]
    return _utnij(Image.fromarray(np.dstack([k*(1-T)+np.array((26,18,13))*T,A*255]).clip(0,255).astype(np.uint8),'RGBA').filter(ImageFilter.GaussianBlur(1.5)))
def _miecz(w,seed): # w: polowa szerokosci klingi
    o=_Rys(seed); o.pol([(500,20),(500+w,120),(500+w*.92,690),(500-w*.92,690),(500-w,120)]); o.pol([(500-w*2.9,672),(500+w*2.9,672),(500+w*2.6,740),(500-w*2.6,740)]); o.pol([(500-w*.62,740),(500+w*.62,740),(500+w*.55,900),(500-w*.55,900)]); o.maz([(498,925),(502,925)],min(w*2,104),min(w*2,104))
    o.maz([(500,130),(500,650)],11,13,1); o.kresk([(508,110),(500+w,125),(500+w,672),(508,672)],40); o.maz([(500-w*2.7,745),(500+w*2.7,743)],10,10,1)
    for y in(775,815,855): o.maz([(500-w*.6,y+14),(500+w*.6,y-10)],12,12,1)
    return o
def _topor(seed): # topor magnata: jedno szerokie ostrze
    o=_Rys(seed); o.pol([(468,120),(532,120),(530,985),(470,985)]); o.pol([(520,150),(640,125),(760,30),(815,190),(800,350),(720,480),(630,335),(520,310)]); o.pol([(480,175),(400,190),(345,235),(400,285),(480,290)])
    o.kresk([(520,240),(815,240),(720,480),(630,335),(520,310)],38); o.maz([(742,75),(778,200),(765,340),(715,440)],12,10,1); o.maz([(534,140),(534,325)],12,12,1); o.maz([(466,170),(466,300)],12,12,1)
    for y in(560,620,680,800,860,920): o.maz([(468,y+22),(532,y-10)],13,13,1)
    return o
def _reczny(j): # znaki oddzialow w stylu flag obozow; motywy te same co bron i runy z gry
    if j==0: a=_miecz(48,3); return _maluj([a.obr(-36),a.obr(-36,1)])
    if j==3: return _maluj([_miecz(76,4)])
    if j==4: a=_topor(6); return _maluj([a.obr(-30),a.obr(-30,1)])
    if j==1: # luk i strzala
        o=_Rys(7); o.maz([(300,40),(420,95),(560,270),(600,500),(560,730),(420,905),(300,960)],38,38); o.maz([(520,220),(600,500),(520,780)],58,58); o.maz([(310,55),(310,945)],20,20); o.pol([(565,430),(640,430),(640,570),(565,570)])
        for y in(455,500,545): o.maz([(570,y+14),(640,y-12)],12,12,1)
        o.kresk([(560,200),(640,240),(640,420),(580,420)],36); o.kresk([(560,790),(640,750),(640,580),(580,580)],36)
        b=_Rys(8); b.pol([(478,170),(522,170),(520,900),(480,900)]); b.pol([(500,0),(585,200),(500,165),(415,200)]); b.kresk([(500,0),(585,200),(500,165)],30)
        for z_ in(-1,1): b.pol([(500+z_*15,770),(500+z_*85,840),(500+z_*85,985),(500+z_*15,915)]); b.maz([(500+z_*22,825),(500+z_*80,885)],11,11,1); b.maz([(500+z_*22,875),(500+z_*80,935)],11,11,1)
        return _maluj([o.obr(38,0,(500,500)),b.obr(-40,0,(500,500))])
    if j==2: # kusza
        o=_Rys(9); o.pol([(455,60),(545,60),(550,600),(585,690),(570,985),(430,985),(415,690),(450,600)]); o.maz([(500,300),(500,560)],16,14,1); o.kresk([(508,600),(585,690),(570,985),(508,985)],40); o.maz([(430,650),(570,640)],12,12,1)
        l=_Rys(10); l.maz([(60,330),(190,205),(340,150),(500,135),(660,150),(810,205),(940,330)],50,50); l.maz([(300,160),(500,135),(700,160)],82,82); l.maz([(75,335),(500,360),(925,335)],20,20); l.kresk([(560,80),(940,200),(940,380),(780,240),(560,200)],36)
        for x in(330,385,615,670): l.maz([(x-12,115),(x+12,200)],12,12,1)
        return _maluj([l,o])
    if j==5: # dlon z runy maga
        b=_Rys(12); b.pol([(330,560),(680,560),(695,740),(625,890),(410,890),(325,740)])
        for x,y in((365,250),(455,170),(550,175),(645,255)): b.maz([(x*.86+76,600),(x,y)],80,68)
        b.maz([(380,820),(235,690),(170,545)],92,62); b.kresk([(530,540),(720,540),(700,745),(630,900),(470,900)],42)
        for x in(418,508,598): b.maz([(x,330),(x*.9+52,585)],11,11,1)
        b.maz([(400,690),(520,660),(640,700)],11,11,1)
        for P_ in([(230,370),(140,260)],[(330,150),(280,30)],[(505,85),(505,-10)],[(690,150),(745,35)],[(770,330),(880,235)],[(790,520),(920,480)]): b.maz(P_,42,16) # blask magii
        return _maluj([b])
    if j==6: # szerokie orkowe ostrze z dwoma kolcami
        o=_Rys(13,1); o.pol([(425,700),(395,420),(330,210),(350,20),(455,190),(545,200),(650,30),(668,220),(605,430),(575,700)]); o.maz([(500,690),(496,960)],84,78); o.maz([(400,715),(600,705)],60,56); o.maz([(505,280),(490,440),(508,630)],20,12,1)
        for y in(800,865,925): o.maz([(455,y+12),(545,y-14)],15,13,1)
        o.maz([(420,470),(462,440)],15,10,1); o.maz([(590,340),(548,372)],15,10,1); return _maluj([o.obr(-34),o.obr(-34,1)])
    def top(seed): # orkowy topor
        o=_Rys(seed,1); o.maz([(520,60),(508,500),(515,965)],84,78); o.pol([(500,120),(330,150),(215,60),(150,230),(170,420),(265,560),(345,400),(500,370)]); o.maz([(540,215),(650,190),(760,110)],92,26)
        o.maz([(238,150),(215,270),(262,440)],17,11,1); o.maz([(462,130),(466,365)],18,14,1); o.maz([(345,245),(300,285),(330,330)],15,9,1)
        for y in(560,640,790,860): o.maz([(470,y+18),(556,y-14)],17,14,1)
        return o
    if j==7: return _maluj([top(14)])
    if j==8: a=top(15); return _maluj([a.obr(32),a.obr(32,1)])
    o=_Rys(16,1); o.maz([(505,300),(490,620),(508,985)],62,56); o.pol([(500,10),(590,95),(575,215),(500,280),(420,210),(408,95)]) # laska szamana: kamien, czaszkowe rogi, piora
    o.maz([(455,285),(350,260),(290,150)],50,24); o.maz([(550,285),(655,255),(710,145)],50,24)
    for P_ in([(480,400),(350,500),(270,690)],[(525,400),(650,490),(735,670)]): o.maz(P_,34,96)
    for P_ in([(420,455),(330,560),(285,680)],[(585,450),(670,550),(718,660)]): o.maz(P_,13,11,1)
    for P_ in([(340,600),(290,585)],[(360,560),(395,600)],[(665,590),(715,570)],[(640,545),(610,590)],[(500,50),(470,130),(505,235)],[(468,430),(535,410)],[(468,720),(532,700)],[(468,780),(532,760)]): o.maz(P_,14,11,1)
    return _maluj([o])
def _neutralny(): # dawny znak orkow namalowany od nowa ta sama reka co orkowa czaszka
    o=_Rys(21,1); o.maz([(150,20),(215,190),(360,275),(500,292),(640,275),(790,185),(855,25)],58,54); o.maz([(330,262),(500,290),(670,262)],96,92)
    o.pol([(270,345),(425,330),(470,520),(500,690),(530,520),(575,330),(735,345),(655,640),(585,930),(500,990),(415,930),(345,640)]); o.maz([(498,425),(502,425)],165,165)
    for P_ in([(350,455),(190,395),(25,440)],[(385,620),(205,610),(40,740)],[(430,770),(290,810),(150,960)],[(650,455),(815,395),(980,430)],[(620,615),(795,612),(965,745)],[(575,770),(715,810),(855,950)]): o.maz(P_,104,46)
    o.maz([(415,425),(500,368),(585,425),(500,482),(415,425)],17,17,1); o.maz([(498,425),(502,425)],50,50,1) # oko
    for P_ in([(372,390),(405,580),(462,800)],[(634,390),(597,580),(540,800)],[(300,210),(330,300)],[(455,240),(445,335)],[(560,240),(572,335)],[(690,205),(668,298)],[(205,358),(185,440)],[(808,358),(824,440)],[(215,560),(196,655)],[(795,565),(815,655)],[(300,770),(325,835)],[(712,770),(690,835)],[(470,870),(530,850)],[(474,925),(526,908)]): o.maz(P_,17,11,1)
    return _maluj([o])
def na_panel(f,w=256): # sam znak obozu na dol panelu, bez kolka; ciemna obwodka oddziela go od tla
    z=_znak(f); m=min((w-20)/z.width,(w-20)/z.height); z=z.resize((round(z.width*m),round(z.height*m)),Image.LANCZOS); a=Image.new('L',(w,w)); p=((w-z.width)//2,(w-z.height)//2); a.paste(z.getchannel('A'),p)
    c=a.filter(ImageFilter.MaxFilter(9)).filter(ImageFilter.GaussianBlur(3)); q=Image.new('RGBA',(w,w),(14,9,7,255)); q.putalpha(c); q.alpha_composite(z,p); return q
def _znakj(j):
    if ('z',j) not in _mem: _mem['z',j]=_reczny(j)
    return _mem['z',j].copy()
def wlasne(c,W=128,H=256,s=4): # wlasny wzor lekko zniszczonej flagi (na zyczenie uzytkownika): tkane plotno, faldy, przetarcia, szew, postrzepiony dol
    r=np.random.default_rng(11); w,h=W*s,H*s; y,x=np.mgrid[0:h,0:w].astype(float); u,v=x/w,y/h
    def szum(nx,ny): return np.asarray(Image.fromarray((r.random((ny,nx))*255).astype(np.uint8)).resize((w,h),Image.BICUBIC)).astype(float)/255
    duzy=szum(5,8)*.6+szum(11,22)*.4; maly=szum(40,80)*.6+szum(90,180)*.4; nic=szum(w//3,40)*.5+szum(40,h//3)*.5
    lx=u+.012*np.sin(v*9+1)+.006*np.sin(v*23) # brzegi lekko faluja
    fald=1+.16*np.sin(u*17+v*2.2+duzy*2)*(.35+.65*v)+.07*np.sin(u*39+v*4); k=(.62+.5*maly*.5+.3*nic)*fald*(.9+.28*duzy)
    c=np.array(c,float); t=c[None,None]*k[...,None]
    pas=((lx<.115)|(lx>.885)|(v<.055)); t=np.where(pas[...,None],t*.45+np.array((26,18,12)),t) # ciemniejsza obszywka
    for a in(.13,.87): # jasny szew wzdluz obszywki
        m=np.exp(-((lx-a)/.0085)**2)*((np.sin(v*230)>-.35)); t=t*(1-m[...,None]*.85)+np.array((206,188,150))*(m*fald*.85)[...,None]
    m=np.exp(-((v-.07)/.0045)**2)*(np.sin(u*110)>-.35)*(lx>.13)*(lx<.87); t=t*(1-m[...,None]*.85)+np.array((206,188,150))*(m*.85)[...,None]
    zb=np.clip((szum(7,12)-.62)*3.2,0,1)*(.4+.6*v); g=t.mean(2,keepdims=True); t=t*(1-zb[...,None]*.45)+(g*.7+38)*zb[...,None]*.45 # wyblakle miejsca
    br=np.clip((v-.72)/.28,0,1)**1.4*(.5+.7*duzy); t*=(1-.5*br)[...,None] # brud ku dolowi
    X=np.arange(w)/w; kr=np.interp(X,np.linspace(0,1,24),r.random(24)); dol=.865+.07*np.sin(X*6.283*2.5+.8)*.8+.085*(kr-.5)+.018*np.interp(X,np.linspace(0,1,90),r.random(90))
    al=v<dol[None,:]; al&=(lx>.03+.012*szum(3,60))&(lx<.97-.012*szum(3,60)) # poszarpany dol i boki
    for a,b,q in((.30,.17,.0),(.71,.24,.0),(.52,.13,.0)): al&=~(np.abs(u-a-.012*np.sin(v*60))<.017*np.clip((v-(1-b))/b*2.6,0,1)) # rozdarcia od dolu
    for a,b,rx,ry in((.24,.62,.022,.02),(.79,.70,.03,.013),(.70,.585,.012,.012)): al&=((u-a)/rx)**2+((v-b)/ry)**2+(maly-.5)*2.2>1 # dziury
    A=Image.fromarray((al*255).astype(np.uint8)); wew=np.asarray(A.filter(ImageFilter.GaussianBlur(2.4*w/128))).astype(float)/255; t*=np.clip((wew-.42)*2.2,.35,1)[...,None] # ciemne, przetarte krawedzie
    im=Image.fromarray(t.clip(0,255).astype(np.uint8)).resize((W,H),Image.LANCZOS); return im,A.resize((W,H),Image.LANCZOS).point(lambda z:255 if z>118 else 0)
def plotno(f,k=None,j=None): # znak miesci sie wewnatrz szwu; j: znak oddzialu zamiast znaku frakcji
    K=(f,k,j)
    if K in _mem: return _mem[K].copy()
    if k and j is not None: k=tuple(round(v*.8) for v in k) # barwy graczy tak glebokie jak na flagach obozow
    c=k or [(176,22,26),(44,92,176),(58,120,46),(122,80,46),(150,146,136)][f]
    S=2 if j is None else 1 # flagi obozow w wiekszej rozdzielczosci: widac szczegoly znakow
    if ('p',c,S) not in _mem: _mem['p',c,S]=wlasne(c,128*S,256*S,4//S)
    im,al=(q.copy() for q in _mem['p',c,S])
    if 1:
        z=_znak(f) if j is None else _znakj(j); w=(86 if j is None and f<3 else 80 if j is None else 78)*S; h=round(z.height*w/z.width); g=128*S
        if h>g: w,h=round(w*g/h),g
        z=z.resize((w,h),Image.LANCZOS); y=(102 if f==0 and j is None else 96)*S-h//2; m=Image.new('L',im.size); m.paste(z.getchannel('A'),(64*S-w//2,y)); k=ImageFilter.MaxFilter(4*S+1)
        cien=m.filter(k).filter(ImageFilter.GaussianBlur(1.2*S)); im.paste((18,10,8),(0,0),cien); im.paste(z.convert('RGB'),(64*S-w//2,y),z.getchannel('A')); al.paste(255,(0,0),m.filter(k).point(lambda v:255*(v>90)))
    im=im.convert('RGBA'); im.putalpha(al); _mem[K]=im; return im.copy()
if __name__=='__main__':
    for f in range(3): teren.zapisz(na_panel(f),'RTS_ZNK%d'%f)
    im=Image.new('RGB',(4*140,260),(70,80,60))
    PL=paleta(); im=Image.new('RGB',(len(PL)*70,10*134),(70,80,60))
    for f,nk in [(f,-1) for f in range(4)]+[(j,nk) for j in range(10) for nk in range(len(PL))]:
        n='RTS_BAN%d'%f if nk<0 else 'RTS_BJ%dK%d'%(f,nk); t=plotno(f) if nk<0 else plotno(0,PL[nk],f); teren.zapisz(t,n)
        if nk>=0: q=t.resize((64,128)); im.paste(q,(nk*70+3,f*134+3),q)
        b=M(); H=70 if nk>=0 else 0; b.frus(WD,0,0,-28,5,4,430+H,6) # sztandar oddzialu ponad glowa dowodcy: widac caly postrzepiony dol
        # poprzeczka i plotno widoczne z obu stron, lekko wygiete
        for y0,y1,z0,z1 in((400+H,409+H,-33,-23),): 
            p=[(-52,y0,z0),(52,y0,z0),(52,y1,z0),(-52,y1,z0)]; q=[(52,y0,z1),(-52,y0,z1),(-52,y1,z1),(52,y1,z1)]; b.quad(WD,*p); b.quad(WD,*q); b.quad(WD,p[3],p[2],q[3],q[2]); b.quad(WD,q[1],q[0],p[1],p[0])
        N=4
        for k in range(N):
            h=lambda i:402+H-i*190/N; w=lambda i:-36-7*np.sin(i/N*3.1); u0,u1=1-k/N,1-(k+1)/N
            A,B,C,D=(-48,h(k+1),w(k+1)),(48,h(k+1),w(k+1)),(48,h(k),w(k)),(-48,h(k),w(k))
            uv=[(0,u1),(1,u1),(1,u0),(0,u0)]
            pl=lambda p,u:(b.tri(n,(p[0],p[1],p[2]),(u[0],u[1],u[2])),b.tri(n,(p[0],p[2],p[3]),(u[0],u[2],u[3]))); pl((A,B,C,D),[(0,u1),(1,u1),(1,u0),(0,u0)]); pl((B,A,D,C),[(1,u1),(0,u1),(0,u0),(1,u0)])
        b.write(n)
    im.save('out/a.png')
