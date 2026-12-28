# Ekran ladowania: starcie Starego Obozu (z lewej) z Nowym Obozem (z prawej), w oddali zamek i wielka glowa Sniacego.
# Modele, animacje, tekstury, zamek i glowa pochodza z gry uzytkownika. Wynik: out/tlo_ladowanie.png i out/LOADING-C.TEX
import sys,time,math,zlib,numpy as np
from concurrent.futures import ThreadPoolExecutor
from PIL import Image,ImageFilter
from scena import *
from tlo_menu import rozmyj
import scena,wyglad
O='E:/Claude/gothic-rts/out/'
def wys(x,z): # lagodne pagorki pola bitwy
    return 55*np.sin(x/900+.6)*np.cos(z/1300)+32*np.sin(x/370+z/510)+np.clip((z-3500)/6000,0,1)*420*(np.clip(abs(x)/6000,0,1))
def pole():
    G=[]; U=[]; T=[]
    def kaf(x0,x1,z0,z1,k):
        xs=np.arange(x0,x1,k); zs=np.arange(z0,z1,k); X,Z=np.meshgrid(xs,zs); X=X.ravel(); Z=Z.ravel(); q=np.stack([np.stack([X+a*k,wys(X+a*k,Z+b*k),Z+b*k],-1) for a,b in((0,0),(1,0),(1,1),(0,1))],1)
        for i in((0,2,1),(0,3,2)): G.append(q[:,i]); U.append(q[:,i][...,[0,2]]/700)
    kaf(-3000,3000,-600,3600,120); kaf(-12000,-3000,-600,3600,600); kaf(3000,12000,-600,3600,600); kaf(-24000,24000,3600,21600,900)
    P=np.concatenate(G); return Siatka(P,np.concatenate(U),['OWODFLGRASSMI.TGA']*len(P))
def zamek(): # Stary Oboz wyciety z WORLD.ZEN
    v=zenkit.Vfs(); v.mount_disk(GRA+'WORLDS.VDF'); w=zenkit.World.load(v.find('WORLD.ZEN')); m=w.mesh; P=np.array([(p.x,p.y,p.z) for p in m.positions]); MT=[a.texture.upper() for a in m.materials]; ok=(np.hypot(P[:,0]+1500,P[:,2]+500)<7600).tolist(); FE=m.features; a,b,c=[],[],[]
    LI=set(int(i) for i in w.bsp_tree.leaf_polygon_indices); PL=m.polygons
    for pi in LI:
        p=PL[pi]; i=p.position_indices
        if not ok[i[0]] or p.is_ghost_occluder or p.is_portal: continue
        t=MT[p.material_index]
        if 'WATER' in t or 'FALL' in t: continue
        f=p.feature_indices; u=[(FE[j].texture.x,FE[j].texture.y) for j in f]
        for k in range(1,len(i)-1): a.append(P[[i[0],i[k],i[k+1]]]); b.append((u[0],u[k],u[k+1])); c.append(t)
    a=np.array(a); a-=np.array([-1500.,np.percentile(a[...,1],12),-500.]); return Siatka(a,b,c)
