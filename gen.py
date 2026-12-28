# Generator: mapy, budynki (3DS), atlas interfejsu (TEX), archiwum moda (VDF). Wszystko wlasne; tekstury gry tylko po nazwie.
import struct,math,random,os,sys
from collections import defaultdict
O='E:/Claude/gothic-rts/out/'
class M:
    def __init__(s): s.f=defaultdict(list)            # material -> [(p0,p1,p2),(uv..)]
    def tri(s,m,p,uv): s.f[m].append((p,uv))
    def quad(s,m,a,b,c,d,tile=200.):                  # a,b,c,d CCW patrzac z zewnatrz (y w gore)
        def sub(p,q): return [p[i]-q[i] for i in range(3)]
        L=lambda v: math.sqrt(sum(x*x for x in v)) or 1
        w=max(L(sub(b,a)),L(sub(c,d)))/tile; h=max(L(sub(d,a)),L(sub(c,b)))/tile
        s.tri(m,(a,b,c),((0,h),(w,h),(w,0))); s.tri(m,(a,c,d),((0,h),(w,0),(0,0)))
    def t3(s,m,a,b,c,tile=200.):
        L=math.dist(a,b)/tile; H=math.dist([(a[i]+b[i])/2 for i in range(3)],c)/tile
        s.tri(m,(a,b,c),((0,H),(L,H),(L/2,0)))
    def box(s,m,x,y,z,w,h,d,top=None,rot=0):          # srodek x,z; podstawa y
        c,q=math.cos(rot),math.sin(rot)
        P=lambda i,j,k:(x+i*w/2*c+k*d/2*q, y+j*h, z-i*w/2*q+k*d/2*c)
        s.quad(m,P(-1,0,-1),P(1,0,-1),P(1,1,-1),P(-1,1,-1)); s.quad(m,P(1,0,1),P(-1,0,1),P(-1,1,1),P(1,1,1))
        s.quad(m,P(1,0,-1),P(1,0,1),P(1,1,1),P(1,1,-1)); s.quad(m,P(-1,0,1),P(-1,0,-1),P(-1,1,-1),P(-1,1,1))
        s.quad(top or m,P(-1,1,-1),P(1,1,-1),P(1,1,1),P(-1,1,1))
    def gable(s,m,g,x,y,z,w,h,d,o=40):                # dach dwuspadowy, kalenica wzdluz z
        a,b=w/2+o,d/2+o
        s.quad(m,(x-a,y-o*h/w,z+b),(x-a,y-o*h/w,z-b),(x,y+h,z-b),(x,y+h,z+b)); s.quad(m,(x+a,y-o*h/w,z-b),(x+a,y-o*h/w,z+b),(x,y+h,z+b),(x,y+h,z-b))
        s.quad(m,(x-a,y-o*h/w,z-b),(x-a,y-o*h/w,z+b),(x,y+h-12,z+b),(x,y+h-12,z-b)); s.quad(m,(x+a,y-o*h/w,z+b),(x+a,y-o*h/w,z-b),(x,y+h-12,z-b),(x,y+h-12,z+b))
        s.t3(g,(x-w/2,y,z-d/2),(x+w/2,y,z-d/2),(x,y+h,z-d/2)); s.t3(g,(x+w/2,y,z+d/2),(x-w/2,y,z+d/2),(x,y+h,z+d/2))
    def frus(s,m,x,y,z,r0,r1,h,n=10,cap=None,a0=0,lean=(0,0)):
        R=[(math.cos(a0-2*math.pi*i/n),math.sin(a0-2*math.pi*i/n)) for i in range(n+1)]
        for i in range(n):
            a,b=R[i],R[i+1]; X,Z=x+lean[0],z+lean[1]
            A=(x+a[0]*r0,y,z+a[1]*r0);B=(x+b[0]*r0,y,z+b[1]*r0);C=(X+b[0]*r1,y+h,Z+b[1]*r1);D=(X+a[0]*r1,y+h,Z+a[1]*r1)
            if r1<1: s.t3(m,B,A,D)
            else:
                s.quad(m,B,A,D,C)
                if cap: s.t3(cap,D,(X,y+h,Z),C)
    def pal(s,m,x0,z0,x1,z1,h,r=16,seed=1):           # palisada z zaostrzonych bali
        rnd=random.Random(seed); n=max(2,int(math.hypot(x1-x0,z1-z0)/(r*2.05)))
        for i in range(n+1):
            t=i/n; H=h*(.9+.2*rnd.random()); x,z=x0+(x1-x0)*t,z0+(z1-z0)*t
            s.frus(m,x,0,z,r,r*.9,H,5); s.frus(m,x,H,z,r*.9,0,r*2.4,5)
    def write(s,name,offs=(0,0,0)):
        def ch(i,d): return struct.pack('<HI',i,len(d)+6)+d
        z=lambda t:t.encode()+b'\0'; mats=b''; objs=b''; k=0
        for m,fs in s.f.items():
            col=m[1:] if m[0]=='#' else 'A0A0A0'; c=bytes.fromhex(col)
            d=ch(0xA000,z(m.strip('#')))+ch(0xA010,ch(0x11,c))+ch(0xA020,ch(0x11,c))
            if m[0]!='#': d+=ch(0xA200,ch(0x30,struct.pack('<H',100))+ch(0xA300,z(m+'.TGA')))
            mats+=ch(0xAFFF,d)
            for q in range(0,len(fs),15000):
                F=fs[q:q+15000]; V={}; I=[]
                for p,uv in F:
                    for a,b in zip(p,uv):
                        I.append(V.setdefault((round(a[0]+offs[0],2),round(a[2]+offs[2],2),round(a[1]+offs[1],2),round(b[0],4),round(b[1],4)),len(V)))
                vs=list(V); assert len(vs)<65535
                t=ch(0x4110,struct.pack('<H',len(vs))+b''.join(struct.pack('<3f',*v[:3]) for v in vs))
                t+=ch(0x4140,struct.pack('<H',len(vs))+b''.join(struct.pack('<2f',v[3],v[4]) for v in vs))
                fd=struct.pack('<H',len(F))+b''.join(struct.pack('<4H',I[i*3],I[i*3+1],I[i*3+2],7) for i in range(len(F)))
                fd+=ch(0x4130,z(m.strip('#'))+struct.pack('<H',len(F))+b''.join(struct.pack('<H',i) for i in range(len(F))))
                fd+=ch(0x4150,struct.pack('<I',1)*len(F)); t+=ch(0x4120,fd)
                objs+=ch(0x4000,z('O%d'%k)+ch(0x4100,t)); k+=1
        open(O+name+'.3DS','wb').write(ch(0x4D4D,ch(2,struct.pack('<I',3))+ch(0x3D3D,ch(0x3D3E,struct.pack('<I',3))+mats+ch(0x100,struct.pack('<f',1))+objs)))
        return sum(map(len,s.f.values()))
