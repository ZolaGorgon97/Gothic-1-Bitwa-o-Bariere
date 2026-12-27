# obrecz zaznaczenia i wielki baner punktu zbiorki
import teren,baner,numpy as np
from bud import *
import gen
def obrecz():
    n=256; y,x=np.mgrid[0:n,0:n]; r=np.hypot(x-n/2+.5,y-n/2+.5)/(n/2); a=np.degrees(np.arctan2(y-n/2,x-n/2))%90
    g=lambda c,s: np.exp(-((r-c)/s)**2)
    al=.95*np.clip(1.25*g(.80,.045),0,1)+.38*g(.80,.12)+.10*np.clip((.8-r)*2,0,1)*(r<.8)
    al=np.where(np.abs(a-45)<9,np.maximum(al,.95*np.clip(1.3*g(.86,.065),0,1)),al) # cztery grubsze znaczniki
    k=np.abs(((a+22.5)%45)-22.5); al=np.maximum(al*.9,np.clip((1-np.abs(r-.84)/(.13*np.clip(1-k/7,0,1)+1e-3))*4,0,1)*(k<7)) # osiem kolcow jak na kutej obreczy
    al*=np.clip((1-r)*9,0,1); w=np.zeros((n,n,4),np.uint8); w[...,:3]=255; w[...,3]=(al.clip(0,1)*255).astype(np.uint8)
    teren.zapisz(Image.fromarray(w,'RGBA'),'RTS_RING')
def linie(n,box=None,s=8,jasne=0): # rysunek runy z tekstury gry: ciemne linie na szarym kamieniu -> gladka maska
    g=np.asarray(Image.fromarray(tex(n+'.TGA')).convert('L')).astype(float); g=g if box is None else g[box[1]:box[3],box[0]:box[2]]; t=np.median(g); q=np.clip((g-t if jasne else t-g)/(90 if not jasne else 60),0,1)
    q=np.asarray(Image.fromarray((q*255).astype(np.uint8)).resize((g.shape[1]*s,g.shape[0]*s),Image.BICUBIC)).astype(float)/255; q=np.clip((q-.22)/.3,0,1); return q*q*(3-2*q)
def poswiata(m,al=.55): # delikatny blask wokol linii
    from PIL import ImageFilter
    I=Image.fromarray((np.clip(m,0,1)*255).astype(np.uint8)); b=np.asarray(I.filter(ImageFilter.GaussianBlur(max(2,m.shape[0]//60)))).astype(float)/255; return np.clip(np.maximum(m,b*al),0,1)
def bialy(m,n):
    w=np.zeros(m.shape+(4,),np.uint8); w[...,:3]=255; w[...,3]=(np.clip(m,0,1)*255).astype(np.uint8); teren.zapisz(Image.fromarray(w,'RGBA'),n); return w
def magia(): # pas z runami (obwod kregow) i dwie pieczecie do srodka, z kamieni runicznych i swiatyni w grze
    R3,R4='MODERUNE03','MODERUNE04'; Z=[(R3,(0,0,16,16)),(R4,(45,3,62,19)),(R3,(47,0,64,16)),(R4,(3,44,20,61)),(R4,(3,3,19,19)),(R3,(0,46,16,63)),(R4,(45,45,62,61)),(R3,(47,46,64,63))]
    m=np.zeros((128,1024)); 
    for y,g in((7,5),(20,2),(107,2),(120,5)): m[y-g//2:y+g//2+1]=1
    for i,(n,b) in enumerate(Z):
        q=linie(n,b,4); q=np.asarray(Image.fromarray((q*255).astype(np.uint8)).resize((74,74),Image.LANCZOS)).astype(float)/255; yy,xx=np.mgrid[0:74,0:74]; q=q*np.clip((35-np.hypot(yy-36.5,xx-36.5))/2,0,1); x=i*128+27; m[27:101,x:x+74]=np.maximum(m[27:101,x:x+74],q)
        yy,xx=np.mgrid[0:128,0:128]; m[:,i*128:i*128+128]=np.maximum(m[:,i*128:i*128+128],np.roll(np.clip((9-np.abs(yy-64)*.45-np.abs(xx-64))*.8,0,1),64,1)) # romb miedzy runami
    a=bialy(poswiata(m,.45),'RTS_RUNY')
    q=linie('MODERUNE06',None,8); y,x=np.mgrid[0:512,0:512]; r=np.hypot(x-255.5,y-255.5)/256; b=bialy(poswiata(q*(r<.99)),'RTS_PIEC')
    g=np.asarray(Image.fromarray(tex('DECAL_TELEPORTATION.TGA')).resize((512,512),Image.BICUBIC)).astype(float); v=g[...,:3].max(-1)/255*(g[...,3]/255 if g[...,3].min()<250 else 1); lok=np.asarray(Image.fromarray((v*255).astype(np.uint8)).resize((32,32),Image.BOX).resize((512,512),Image.BICUBIC)).astype(float)/255; v=np.clip((v-lok*.75)*3.2,0,1)*(r<.97); c=bialy(v,'RTS_GWIA')
    g=np.asarray(Image.fromarray(tex('OTWASYMBOL.TGA')).resize((512,512),Image.BICUBIC)).astype(float); v=np.clip((g[...,0]-g[...,1:3].max(-1)-22)/40,0,1); d=bialy(poswiata(v),'RTS_SYMB')
    im=Image.new('RGB',(1560,660),(70,74,40))
    for w,pos in((a,(0,0)),(b,(0,140)),(c,(520,140)),(d,(1040,140))): k=Image.fromarray(w); im.paste((255,214,120),pos+(pos[0]+k.width,pos[1]+k.height),k.getchannel('A'))
    im.save(gen.O+'a.png')
def zb(f):
    b=gen.M(); W=gen.WD; b.frus(W,0,-60,0,11,7,760,8); b.frus(W,0,700,0,13,13,14,8); b.frus(W,0,714,0,15,0,60,6)
    b.box(W,0,655,-14,230,13,13)
    for m in(1,-1): b.frus(W,m*115,646,-14,9,9,30,6)
    N,X=7,4; H=lambda i:652-i*380/N; Z=lambda i,u:-24-16*np.sin(i/N*3.1+u*1.6)*(.3+i/N)
    for i in range(N):
        for k in range(X):
            u=[k/X,(k+1)/X]; v=[i/N,(i+1)/N]; p=lambda a,c:(-98+196*u[a],H(i+c),Z(i+c,u[a])); q=lambda a,c:(u[a],1-v[c])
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
    obrecz(); magia(); teren.zapisz(baner.plotno(4),'RTS_BAN4'); [zb(f) for f in range(5)]; posterunek()
