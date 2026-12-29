# Mury twierdz z czesci Gothica: odcinek (RTS_MR) i brama (RTS_BR) dla kazdej frakcji; mur biegnie wzdluz x, +z to strona wroga
from bud import *
def bl(f): # klocki z tekstur gry
    b=gen.M(); f(b); return [(np.array(p,float),np.array(uv,float),m+'.TGA') for m,F in b.f.items() for p,uv in F]
def sk(tr,x=1,y=1,z=1): return [(p*np.array([x,y,z]),u,t) for p,u,t in tr]
WD,WL,DS=gen.WD,gen.WL,'OCODWAWOODMI'
def pomost(b,x0,x1,y,z,d=100):
    b.box(DS,(x0+x1)/2,y-14,z,x1-x0,14,d)
    for x in np.linspace(x0+30,x1-30,3): b.box(WD,x,-60,z-d*.38,20,y+46,20); b.box(WD,x,y-34,z,16,20,d)
def plyta(b,m,x0,x1,y0,y1,z,przod,u=(0,1),v=(0,1)): # plaska sciana z cala tekstura; v=1 podane tu to gora obrazka, w plikach gry gora to 0
    if przod: p=[(x1,y0,z),(x0,y0,z),(x0,y1,z),(x1,y1,z)]
    else: p=[(x0,y0,z),(x1,y0,z),(x1,y1,z),(x0,y1,z)]
    q=[(u[0],1-v[0]),(u[1],1-v[0]),(u[1],1-v[1]),(u[0],1-v[1])]
    b.tri(m,(p[0],p[1],p[2]),(q[0],q[1],q[2])); b.tri(m,(p[0],p[2],p[3]),(q[0],q[2],q[3]))
def palisada(b,x0,x1,z=32,dol=205,gora=400,k=0): # walka i deski z pierscienia Starego Obozu: z zewnatrz skory, od srodka belki
    A=[('OCODWARINGBRETTERLI','OCODWARINGTOPLI','OCODWARINGAI'),('OCODWARINGBRETTERMI','OCODWARINGTOPMI','OCODWARINGDA')][k]
    plyta(b,A[0],x0,x1,-70,dol,z,1); plyta(b,A[1],x0,x1,dol,gora,z,1); plyta(b,A[0],x0,x1,-70,dol,z-10,0); plyta(b,A[2],x0,x1,dol,gora,z-10,0)
KAM='NCODWATRROCKSTONE' # suchy mur z Nowego Obozu; u gory obrazka jest ziemia, wiec biore same kamienie
def kamien(b,x0,x1,y0,y1,z,d): # mur z polnych kamieni z czapa
    n=max(1,round((x1-x0)/200)); w=(x1-x0)/n; r=max(1,round((y1-y0)/200)); h=(y1-y0)/r; V=(.03,.66)
    for i in range(n):
        for k in range(r):
            a,c=x0+i*w,y0+k*h
            for prz in(0,1): plyta(b,KAM,a,a+w,c,c+h,z+(d/2 if prz else -d/2),prz,v=V)
    for k in range(r): # boki
        c=y0+k*h; m=max(1,round(d/200)); q=[(0,1-V[0]),(min(1,d/200),1-V[0]),(min(1,d/200),1-V[1]),(0,1-V[1])]
        for x,p in((x0,[(x0,c,z+d/2),(x0,c,z-d/2),(x0,c+h,z-d/2),(x0,c+h,z+d/2)]),(x1,[(x1,c,z-d/2),(x1,c,z+d/2),(x1,c+h,z+d/2),(x1,c+h,z-d/2)])):
            b.tri(KAM,(p[0],p[1],p[2]),(q[0],q[1],q[2])); b.tri(KAM,(p[0],p[2],p[3]),(q[0],q[2],q[3]))
    b.box('NCODWADARKSTONE02',(x0+x1)/2,y1,z,x1-x0+8,20,d+16)
def blanki(b,x0,x1,y,z,d=62):
    n=max(1,round((x1-x0)/150)); s=(x1-x0)/n
    for i in range(n): kamien(b,x0+(i+.5)*s-40,x0+(i+.5)*s+40,y,y+52,z,d)