# ---------- mapy: bok w cm, teren plaski w srodku, wal wzgorz na brzegu ----------
MAPS=[(20000,'OCODFLGRAS','NCODFLGRASDA','OCODFLSAND','OWODWAMOUNTAINCLOSE'),(20000,'NCODFLGRASDA','OCODFLGRAS','NCODPASTONEMUD','OWODWAMOUNTAINCLOSE'),
      (24000,'NCODFLGRAS','OWODFLGRASSMI','OCODFLSAND','OWODWADARKSTONE'),(26000,'OWODFLGRASSMI','NCODFLGRAS','ORKODFLFLOORWAY06','NCODPAGREYROCKI01')]
def noise(x,y,s,sd):
    def r(i,j): return random.Random(i*7919+j*104729+sd).random()
    x/=s;y/=s;i,j=math.floor(x),math.floor(y);u,v=x-i,y-j;u=u*u*(3-2*u);v=v*v*(3-2*v)
    return (r(i,j)*(1-u)+r(i+1,j)*u)*(1-v)+(r(i,j+1)*(1-u)+r(i+1,j+1)*u)*v
def world():
    w=M(); C=400
    for k,(S,g1,g2,dirt,rock) in enumerate(MAPS):
        ox=k*60000; rim=11; n=S//C
        def H(i,j):
            d=max(-i,i-n,-j,j-n,0)
            return 0 if d==0 else -30+min(d,6)*230+noise(i,j,3,k)*420*min(d,3)/3
        def J(a,b):
            r=random.Random(a*9176+b*131+k); q=.33 if -rim<a<n+rim and -rim<b<n+rim else 0
            return (ox+(a+(r.random()-.5)*2*q)*C,H(a,b),(b+(r.random()-.5)*2*q)*C)
        for i in range(-rim,n+rim):
            for j in range(-rim,n+rim):
                P=[J(a,b) for a,b in((i,j),(i+1,j),(i+1,j+1),(i,j+1))]
                hi=max(p[1] for p in P)-min(p[1] for p in P); q=noise(i,j,5,k+50)
                m=rock if hi>150 else dirt if q>.74 else g2 if q<.3 else g1
                uv=[((p[0]-ox)/900.,-p[2]/900.) for p in P]
                w.tri(m,(P[0],P[1],P[2]),(uv[0],uv[1],uv[2])); w.tri(m,(P[0],P[2],P[3]),(uv[0],uv[2],uv[3]))
    return w.write('RTSWORLD')