GR=['GRD_245_GARDIST','GRD_244_GARDIST','GRD_245_GARDIST','STT_304_SCHATTEN','EBR_102_ARTO']; NW=['SLD_723_SOELDNER','SLD_709_CORD','SLD_723_SOELDNER','ORG_804_ORGANISATOR','ORG_859_AIDAN']
J1=['ITMW_1H_SWORD_03','ITMW_1H_SWORD_LONG_02','ITMW_1H_SWORD_BASTARD_01','ITMW_1H_SWORD_BROAD_01']; J2=['ITMW_2H_SWORD_01','ITMW_2H_SWORD_HEAVY_01','ITMW_2H_SWORD_LIGHT_02']; N1=['ITMW_1H_AXE_02','ITMW_1H_MACE_01','ITMW_1H_SWORD_02','ITMW_1H_MACE_WAR_01']; N2=['ITMW_2H_AXE_HEAVY_01','ITMW_2H_AXE_LIGHT_01','ITMW_2H_SWORD_02']
BIJE=[('ATTACK',.12),('ATTACK',.3),('ATTACK',.2),('T_ATTACKL',.4),('T_ATTACKR',.5),('PARADE',.5)]; BIEG=[('RUNL',.1),('RUNL',.35),('RUNL',.6),('RUNL',.85)]
def armie(W,rn):
    wz={}; L=[]
    def m(n,a,f,b):
        k=(n,a,f,b)
        if k not in wz: wz[k]=postac(W[n],a,f,b)
        return wz[k]
    def zol(st,walka,n=None,a=None,f=0,b=None):
        if n is None: n=str(rn.choice(GR if st<0 else NW,p=[.3,.25,.15,.2,.1]))
        dw=n in('EBR_102_ARTO','SLD_709_CORD','SLD_700_LEE','PC_FIGHTER')
        if a is None: a,f=(BIJE if walka else BIEG)[rn.integers(6 if walka else 4)]
        h='2H' if dw else '1H'; an={'ATTACK':'S_'+h+'ATTACK','T_ATTACKL':'T_'+h+'ATTACKL','T_ATTACKR':'T_'+h+'ATTACKR','PARADE':'T_'+h+'PARADE_O','RUNL':'S_'+h+'RUNL'}.get(a,a)
        if b is None: b=str(rn.choice((J2 if dw else J1) if st<0 else (N2 if dw else N1)))
        return m(n,an,f,b)
    zaj=[]
    def staw(s,x,z,ob,r=62):
        if any((x-a)**2+(z-b)**2<r*r for a,b in zaj): return False
        zaj.append((x,z)); L.append(s.ustaw((x,wys(x,z),z),ob,1.)); return True
    kier=lambda st,od:-st*0+(-math.pi*(.5+od) if st<0 else math.pi*(.5+od)) # od=0 bokiem do kamery, od=.5 na wprost
    for x,z,st,n,a,f,b,od in PRZOD: staw(zol(st,1,n,a,f,b),x,z,kier(st,od))
    for x,z,n,a,ob in TRUPY: L.append(m(n,a,0,None).ustaw((x,wys(x,z)+4,z),ob))
    # linia starcia: pary wymieniajace ciosy
    for z in np.arange(560,4200,105):
        for _ in range(3 if z<1500 else 5):
            x=rn.normal(0,120+z*.13); a=62
            if staw(zol(-1,1),x-a,z+rn.uniform(-30,30),kier(-1,rn.uniform(0,.16)),72): staw(zol(1,1),x+a,z+rn.uniform(-30,30),kier(1,rn.uniform(0,.16)),72)
    # szeregi nadbiegajace z obu stron
    for _ in range(2600):
        z=rn.uniform(330,4300); st=int(rn.choice([-1,1])); x=st*(260+z*.22+abs(rn.normal(0,1))*(560+z*.75)); 
        if abs(x)<230+max(0,700-z)*.5: continue
        staw(zol(st,rn.random()<.25),x,z,kier(st,rn.uniform(.02,.26)),92)
    print('zolnierzy',len(L)); return L
PRZOD=[(-150,300,-1,'EBR_100_GOMEZ','ATTACK',.2,'ITMW_1H_SWORD_BASTARD_03',.20),(140,320,1,'SLD_700_LEE','PARADE',.5,'ITMW_2H_SWORD_01',.16),
 (-390,240,-1,'GRD_245_GARDIST','T_ATTACKL',.4,None,.24),(-590,170,-1,'EBR_102_ARTO','ATTACK',.12,None,.24),(-335,430,-1,'GRD_244_GARDIST','ATTACK',.12,None,.2),(-760,300,-1,'GRD_244_GARDIST','RUNL',.35,None,.26),(-520,400,-1,'STT_304_SCHATTEN','RUNL',.6,None,.24),
 (375,230,1,'SLD_709_CORD','ATTACK',.3,'ITMW_2H_AXE_HEAVY_01',.22),(570,160,1,'ORG_804_ORGANISATOR','T_ATTACKL',.6,'ITMW_1H_MACE_WAR_01',.24),(325,440,1,'SLD_723_SOELDNER','ATTACK',.12,None,.2),(750,290,1,'SLD_723_SOELDNER','RUNL',.35,None,.26),(520,390,1,'PC_FIGHTER','ATTACK',.12,'ITMW_2H_AXE_LIGHT_01',.22)]
