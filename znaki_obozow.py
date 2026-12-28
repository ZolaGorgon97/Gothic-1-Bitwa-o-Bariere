# Znaki trzech obozow narysowane wedlug renderow z Gothica:
# gora zamku Starego Obozu z wieza o czterech iglicach, kopiec magicznej rudy (NC_OREHEAP), bagienne ziele (ITMI_PLANTS_SWAMPHERB_01)
import math,numpy as np
from PIL import Image,ImageDraw,ImageFilter
KOL=((222,190,150),(192,232,250),(214,198,150))
def _krz(P,n=60): # gladka krzywa Beziera przez punkty kontrolne
    P=np.array(P,float); t=np.linspace(0,1,n)[:,None]; m=len(P)-1; return sum(math.comb(m,i)*(1-t)**(m-i)*t**i*P[i] for i in range(m+1))
def _dach(R,seed,L,rz,kol): # dach z dachowkami: L = lewy dol, lewa gora, prawa gora, prawy dol
    d=R(seed); d.pol(L); a,b,c,e=[np.array(q,float) for q in L]
    for k in range(1,rz):
        t=k/rz; p,q=b+(a-b)*t,c+(e-c)*t; d.maz([tuple(p),tuple(q)],7,7,1)
    for k in range(rz):
        for i in range(kol):
            u=(i+.5*(k%2)+.3)/kol; t0,t1=k/rz,(k+1)/rz; p=(b+(a-b)*t0)*(1-u)+(c+(e-c)*t0)*u; q=(b+(a-b)*t1)*(1-u)+(c+(e-c)*t1)*u; d.maz([tuple(p),tuple(q)],6,6,1)
    return d
def _cegly(o,x0,x1,y0,y1,ile): # pojedyncze kamienie w murze
    for _ in range(ile): x,y=o.r.uniform(x0,x1-34),o.r.uniform(y0,y1); o.maz([(x,y),(x+30,y),(x+30,y+13)],6,6,1)
def _okno(o,x,y,w,h): o.pol([(x-w/2,y+h),(x-w/2,y+h*.3),(x,y),(x+w/2,y+h*.3),(x+w/2,y+h)],1)
def _chata(R,seed,x,y,s): # chata Zewnetrznego Pierscienia: stromy dach z desek
    q=R(seed); q.pol([(x-58*s,y),(x-58*s,y+62*s),(x+58*s,y+62*s),(x+58*s,y)]); q.pol([(x-16*s,y+62*s),(x-16*s,y+16*s),(x+16*s,y+16*s),(x+16*s,y+62*s)],1)
    d=R(seed+1); d.pol([(x-84*s,y+14*s),(x-6*s,y-76*s),(x+10*s,y-74*s),(x+84*s,y+14*s)])
    for k in(-54,-32,-11,11,32,54): d.maz([(x+k*.25*s,y-62*s),(x+k*1.15*s,y+8*s)],6,6,1)
    return [q,d]