# ---------- budynki: 0 Stary Oboz (kamien), 1 Nowy Oboz (surowe drewno), 2 Bagno (kopuly z trzciny), 3 Orkowie (kosci, skora, bale) ----------
ST,ST2,WD,WL,RF='OCODWASMALLSTONELI','OCODWABIGSTONES','OCODWADARKWOODLI','OCODWALIGHTWOODLI','OCODWAHUTROOFLI'
NW,NR,NS='NCODWACHAOSWOOD','NCODWAROOF02','NCODWABROWNSTONE'
PW,PT,PR='PCODWAWOOD01','MOWOSTRAW01','PCODWAROCK'
OW,OR,OL='OWODWAOLDWOOD','ORKODWALL01','OWODWAOLDWOOD01'
ERZ='ERZ'; DK='RTS_K4'
def door(b,x,z,w=130,h=230): b.box(DK,x,0,z,w,h,14); b.box(WD,x-w/2-10,0,z,20,h+20,26); b.box(WD,x+w/2+10,0,z,20,h+20,26); b.box(WD,x,h,z,w+60,24,30)
def merlon(b,m,x,y,z,w,d,s=70):
    for i in range(int(w/s/2)+1):
        t=-w/2+i*w/max(1,int(w/s/2))
        for zz in(-d/2,d/2): b.box(m,x+t,y,z+zz,s*.8,55,34)
    for i in range(1,int(d/s/2)):
        t=-d/2+i*d/int(d/s/2)
        for xx in(-w/2,w/2): b.box(m,x+xx,y,z+t,34,55,s*.8)
def ore(b,x,z,r,seed=3):
    q=random.Random(seed)
    for i in range(7):
        a=i*.9; R=r*.55 if i else 0; h=r*(1.5 if i==0 else .6+q.random()*.6)
        b.frus(ERZ,x+math.cos(a)*R,-10,z+math.sin(a)*R,r*.32,0,h,5,a0=q.random()*3,lean=(math.cos(a)*R*.6,math.sin(a)*R*.6))