def mur(f):
    if f==0:
        def g(b):
            palisada(b,-303,0,k=0); palisada(b,0,303,k=1); pomost(b,-303,303,228,-45)
            for x in(-300,0,300): b.frus('OCODWABIGWOODMI',x,-70,22,17,13,500,7)
        return bl(g)
    if f==1: return bl(lambda b:(kamien(b,-303,303,-70,300,30,84),blanki(b,-303,303,318,40),pomost(b,-303,303,236,-62)))
    if f==2: return sum([sk(put(G('OW_PALISSADE'),fit=325,x=x,yaw=y,z=20,y=-20),y=1.06) for x,y in((-150,.1),(150,-.08))],[])+bl(lambda b:pomost(b,-303,303,212,-75,110))
    return sk(put(G('ORC_E_WALL_02'),fit=640,y=-60),z=.8,y=1.02)+sum([put(G('ORC_GATE_5X5M'),fit=210,x=x,z=70,y=215,yaw=y) for x,y in((-190,.1),(40,-.12),(230,.06))],[])+put(G('ORC_SKULLSONSTAFF'),s=1.6,x=-290,z=40,y=200)
def skrzydla(n,**w): return sum([sk(put(G(n),fit=w['fit'],x=k*w['x'],z=w['z'],yaw=k*w['yaw']),y=w['y']) for k in(-1,1)],[])
def brama(f):
    if f==0: # wieze z bali jak przy polnocnej bramie obozu, pomost i uniesiona klapa z pni
        def g(b):
            for k in(-1,1):
                b.box('OCODWABIGWOODMI',k*250,-70,0,106,440,150,DS)
                for dx,dz,w,d in((0,-73,110,14),(0,73,110,14),(-48,0,14,140),(48,0,14,140)): b.box('OCODWA4RINGS',k*250+dx,370,dz,w,52,d)
                for dz in(-60,60): b.frus('OCODWABIGWOODMI',k*196,-70,dz,13,11,540,7)
            b.box('OCODWABIGWOODMI',0,330,0,400,34,110,DS); b.box('OCODWA4RINGS',0,364,48,400,46,12); b.box('OCODWA4RINGS',0,364,-48,400,46,12)
        k=G('EVT_OC_MAINGATE01_01'); A=np.concatenate([p for p,u,t in k]); c=(A.max(0)+A.min(0))/2; r=np.ptp(A,0); os=np.argsort(r) # najcienszy wymiar -> y (klapa lezy podniesiona pod pomostem)
        kl=[((p-c)[:,[os[2],os[0],os[1]]]*np.array([380/r[os[2]],.35,120/r[os[1]]])+np.array([0,318,96]),u,t) for p,u,t in k]
        return bl(g)+kl
    if f==1: # dwa slupy z polnych kamieni i kamienny luk, uchylone wrota Nowego Obozu
        def g(b):
            for k in(-1,1): kamien(b,k*254-56,k*254+56,-70,410,0,150); blanki(b,k*254-56,k*254+56,430,0,120)
            kamien(b,-198,198,330,410,0,96); blanki(b,-190,190,430,30,40)
            b.box('NCODWADARKSTONE02',0,318,0,400,14,104)
        return bl(g)+skrzydla('EVT_NC_MAINGATE01',fit=210,x=200,z=-150,yaw=1.38,y=1.5)
    slup=lambda m,h,y,w=46: bl(lambda b:([b.box(m,k*272,-60,10,w,h+60,w) for k in(-1,1)],b.box(m,0,y,10,620,34,40)))
    if f==2: return slup(WL,470,392)+skrzydla('OW_PALISSADE',fit=215,x=236,z=-95,yaw=1.4,y=1.25)+put(G('PC_LOB_BRIDGE'),fit=610,y=424)+sum([put(G('PC_LOB_FIREBOWL'),s=1.1,x=k*330,z=90) for k in(-1,1)],[])
    return sum([sk(put(G('ORC_E_WALL'),fit=215,x=k*262,y=-30,yaw=k*.3),y=2.6) for k in(-1,1)],[])+slup(gen.OW,430,360,40)+skrzydla('ORC_GATE_5X5M',fit=230,x=190,z=-110,yaw=1.35,y=1)+put(G('ORC_SKULLSONSTAFF'),s=1.9,x=-120,z=10,y=380)+put(G('ORC_SKULLSONSTAFF'),s=1.9,x=130,z=10,y=380)
def rob(ark=None):
    from PIL import Image,ImageDraw
    im=Image.new('RGB',(4*450,3*450)); d=ImageDraw.Draw(im)
    for f in range(4):
        for i,(n,fn) in enumerate((('MR',mur),('BR',brama))):
            t=fn(f); A=np.concatenate([x[0] for x in t]); print('RTS_%s%d'%(n,f),zapisz(t,'RTS_%s%d'%(n,f)),np.ptp(A,0).astype(int))
            if ark: im.paste(render(t,450,yaw=math.pi+.5 if i else math.pi+.5,pit=.6),(f*450,i*450))
        if ark: im.paste(render(mur(f),450,yaw=.5,pit=.6),(f*450,900))
    if ark: im.save(ark)
if __name__=='__main__': rob('out/a.png')