def zamek(R): # caly Stary Oboz: zamek z wieza, chaty pod murem zamku, palisada z brama
    C=[]; tx=345
    for i,(x,h) in enumerate(((tx-72,40),(tx+72,34),(tx-28,14),(tx+28,8))): s=R(300+i); s.pol([(x-17,190),(x,h),(x+17,190)]); s.kresk([(x,h),(x+17,190),(x+2,190)],22,7); s.maz([(x-12,150),(x+12,150)],6,6,1); C.append(s)
    w=R(310); w.pol([(tx-92,180),(tx+92,180),(tx+84,236),(tx+74,244),(tx+80,352),(tx+68,362),(tx+68,620),(tx-68,620),(tx-68,362),(tx-80,352),(tx-74,244),(tx-84,236)])
    for y,a in((236,84),(249,76),(350,80),(363,70)): w.maz([(tx-a,y),(tx+a,y)],8,8,1)
    for x in(-55,-18,18,55): w.maz([(tx+x,188),(tx+x,230)],7,7,1)
    w.kresk([(tx+22,255),(tx+74,255),(tx+78,345),(tx+22,345)],20,7); w.kresk([(tx+20,370),(tx+68,370),(tx+68,620),(tx+20,620)],20,7); _okno(w,tx-20,270,26,56); _okno(w,tx-22,395,24,50); _cegly(w,tx-64,tx+20,455,560,5); _cegly(w,tx-70,tx-30,262,340,2); C.append(w)
    ru=R(312); ru.pol([(815,640),(815,360),(832,345),(836,300),(858,312),(862,262),(884,280),(890,350),(906,365),(906,640)]); _okno(ru,860,395,22,48); _cegly(ru,818,904,330,520,7); ru.kresk([(872,300),(906,365),(906,640),(872,640)],22,7); C.append(ru) # zburzona wieza
    a=R(314); a.pol([(395,430),(395,660),(840,660),(840,430)]); a.kresk([(700,430),(840,430),(840,660),(700,660)],24,7); _cegly(a,430,690,450,600,8)
    for x in(470,545,620,695,775): _okno(a,x,470,24,52)
    C+=[a,_dach(R,316,[(372,448),(430,318),(770,318),(862,448)],5,13)]
    k=R(318); k.pol([(630,250),(662,250),(662,330),(630,330)]); k.maz([(630,268),(662,268)],6,6,1); C.append(k) # komin
    b=R(320); b.pol([(150,500),(150,680),(300,680),(300,500)]); _okno(b,195,530,24,48); _okno(b,252,530,24,48); _cegly(b,155,290,600,650,3); C+=[b,_dach(R,322,[(126,512),(168,408),(276,408),(318,512)],4,6)]
    c=R(324); c.pol([(505,540),(505,690),(665,690),(665,540)]); _okno(c,585,560,30,56); c.maz([(585,560),(585,616)],5,5,0); C+=[c,_dach(R,326,[(480,552),(560,452),(610,452),(690,552)],4,7)]
    m=R(330); L=[(112,770),(112,628)]; x=112 # mur zamku z blankami
    while x<900: L+=[(x,612),(x+24,612),(x+24,632),(x+44,632)]; x+=44
    m.pol(L+[(912,770)]); _cegly(m,120,880,645,700,18); C.append(m)
    for i,(x,y,s) in enumerate(((120,742,.95),(262,728,.9),(745,728,.9),(888,742,.95),(395,748,.98),(618,748,.98))): C+=_chata(R,340+i*3,x,y,s)
    for i in range(27): # palisada z zaostrzonych pni; na bokach wyzej, jak krag widziany z gory
        x=22+i*36.8
        if 425<x<575: continue
        u=(x-500)/500; y=842-70*u*u; o=R(370+i); o.pol([(x-17,985-95*u*u),(x-17,y+24),(x,y-6),(x+17,y+24),(x+17,985-95*u*u)]); o.maz([(x+7,y+34),(x+7,965-95*u*u)],6,6,1); o.maz([(x-15,y+52),(x+15,y+52)],7,7,1); o.maz([(x-15,y+104),(x+15,y+104)],7,7,1); C.append(o)
    g=R(400); g.pol([(440,840),(560,840),(560,990),(440,990)]); g.pol([(458,990),(458,868),(542,868),(542,990)],1); C.append(g)
    kl=R(401); kl.pol([(462,862),(538,862),(530,922),(470,922)])
    for x in(481,500,519): kl.maz([(x,866),(x,920)],6,6,1)
    C.append(kl)
    for i,x in enumerate((418,582)): # wieze bramne z bali
        o=R(404+i); o.pol([(x-34,992),(x-34,800),(x+34,800),(x+34,992)])
        for y in range(828,990,27): o.maz([(x-32,y),(x+32,y)],7,7,1)
        o.kresk([(x+8,805),(x+34,805),(x+34,990),(x+8,990)],18,6); t=R(408+i); t.pol([(x-46,806),(x-46,780),(x-22,780),(x-22,790),(x-10,790),(x-10,780),(x+10,780),(x+10,790),(x+22,790),(x+22,780),(x+46,780),(x+46,806)]); C+=[o,t]
    return C