def spike(b,x,z,h,lx,lz): b.frus('RTS_K5',x,0,z,20,0,h,6,lean=(lx,lz))
def bld(f,k):
    b=M()
    if k=='HQ':
        if f==0:
            b.box(ST,0,0,60,800,520,640,top=ST2); merlon(b,ST,0,520,60,800,640)
            for x in(-430,430):
                for z in(-270,390): b.frus(ST,x,0,z,130,115,720,10); b.frus(RF,x,720,z,165,0,230,10)
            b.box(ST,0,520,90,380,330,340); b.gable(RF,WL,0,850,90,380,230,340); door(b,0,-265,190,300)
        elif f==1:
            b.frus(NS,0,0,0,560,520,150,12,cap=NW); b.box(NW,0,150,60,640,330,520); b.gable(NR,NW,0,480,60,640,320,520,70)
            b.box(NW,-300,150,-260,220,640,220); b.gable(NR,NW,-300,790,-260,220,170,220,40); b.box(WD,60,0,-430,200,155,190); door(b,60,-205,150,380)
            b.pal(WD,-600,-560,-600,560,230,seed=2); b.pal(WD,600,-560,600,560,230,seed=3); b.pal(WD,-600,560,600,560,230,seed=4)
        elif f==2:
            for i,(r,h) in enumerate(((620,110),(500,110),(390,110))): b.frus(PR,0,i*110,0,r,r-25,h,8,cap=PR,a0=.39)
            for i in range(8): a=i*math.pi/4+.39; b.frus(PW,math.cos(a)*300,330,math.sin(a)*300,34,26,360,6)
            b.frus(PT,0,690,0,440,250,150,8,a0=.39); b.frus(PT,0,840,0,250,0,330,8,a0=.39); b.box(PR,0,0,-560,230,330,330); b.frus(ERZ,0,330,0,70,0,260,5)
        else:
            b.frus(OR,0,0,0,560,470,240,9,cap=OL)
            for i in range(9): a=i*2*math.pi/9; b.frus(OW,math.cos(a)*430,240,math.sin(a)*430,34,20,480,5,lean=(-math.cos(a)*300,-math.sin(a)*300)); spike(b,math.cos(a)*590,math.sin(a)*590,360,math.cos(a)*120,math.sin(a)*120)
            b.frus(OL,0,240,0,400,120,430,9); b.frus(OW,0,670,0,120,150,90,9,cap=DK); b.box(DK,0,240,-385,170,240,40); b.box(OW,0,0,-520,220,235,240)
    if k=='DOM':
        if f==0: b.box(WL,0,60,0,400,220,460); b.box(ST,0,0,0,430,70,490); b.gable(RF,WL,0,280,0,400,220,460); door(b,0,-236,110,220); b.box(ST2,130,280,130,70,260,70)
        elif f==1: b.box(NW,0,0,0,420,230,400); b.gable(NR,NW,0,230,0,420,150,400,60); door(b,-60,-206,110,200); b.box(NW,250,0,40,130,150,260); b.box(NR,250,150,40,170,14,300)
        elif f==2: b.frus(PW,0,0,0,230,240,190,9); b.frus(PT,0,170,0,300,170,170,9); b.frus(PT,0,340,0,170,0,130,9); door(b,0,-232,110,190)
        else:
            for i in range(7): a=i*2*math.pi/7; b.frus(OW,math.cos(a)*260,0,math.sin(a)*260,16,10,420,5,lean=(-math.cos(a)*250,-math.sin(a)*250))
            b.frus(OL,0,0,0,250,30,370,7); b.box(DK,0,0,-215,110,170,70); spike(b,-130,-270,190,-30,-30); spike(b,130,-270,190,30,-30)
    if k=='KOP':                                      # kopalnia
        s1,w1,r1={0:(ST2,WD,RF),1:(NS,NW,NR),2:(PR,PW,PT),3:(OR,OW,OL)}[f]
        b.frus(s1,0,-20,130,420,250,300,9,cap=s1,a0=.2); b.frus(s1,40,280,150,250,90,150,8,cap=s1); b.box(DK,0,0,-235,210,250,60)
        for x in(-130,130): b.box(w1,x,0,-270,38,290,38)
        b.box(w1,0,290,-270,340,38,44); b.box(w1,0,0,-380,26,10,260); b.box(w1,-60,0,-380,14,16,260); b.box(w1,60,0,-380,14,16,260)
        b.box(w1,-310,0,-230,200,90,150); ore(b,-310,-230,120,5); b.box(w1,310,0,-220,190,190,190); b.gable(r1,w1,310,190,-220,190,110,190,30)
    if k=='KOS':                                      # koszary (orkowie szkola w kwaterze)
        if f==0: b.box(ST,0,0,80,760,300,420); b.gable(RF,WL,0,300,80,760,260,420); b.frus(ST,-400,0,-140,120,110,560,9); b.frus(RF,-400,560,-140,150,0,190,9); door(b,0,-136,170,240); b.box(WD,250,0,-330,24,170,24); b.box(WD,250,120,-330,130,20,20)
        elif f==1: b.box(NW,0,0,100,700,250,380); b.gable(NR,NW,0,250,100,700,200,380,60); door(b,-120,-94,160,220); b.pal(WD,-480,-420,-480,380,240,seed=7); b.pal(WD,-480,-420,-170,-420,240,seed=8); b.pal(WD,170,-420,480,-420,240,seed=9); b.pal(WD,480,-420,480,380,240,seed=6)
        elif f==2:
            for x in(-230,230): b.frus(PW,x,0,90,230,235,220,9); b.frus(PT,x,200,90,300,140,190,9); b.frus(PT,x,390,90,140,0,140,9)
            b.box(PW,0,0,90,260,200,200); b.box(PT,0,200,90,300,20,240); door(b,0,-14,140,190)
            for x in(-400,-130,130,400): b.frus(PW,x,0,-330,22,16,330,6); b.frus(ERZ,x,330,-330,22,0,70,5)
    if k=='MAG':
        if f==0: b.frus(ST2,0,0,0,300,250,200,8,cap=ST2,a0=.39); b.frus(ST,0,200,0,210,175,760,8,a0=.39); b.frus(ST2,0,960,0,240,240,110,8,cap=ST2,a0=.39); b.frus(RF,0,1070,0,260,0,430,8,a0=.39); door(b,0,-290,130,190)
        elif f==1: b.frus(NS,0,0,0,310,250,330,9,cap=NS); b.frus(NW,0,330,0,190,170,480,9); b.frus(NR,0,790,0,270,0,300,9); ore(b,-250,-170,120); ore(b,250,-120,95,8); door(b,0,-295,120,200)
        elif f==2:
            b.frus(PR,0,0,0,330,300,90,8,cap=PR); b.frus(PW,0,90,0,210,220,230,10); b.frus(PT,0,310,0,300,230,120,10); b.frus(PT,0,430,0,230,0,330,10); door(b,0,-222,110,270)
            for i in range(4): a=i*math.pi/2+.78; b.frus(PW,math.cos(a)*300,80,math.sin(a)*300,20,14,430,6); b.frus(ERZ,math.cos(a)*300,510,math.sin(a)*300,30,0,90,5)
        else:
            b.frus(OR,0,0,0,300,270,130,8,cap=OR); b.frus(OL,0,130,0,240,40,450,8); b.box(DK,0,130,-215,110,170,60)
            for i in range(6): a=i*math.pi/3+.5; spike(b,math.cos(a)*300,math.sin(a)*300,520,-math.cos(a)*60,-math.sin(a)*60)
            b.frus(OW,0,560,0,14,10,240,5); b.frus('RTS_K5',0,780,0,46,30,60,7,cap='RTS_K5')
    return b
