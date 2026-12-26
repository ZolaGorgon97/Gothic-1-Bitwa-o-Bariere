# obrecz zaznaczenia i wielki baner punktu zbiorki
import teren,baner,numpy as np
from bud import *
import gen
def obrecz():
    n=256; y,x=np.mgrid[0:n,0:n]; r=np.hypot(x-n/2+.5,y-n/2+.5)/(n/2); a=np.degrees(np.arctan2(y-n/2,x-n/2))%90
    g=lambda c,s: np.exp(-((r-c)/s)**2)
    al=.95*np.clip(1.25*g(.80,.045),0,1)+.38*g(.80,.12)+.10*np.clip((.8-r)*2,0,1)*(r<.8)
    al=np.where(np.abs(a-45)<9,np.maximum(al,.95*np.clip(1.3*g(.86,.065),0,1)),al) # cztery grubsze znaczniki
    al*=np.clip((1-r)*9,0,1); w=np.zeros((n,n,4),np.uint8); w[...,:3]=255; w[...,3]=(al.clip(0,1)*255).astype(np.uint8)
    teren.zapisz(Image.fromarray(w,'RGBA'),'RTS_RING')
def zb(f):
    b=gen.M(); W=gen.WD; b.frus(W,0,-60,0,11,7,760,8); b.frus(W,0,700,0,13,13,14,8); b.frus(W,0,714,0,15,0,60,6)
    b.box(W,0,655,-14,230,13,13)
    for m in(1,-1): b.frus(W,m*115,646,-14,9,9,30,6)
    N,X=7,4; H=lambda i:652-i*380/N; Z=lambda i,u:-24-16*np.sin(i/N*3.1+u*1.6)*(.3+i/N)
    for i in range(N):
        for k in range(X):
            u=[k/X,(k+1)/X]; v=[i/N,(i+1)/N]; p=lambda a,c:(-98+196*u[a],H(i+c),Z(i+c,u[a])); q=lambda a,c:(u[a],v[c])
            A,B,C_,D=(0,1),(1,1),(1,0),(0,0)
            for t in((A,B,C_),(A,C_,D)): b.tri('RTS_BAN%d'%f,tuple(p(*z) for z in t),tuple(q(*z) for z in t))
            for t in((B,A,D),(B,D,C_)): b.tri('RTS_BAN%d'%f,tuple(p(*z) for z in t),tuple((1-q(*z)[0],q(*z)[1]) for z in t))
    for n,x,z,s,a in(('MIN_LOB_STONE_V2_30',-55,20,150,10),('MIN_LOB_STONE_V2_30',50,30,130,120),('MIN_LOB_STONE_V2_30',5,-55,140,230)):
        for p,u,t in g(n,1,x,z,a,-25,s): b.tri(t if isinstance(t,str) else t,tuple(map(tuple,np.asarray(p))),tuple(map(tuple,np.asarray(u))))
    b.write('RTS_ZB%d'%f)
def posterunek(): # podstawa flagi: kamienny krag, ognisko, skrzynie i beczki z modeli gry
    R=[]
    for i in range(14):
        a=i*360/14; R+=g('MIN_LOB_STONE_V2_30',1,345*np.cos(np.radians(a)),345*np.sin(np.radians(a)),a*3,-22,105+(i*37)%50)
    for i in range(7): a=i*360/7+20; R+=g('MIN_LOB_STONE_V2_30',1,95*np.cos(np.radians(a)),95*np.sin(np.radians(a)),a*5,-20,95+(i*31)%40)
    R+=g('OC_FIREPLACE_V2',1,-190,-150,0,0,130)
    R+=g('DT_CRATE_V1',1,200,130,20,0,105)+g('DT_CRATE_V2',1,120,215,-15,0,95)+g('OC_BARREL_V1',1,235,10,0,0,80)+g('OC_BARREL_V2',1,-215,130,0,0,85)
    zapisz(R,'RTS_FLA'); return R
if __name__=='__main__':
    obrecz(); teren.zapisz(baner.plotno(4),'RTS_BAN4'); [zb(f) for f in range(5)]; posterunek()