def kopiec(R): # kopiec magicznej rudy: usypisko bryl, na szczycie i w zboczach wieksze krysztaly
    r=np.random.default_rng(12); C=[]; n=500
    pol=lambda y:38+470*((y-150)/800)**1.45 # polowa szerokosci usypiska na wysokosci y
    p=R(499); L=[(500-pol(y),y) for y in range(950,170,-60)]+[(500+pol(y),y) for y in range(200,960,60)]; p.pol(L+[(960,968),(40,968)]); C.append(p)
    def bryla(x,y,s):
        nonlocal n; n+=1; o=R(n); a0=r.uniform(0,1); m=int(r.integers(6,8)); Q=[(x+math.cos(a0+j*6.283/m)*s*r.uniform(.46,.62),y+math.sin(a0+j*6.283/m)*s*r.uniform(.42,.56)) for j in range(m)]; o.pol(Q); q=[(x-s*.10+(u-x)*.42,y-s*.10+(v-y)*.42) for u,v in Q] # gorna scianka i krawedzie do niej
        for j in range(m): o.maz([q[j],q[(j+1)%m]],6,6,1); o.maz([q[j],Q[j]],7,6,1)
        for j in range(m):
            k=(j+1)%m; cx,cy=(Q[j][0]+Q[k][0])/2-x,(Q[j][1]+Q[k][1])/2-y
            if cx*.8+cy*.6>s*.2: o.kresk([q[j],q[k],Q[k],Q[j]],18,8)
        C.append(o)
    def krysz(x,y,h,kat,b): # strzelisty krysztal
        nonlocal n; n+=1; o=R(n); c,s=math.cos(kat),math.sin(kat); f=lambda u,v:(x+u*c+v*s,y+u*s-v*c); o.pol([f(-b,0),f(-b*1.1,h*.68),f(-b*.1,h),f(b,h*.74),f(b,0)]); o.maz([f(-b*.1,h),f(b*.15,h*.62),f(b*.15,0)],8,8,1); o.maz([f(-b*1.05,h*.68),f(b*.15,h*.62)],7,7,1); o.maz([f(b*.15,h*.62),f(b,h*.74)],7,7,1); o.kresk([f(b*.15,h*.62),f(b,h*.74),f(b,0),f(b*.15,0)],20,8); C.append(o)
    for a in((455,250,150,-.42,24),(548,255,165,.40,25),(500,265,235,.03,33)): krysz(*a)
    for y,s in((285,96),(355,104),(430,110),(510,118),(595,126),(690,134),(790,142),(890,146)):
        w=pol(y)-s*.30; k=max(2,round(2*w/(s*.86))+1)
        if y in(510,690): krysz(500+(-.62 if y==510 else .60)*w,y+10,150,-.55 if y==510 else .5,24); krysz(500+(.70 if y==510 else -.72)*w,y+15,120,.62 if y==510 else -.6,20)
        for i in range(k): bryla(500-w+2*w*i/(k-1)+r.uniform(-8,8),y+r.uniform(-12,12),s*r.uniform(.9,1.12))
    for x,y,s in((250,230,46),(765,300,56),(690,110,34),(160,470,34)): # blaski magii
        n+=1; o=R(n); b=s*.17; o.pol([(x,y-s),(x+b,y-b),(x+s,y),(x+b,y+b),(x,y+s),(x-b,y+b),(x-s,y),(x-b,y-b)]); C.append(o)
    return C