TRUPY=[(-60,95,'SLD_723_SOELDNER','S_DEAD',1.2),(250,60,'GRD_245_GARDIST','S_DEADB',2.2),(-300,40,'ORG_804_ORGANISATOR','S_DEADB',-1.),(20,520,'GRD_244_GARDIST','S_DEAD',.4)]
SZT=[(-640,760,0,330),(-420,1500,0,330),(-1700,1700,0,330),(-1050,2600,0,330),(600,700,1,330),(1000,1350,1,330),(1750,1650,1,330),(1100,2700,1,330)] # choragwie obozow z moda
def choragwie():
    G=[];U=[];T=[]
    for i,(x,z,f,h) in enumerate(SZT):
        n='RTS_BAN%d'%f; t=zenkit.Texture.load(O+n+'-C.TEX'); a=np.frombuffer(bytes(t.mipmap_rgba(0)),np.uint8).reshape(t.height,t.width,4).astype(np.float32); scena._tx[n]=[a,a[::2,::2],a[::4,::4]]
        y=wys(x,z); s=-1 if f==0 else 1; w=78
        def cz(p,uv,tt):
            for j in((0,1,2),(0,2,3)): G.append([p[k] for k in j]); U.append([uv[k] for k in j]); T.append(tt)
        for a0 in(0,1): cz([(x-4*(1-a0),y,z-4*a0),(x+4*(1-a0),y,z+4*a0),(x+4*(1-a0),y+h,z+4*a0),(x-4*(1-a0),y+h,z-4*a0)],[(0,0),(.1,0),(.1,3),(0,3)],'OCODWOODBEAM01.TGA')
        N=6
        for k in range(N): # plotno lekko wydete wiatrem
            u0,u1=k/N,(k+1)/N; q=lambda u:(x+s*w*u,z+16*math.sin(u*5+i)); (xa,za),(xb,zb)=q(u0),q(u1); g=y+h-8; c0,c1=(u0,u1) if s>0 else (1-u0,1-u1); cz([(xa,g,za),(xb,g,zb),(xb,g-150,zb-10),(xa,g-150,za-10)],[(c0,0),(c1,0),(c1,1),(c0,1)],n)
    return Siatka(G,U,T)
