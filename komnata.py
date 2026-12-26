# Komnata Magow Wody: ich wlasne sciany z ornamentem, mozaika, regaly i krag; otwarta od strony kamery (-x,-z)
import math,random,numpy as np,gen
RO,GR,DA,LI,KA='NCODWADARKROCK01','OMWAGREY06','NCODWAPUTZORNAMENTDA','NCODWAPUTZORNAMENTLI','NCODFLKACHELN'
def tr(b): return [(np.array(p,float),np.array(uv,float),m+'.TGA') for m,F in b.f.items() for p,uv in F]
def komnata(put,G):
    b=gen.M(); r=random.Random(5); H=350
    def pan(m,a,c,y0,y1): # plyta od a do c (xz), widoczna od srodka
        A,B,C,D=(a[0],y0,a[1]),(c[0],y0,c[1]),(c[0],y1,c[1]),(a[0],y1,a[1]); b.tri(m,(A,B,C),((0,1),(1,1),(1,0))); b.tri(m,(A,C,D),((0,1),(1,0),(0,0)))
    b.box(RO,0,-30,0,800,62,800,top=GR); b.quad(KA,(-335,44,-335),(335,44,-335),(335,44,335),(-335,44,335),tile=330.)
    # odstepy ok. 10 cm: przy mniejszych skala przebija przez mozaike z daleka
    b.box(RO,-60+60,30,372,800,H-30,56,top=RO); b.box(RO,372,30,-28,56,H-30,744,top=RO)
    for i in range(3):
        a=-330+i*220; pan(DA,(a+8,330),(a+212,330),40,H-40); pan(DA,(330,330-i*220-8),(330,330-i*220-212),40,H-40)
    for i in range(4):
        q=-330+i*220; b.box(LI,q,30,330,34,H-20,34,top=GR); b.box(LI,330,30,q,34,H-20,34,top=GR)
    b.box(GR,0,H-40,346,720,26,30); b.box(GR,346,H-40,0,30,26,720)
    # skala, w ktorej wykuto komnate
    for i in range(11):
        t=-390+i*78; j=lambda k:r.uniform(-k,k)
        for x,z in((t+j(20),398+j(16)),(398+j(16),t+j(20))):
            w=r.uniform(62,96); b.frus(RO if r.random()<.6 else GR,x,-20,z,w,w*r.uniform(.12,.4),H+r.uniform(20,150),6,cap=RO,a0=r.random()*3,lean=(j(22),j(22)))
    for x,z in((-392,330),(-398,235),(330,-392),(240,-398),(-396,-396),(-300,-400),(-400,-290)): b.frus(RO,x,-20,z,r.uniform(44,62),r.uniform(14,26),r.uniform(70,150),6,cap=RO,a0=r.random()*3)
    for i in range(2): b.box(GR,-120,-20+i*26,-440+i*32,220,30,60)
    R=tr(b)
    R+=put(G('DT_BOOKSHELF_V2'),s=.6,x=0,z=296,y=44)+put(G('DT_BOOKSHELF_V2'),s=.62,x=296,z=0,y=44,yaw=math.radians(90))
    R+=put(G('OC_TABLE_V1'),s=.95,x=235,z=225,y=44,yaw=math.radians(90))+put(G('PC_LOB_FIREBOWL'),s=.95,x=-285,z=285,y=44)+put(G('PC_LOB_FIREBOWL'),s=.95,x=285,z=-285,y=44)
    R+=put(G('DT_2ND_FLOOR_BANNKREIS_02'),s=.92,x=-60,z=-60,y=56)+put(G('MIN_ORE_BIG_V1'),fit=150,x=-60,z=-60,y=52)
    return R