def ziele(R): # bagienne ziele: kepa szerokich lisci ze zwieszonymi koncami i kiscmi nasion, lodyga i korzenie
    C=[]; k=R(180)
    for P,a,b in(([(500,650),(470,760),(400,800),(285,975)],46,9),([(500,650),(535,760),(610,800),(725,970)],46,9),([(500,650),(505,790),(470,870),(495,995)],42,9),([(440,775),(360,775),(300,830),(190,845)],22,7),([(560,775),(650,770),(700,830),(815,840)],22,7),([(490,850),(545,880),(570,930),(600,990)],20,7),([(385,830),(395,890),(420,920),(400,992)],17,7),([(330,900),(270,890),(230,920),(180,925)],14,6),([(640,840),(655,890),(640,930),(655,990)],16,6),([(685,905),(740,900),(780,925),(830,920)],14,6),([(478,900),(440,930),(445,960),(425,985)],13,6)): k.maz([tuple(q) for q in _krz(P)],a,b)
    for y in(720,755,800): k.maz([(488,y),(512,y+8)],7,6,1)
    C.append(k); n=181
    def lisc(P,a,seedy=0):
        nonlocal n; o=R(n); n+=1; q=_krz(P); d=np.gradient(q,axis=0); d/=np.linalg.norm(d,axis=1)[:,None]; v=np.stack([-d[:,1],d[:,0]],1); t=np.linspace(0,1,len(q)); w=a*(.34+.66*np.sin(np.clip(t/.62,0,1)*1.571))*np.clip((1-t)/.42,0,1)**.75/2+2
        z=1-.16*((np.arange(len(q))%7)==0); o.pol([tuple(p) for p in q+v*(w*z)[:,None]][::2]+[tuple(p) for p in (q-v*(w*z)[:,None])[::-1]][::2]); o.maz([tuple(p) for p in q[3:-7]],8,5,1)
        for i in range(9,len(q)-9,5): # nerwy pod katem do przodu
            for s in(-1,1): o.maz([tuple(q[i]),tuple(q[i]+d[i]*w[i]*.55+v[i]*s*w[i]*.78)],6,4,1)
        for s in range(seedy): # kisc nasion u konca
            x,y=q[-1]; yy=y+4+s*25; o.maz([(x-7+14*(s%2),yy),(x-5+14*(s%2),yy+11)],25-s*3,20-s*3)
        C.append(o)
    lisc([(495,640),(330,430),(100,260),(30,500)],84,4); lisc([(505,640),(670,430),(900,260),(970,500)],84,4)
    lisc([(495,640),(400,330),(190,70),(110,290)],92,4); lisc([(505,640),(600,330),(810,70),(890,290)],92,4)
    lisc([(495,640),(430,560),(300,470),(215,590)],66,2); lisc([(505,640),(570,560),(700,470),(785,590)],66,2)
    lisc([(496,640),(470,330),(350,20),(265,130)],94,3); lisc([(504,640),(530,330),(650,20),(735,130)],94,3)
    lisc([(498,640),(490,380),(430,120),(415,12)],86); lisc([(502,640),(510,380),(570,120),(585,12)],86); lisc([(500,645),(490,480),(512,300),(500,110)],92)
    w=R(299); w.pol([(452,590),(478,566),(500,580),(524,564),(550,592),(560,650),(540,712),(500,728),(460,712),(440,650)])
    for y in(622,646,670,694): w.maz([(452,y-6),(500,y+9),(548,y-8)],8,7,1)
    w.kresk([(515,590),(560,600),(560,700),(515,720)],20,7); return C+[w]
_mem={}
def znak(f):
    if f not in _mem: import baner; _mem[f]=baner._maluj((zamek,kopiec,ziele)[f](baner._Rys),KOL[f],(9,11,13)[f])
    return _mem[f].copy()
def kolo(f,w=256): # okragly znak do menu i paneli
    n=768; q=Image.new('RGBA',(n,n)); y,x=np.mgrid[:n,:n]-n/2+.5; a=np.arctan2(y,x); g=np.hypot(x,y)+3*np.sin(a*5+f)+2*np.sin(a*11+2*f); r=np.random.default_rng(f); s=np.asarray(Image.fromarray((r.random((90,90))*255).astype(np.uint8)).resize((n,n),Image.BICUBIC)).astype(float)/255
    k=np.zeros((n,n,3)); k[:]=(30,24,19); k=np.where((g>286)[...,None],np.array((214,190,152)),k); k=np.where((g>336)[...,None],np.array(((150,26,32),(46,112,134),(84,112,44))[f]),k); k=np.where((g>376)[...,None],np.array((22,17,15)),k); k=np.where((np.abs(g-286)<5)[...,None]|(np.abs(g-336)<4)[...,None],np.array((22,17,15)),k)*(.84+.26*s)[...,None]
    q=Image.fromarray(np.dstack([k,np.clip(382-np.hypot(x,y),0,1)*255]).clip(0,255).astype(np.uint8),'RGBA'); z=znak(f); m=min(460/z.width,460/z.height,550/math.hypot(z.width,z.height)*1.08); z=z.resize((round(z.width*m),round(z.height*m)),Image.LANCZOS); q.alpha_composite(z,((n-z.width)//2,(n-z.height)//2)); return q.resize((w,w),Image.LANCZOS)