OCZY,OKY=(-24,24),-6
OKO,CEL,FOV=(0,150,-520),(0,235,1500),1.05
def obraz(W,H):
    t0=time.time(); rn=np.random.default_rng(11); wyglad.NOWE=['SLD_700_LEE']; R=wyglad.wczytaj(); tlo=[pole(),zamek().ustaw((-7200,330,15500),-5.76,1.0)]; L=armie(R,rn); zyw=polacz(L+[choragwie()]); C=polacz(tlo+[zyw]); print('scena %.1fs, trojkatow %d'%(time.time()-t0,len(C.P)))
    k=Kamera(OKO,CEL,FOV,W,H); s=przytnij(C,k); zb,ti,ba=raster(s,k); I,p,n,v,kol=powierzchnia(s,k,zb,ti,ba); z=zb[I]; print('widok %.1fs'%(time.time()-t0))
    K1=np.array([.5,-.60,.62]); K2=np.array([0,-.30,-.95]); K1/=np.linalg.norm(K1); K2/=np.linalg.norm(K2); rz=polacz(L); M=int(W*1.6)
    with ThreadPoolExecutor(2) as ex: c1,c2=ex.map(lambda d:cien(rz,Slonce(d,rz.P,M),p,n),(K1,K2))
    E=np.array([.013,.022,.017])*(1+.5*n[:,1])[:,None]; E=E+(np.clip(-(n@K1),0,1)*c1)[:,None]*np.array([.20,.125,.06])*np.exp(-z/4500)[:,None]
    tyl=np.clip(-(n@K2),0,1)*c2; br=np.clip(1+(n*v).sum(1),0,1)**2.5*c2; hv=-(K2+v); hv/=np.linalg.norm(hv,axis=1,keepdims=True); bl=np.clip((n*hv).sum(1),0,1)**20*c2; sr=np.exp(-(p[:,0]/(700+.35*np.clip(p[:,2],0,None)))**2)*.75+.25
    E+=(tyl*.75+br*1.1)[:,None]*np.array([1.30,.52,.16])*.62*sr[:,None]
    for q,b,r in(((0,330,60),(.55,.29,.13),380),((-600,330,0),(.42,.21,.09),360),((600,330,0),(.42,.21,.09),360)):
        d=np.array(q,float)-p; l=np.linalg.norm(d,axis=1); E+=(np.clip((n*d).sum(1)/l*.8+.2,0,1)/(1+(l/r)**2)**1.5)[:,None]*np.array(b)
    Z=np.where(zb>1e11,60000,zb).reshape(H,W).astype(np.float32); ao=np.ones((H,W),np.float32)
    for pr in(W//240,W//90):
        for a,b in((1,0),(-1,0),(0,1),(0,-1),(.7,.7),(-.7,.7),(.7,-.7),(-.7,-.7)): dz=Z-np.roll(Z,(int(b*pr),int(a*pr)),(0,1)); ao-=.075*((dz>8)&(dz<260))*np.clip(dz/60,0,1)
    im=np.zeros((W*H,3)); im[I]=kol*E*5.2*np.clip(ao.ravel()[I],.15,1)[:,None]+(bl*.22*sr)[:,None]*np.array([1.2,.6,.25]); im=im.reshape(H,W,3)
    # niebo: chmury z gry na plaszczyznie nad polem, luna nad horyzontem
    y,x=np.mgrid[0:H,0:W]; X=(x-k.cx)/k.f; Y=(k.cy-y)/k.f; kie=k.d+X[...,None]*k.r+Y[...,None]*k.u; el=np.clip(kie[...,1],.012,None); u,w_=kie[...,0]/el,kie[...,2]/el
    ch=probka(tex('SKYRAINCLOUDS.TGA')[0],(u*.16).ravel(),(w_*.10).ravel())[:,:3].reshape(H,W,3)/255; ch=ch@np.array([.3,.59,.11]); ch=np.clip((ch-.10)/.42,0,1.3); wg=np.clip(kie[...,1]/.55,0,1)
    hor=np.exp(-np.clip(kie[...,1],0,None)/.10); r=np.hypot(X,(kie[...,1]-.02)*1.5); lu=np.exp(-(r/.20)**2)*1.0+np.exp(-(r/.50)**2)*.30
    nb=np.array([.010,.017,.013])+ch[...,None]*(np.array([.085,.052,.020])*wg[...,None]**.8+np.array([.020,.028,.019])*(1-wg[...,None]))+lu[...,None]*np.array([.80,.27,.055])*(.55+.45*ch[...,None])+hor[...,None]*np.array([.13,.052,.016])
    # nad horyzontem glowa Sniacego: jego model z gry, oswietlony od dolu luna, rozplywa sie w chmurach
    wyglad.NOWE=['SLEEPER']; g=postac(wyglad.wczytaj()['SLEEPER'],'S_FISTRUN',0,czesc='HEAD|JAW'); q=g.P.reshape(-1,3); sg=(q.min(0)+q.max(0))/2; kg=Kamera(sg+[0,-25,760],sg,2*math.atan(.5*250/.43/760),W,H,0,-.222); gb,gt,ga=raster(g,kg); J,gp,gn,gv,gk=powierzchnia(g,kg,gb,gt,ga)
    dol=np.array([0,-.62,.55]); dol/=np.linalg.norm(dol); bok=np.clip(1+(gn*gv).sum(1),0,1)**2; gE=np.array([.030,.044,.034])*(1+.6*gn[:,1])[:,None]+np.clip(gn@dol,0,1)[:,None]*np.array([.42,.17,.05])+np.clip(gn@np.array([0,.55,.83]),0,1)[:,None]*np.array([.15,.125,.085])+bok[:,None]*np.array([.30,.12,.035])
    G=np.zeros((W*H,3)); G[J]=gk*gE*2.6; a=np.zeros(W*H); a[J]=1; G=G.reshape(H,W,3); a=np.clip(rozmyj(a.reshape(H,W),W/1400),0,1)*(.93-.45*np.clip((y/H-.45)/.10,0,1))*(.86+.14*ch.clip(0,1)); hz=np.array([.012,.018,.013])+lu[...,None]*np.array([.80,.27,.055])*.30; nb=nb*(1-a[...,None])+(G*.86+hz*.55)*a[...,None]
    im_o=np.zeros((H,W,3))
    for ox in OCZY:
        ex,ey,_=kg.rzut(sg+np.array([[ox,OKY,60]])); q=np.hypot(x-ex[0],(y-ey[0])*1.35)/W; im_o+=(np.exp(-(q/.0050)**2)*2.6+np.exp(-(q/.020)**2)*.30)[...,None]*np.array([1.,.27,.03])
    nb+=im_o
    mg=(1-np.exp(-np.clip(Z-1800,0,None)/9000))*(Z<59000)+(Z>=59000); mgl=np.array([.012,.017,.012])+(lu*.62)[...,None]*np.array([.80,.27,.055])+hor[...,None]*np.array([.10,.042,.014]); im=np.where((Z>=59000)[...,None],nb,im*(1-mg[...,None])+mgl*mg[...,None]); print('swiatlo %.1fs'%(time.time()-t0)); return im
def wykoncz(im,W2,H2):
    H,W=im.shape[:2]; j=np.clip(im-.75,0,2.5); B=sum(np.stack([rozmyj(j[...,c],r) for c in range(3)],-1) for r in(W/300,W/90,W/30)); o=im+B*.35; o=(o*(2.51*o+.03))/(o*(2.43*o+.59)+.14); o=np.clip(o,0,1)**(1/2.2); y,x=np.mgrid[0:H,0:W]; o*=np.clip(1.12-.62*((x/W-.5)**2*1.3+(y/H-.55)**2*2.2)*1.5,0,1)[...,None]
    l=o@np.array([.3,.59,.11]); o=l[...,None]*np.array([.98,1.02,.86])*.20+o*.80; o=np.clip(o,0,1)**1.12*.92; o=o*(1+(1-np.clip(l*2.4,0,1))[...,None]*np.array([-.18,.13,.08])); o*=(1-.75*np.clip((y/H-.80)/.20,0,1)**1.3)[...,None]
    return Image.fromarray((np.clip(o,0,1)*255).astype(np.uint8)).resize((W2,H2),Image.LANCZOS).filter(ImageFilter.UnsharpMask(1.0,45,2))
if __name__=='__main__':
    w=int(sys.argv[1]) if len(sys.argv)>1 else 2560; t=time.time(); a=wykoncz(obraz(w,w*9//16),min(w,1920),min(w,1920)*9//16); a.save(O+'tlo_ladowanie.png')
    if w>=1920: import teren; teren.zapisz(a.resize((2048,1024),Image.LANCZOS).convert('RGBA'),'LOADING')
    print('razem %.1fs'%(time.time()-t))