def flags():
    for i in range(4):
        b=M(); b.frus(WD,0,0,0,11,8,620,6); A,B,C,D=(0,470,-45),(165,455,-60),(165,575,50),(0,590,65); b.quad('RTS_K%d'%i,A,B,C,D); b.write('RTS_FLAG%d'%i)
def trees():
    for k in range(4):
        q=random.Random(40+k); b=M(); H=(620,760,540,690)[k]; R=(190,180,200,165)[k]; n=(4,5,3,5)[k]
        b.frus('MOWOBARK03',0,-20,0,26,14,H*.45,6)
        for i in range(n):
            t=i/n; r=R*(1-.72*t); y=H*(.17+.72*t); h=H*(.40 if i<n-1 else .30); m=9; L=[]
            for j in range(m):
                a=-2*math.pi*(j+(i%2)*.5)/m; rr=r*(.86+.28*q.random()); L.append((math.cos(a)*rr,y-(18+22*q.random()),math.sin(a)*rr))
            for j in range(m): A,B=L[j],L[(j+1)%m]; b.t3('RTS_LEAF',B,A,(q.uniform(-8,8),y+h,q.uniform(-8,8)),130.)
        b.write('RTS_TREE%d'%k)
if __name__=='__main__':
    print('swiat',world()); flags()
def maks(im,k): # to samo co ImageFilter.MaxFilter(k), ale czas nie rosnie z kwadratem k
    import numpy as np; from PIL import Image
    a=np.asarray(im); r=k//2
    for os in(0,1):
        b=np.pad(a,[(r,r) if q==os else (0,0) for q in range(a.ndim)],mode='edge'); w=1; C=lambda b,s,e:b[s:e] if os==0 else b[:,s:e]
        while w<k: s=min(w,k-w); n=b.shape[os]; b=np.maximum(C(b,0,n-s),C(b,s,n)); w+=s
        a=b
    return Image.fromarray(a,im.mode)
