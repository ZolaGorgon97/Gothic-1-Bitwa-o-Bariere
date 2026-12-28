# Tlo menu glownego: Sniacy na swoim oltarzu (prawdziwa sala z ORCTEMPEL.ZEN), a za nim i po bokach armia orkow, pelzaczy i demonow.
# Wszystko powstaje z modeli, animacji i tekstur gry uzytkownika. Wynik: out/tlo_menu.png (16:9)
import sys,time,math,numpy as np
from concurrent.futures import ThreadPoolExecutor
from PIL import Image,ImageFilter
from scena import *
import wyglad
O='E:/Claude/gothic-rts/out/'
def sala():
    v=zenkit.Vfs(); v.mount_disk(GRA+'WORLDS.VDF'); w=zenkit.World.load(v.find('ORCTEMPEL.ZEN')); m=w.mesh; P=np.array([(p.x,p.y,p.z) for p in m.positions]); U=np.array([(f.texture.x,f.texture.y) for f in m.features]); MT=[a.texture.upper() for a in m.materials]; LI=set(int(i) for i in w.bsp_tree.leaf_polygon_indices); a,b,c=[],[],[]
    for pi,p in enumerate(m.polygons):
        if pi not in LI or p.is_ghost_occluder or p.is_portal: continue
        i=p.position_indices; q=P[i[0]]
        if not(5000<q[0]<19000 and 39500<q[2]<54000): continue
        if min(P[j][2] for j in i)<42750: continue # schody wejsciowe zaslanialyby kadr
        if MT[p.material_index] in('MODIALPHA01.TGA','MAGBA_A0.TGA'): continue # w grze przezroczyste
        f=p.feature_indices
        for k in range(1,len(i)-1): a.append(P[[i[0],i[k],i[k+1]]]); b.append(U[[f[0],f[k],f[k+1]]]); c.append(MT[p.material_index])
    # posadzka przed oltarzem, w miejscu usunietych schodow: ta sama tekstura i to samo ulozenie co reszta podlogi sali
    A,B=np.array(a),np.array(b); q=A.mean(1); poz=np.where((np.ptp(A[...,1],1)<1)&(abs(A[:,0,1]+3625)<25)&(q[:,2]<44500)&(q[:,2]>42800))[0]; pole=abs(np.cross(A[poz,1]-A[poz,0],A[poz,2]-A[poz,0])[:,1]); i=poz[pole.argmax()]
    M=np.linalg.solve(np.c_[A[i][:,[0,2]],np.ones(3)],B[i]); G=[]
    for x in range(7000,17000,400):
        for z in range(40800,43600,400): k=[[x,-3626,z],[x+400,-3626,z],[x+400,-3626,z+400],[x,-3626,z+400]]; G+=[(k[0],k[2],k[1]),(k[0],k[3],k[2])]
    G=np.array(G,float); print('posadzka',c[i]); return polacz([Siatka(a,b,c),Siatka(G,np.concatenate([G[...,[0,2]],np.ones(G.shape[:2]+(1,))],-1)@M,[c[i]]*len(G))])
def ziemia(S,x,z,gora=-2900.): # wysokosc podlogi pod punktem
    P=S.P; a,b,c=P[:,0],P[:,1],P[:,2]; d=(b[:,2]-c[:,2])*(a[:,0]-c[:,0])+(c[:,0]-b[:,0])*(a[:,2]-c[:,2]); d=np.where(abs(d)<1e-6,1e-6,d); u=((b[:,2]-c[:,2])*(x-c[:,0])+(c[:,0]-b[:,0])*(z-c[:,2]))/d; v=((c[:,2]-a[:,2])*(x-c[:,0])+(a[:,0]-c[:,0])*(z-c[:,2]))/d; w=1-u-v; m=(u>=0)&(v>=0)&(w>=0); y=(u*a[:,1]+v*b[:,1]+w*c[:,1])[m]; y=y[y<gora]; return y.max() if len(y) else -3622. if z<43000 else None
SR=np.array([12000.,-3239.,45200.]) # srodek oltarza
def armia(S,W,rn):
    wz={}
    def m(n,a,f,b=None):
        k=(n,a,round(f,2),b)
        if k not in wz: wz[k]=postac(W[n],a,f,b)
        return wz[k]
    OA=['ITMW_2H_ORCAXE_01','ITMW_2H_ORCAXE_02','ITMW_2H_ORCAXE_03','ITMW_2H_ORCAXE_04','ITMW_2H_ORCSWORD_01','ITMW_2H_ORCMACE_01']
    ork=lambda:m(rn.choice(['ORCWARRIOR1','ORCWARRIOR1','ORCWARRIOR1','UNDEADORCWARRIOR']),*[('S_2HRUN',.5),('T_WARN',.5),('T_WARN',.3),('S_2HATTACK',.3),('S_2HATTACK',.2),('S_2HRUNL',.3),('S_2HRUNL',.8),('T_2HATTACKR',.3)][rn.integers(8)],str(rn.choice(OA)))
    pel=lambda:m(rn.choice(['MINECRAWLER','MINECRAWLERWARRIOR','MINECRAWLERWARRIOR']),*[('S_FISTATTACK',.3),('T_WARN',.5),('T_WARN',.6),('S_FISTRUNL',.3),('S_FISTATTACK',.5)][rn.integers(5)])
    L=[]; zaj=[]
    def staw(s,x,z,r,sk=1.,ob=None,dy=0):
        if any((x-a)**2+(z-b)**2<((r+q)*.5)**2 for a,b,q in zaj): return False
        y=ziemia(S,x,z)
        if y is None or (y>-3520 and (x-SR[0])**2+(z-SR[2])**2>1500**2 and z<46500) or (y>-3150 and abs(x-SR[0])>900): return False
        zaj.append((x,z,r)); L.append(s.ustaw((x,y+dy,z),math.pi+(rn.normal(0,.22)+(x-SR[0])/9000 if ob is None else ob),sk)); return True
    # pierwszy plan: wylewaja sie do przodu po obu stronach
    for x,z,co,ob in PRZOD:
        s=co=='p' and pel() or co=='P' and m('MINECRAWLERWARRIOR','T_WARN',.6) or co=='o' and ork() or co=='s' and m('ORCSHAMAN','T_STAND_2_PRAY',.9) or co=='S' and m('ORCWARRIOR1','T_WARN',.5,'ITMW_2H_ORCAXE_03') or m('ORCWARRIOR1','S_2HRUN',.5,'ITMW_2H_ORCSWORD_01'); staw(s,SR[0]+x,z,60,1.,ob)
    for _ in range(4200):
        z=rn.uniform(42500,48200); st=rn.choice([-1,1]); a=abs(z-42500)/5700; x=st*rn.uniform(max(330,900-250*a) if z<45600 else 0,1500+2600*a); 
        if (x*x+(z-SR[2])**2)**.5<1150 and z<46200: continue
        if z>=46200 and rn.random()<.35: x*=.35 # gesciej w portalu za Sniacym
        p=rn.random()<(.5 if z<44500 else .3); staw(pel() if p else ork(),SR[0]+x,z,215 if p else 135,rn.uniform(.95,1.12))
    for x,y,z,n,a,f,ob,sk in DEMONY: L.append(m(n,a,f).ustaw((SR[0]+x,y,z),math.pi+ob,sk))
    print('stworow',len(L)); return L
PRZOD=[(-400,42120,'P',.42),(415,42130,'S',-.40),(-255,42420,'S',.2),(-560,42400,'O',.4),(270,42440,'P',-.2),(600,42410,'O',-.4),(-420,42640,'o',.15),(-760,42590,'P',.4),(450,42670,'S',-.12),(800,42600,'P',-.35),(-610,42800,'S',.3),(640,42820,'o',-.3),(-960,42800,'O',.4),(1000,42810,'P',-.4),(-420,42930,'P',.12),(430,42960,'o',-.1),(-800,42990,'o',.3),(830,43020,'S',-.3),(-1160,43010,'P',.4),(1200,43030,'o',-.4)]
DEMONY=[(-560,-3080,43300,'DEMONLORD','S_FISTRUN',0,.28,.95),(600,-3060,43350,'DEMON','S_FISTATTACK',.3,-.3,.95),(-1130,-2830,44300,'DEMON','T_WARN',.5,.3,1.35),(1150,-2800,44350,'DEMONLORD','S_FISTRUN',0,-.3,1.35),(-1900,-2720,45100,'DEMON','S_FISTATTACK',.3,.4,1.5),(1950,-2750,45200,'DEMON','T_WARN',.5,-.4,1.5),(-1250,-2300,46000,'DEMONLORD','S_FISTRUN',0,.2,1.5),(1300,-2330,46100,'DEMON','S_FISTATTACK',.3,-.2,1.5),(-2600,-2450,46300,'DEMONLORD','S_FISTRUN',0,.5,1.6),(2650,-2430,46400,'DEMONLORD','S_FISTRUN',0,-.5,1.6),(-640,-2200,46900,'DEMON','S_FISTATTACK',.3,.2,1.5),(680,-2230,46950,'DEMON','T_WARN',.5,-.2,1.5)]
OKO,CEL,FOV=(12000,-3300,41380),(12000,-3085,45200),1.02
def obraz(W,H,ziarno=7):
    t0=time.time(); rn=np.random.default_rng(ziarno); S=sala(); R=wyglad_(); L=armia(S,R,rn); sn=postac(R['SLEEPER'],'S_FISTRUN',0).ustaw((SR[0],SR[1]-20,SR[2]+150),math.pi,1.3); print('sala i armia %.1fs'%(time.time()-t0))
    zywe=polacz([sn]+L); nS=len(S.P); C=polacz([S,zywe]); k=Kamera(OKO,CEL,FOV,W,H); s=przytnij(C,k); zb,ti,ba=raster(s,k); I,p,n,v,kol=powierzchnia(s,k,zb,ti,ba); print('widok %.1fs'%(time.time()-t0)); z=zb[I]
    nis=S.P[...,1].max(1)<-3100; rzuc=polacz([Siatka(S.P[nis],S.UV[nis],S.T[nis],S.N[nis]),zywe]); fl=rzuc.P.reshape(-1,3); ob=(abs(rzuc.P[:,0,0]-SR[0])<4200)&(rzuc.P[:,0,2]<49000)&(rzuc.P[:,0,2]>41500); rzuc=Siatka(rzuc.P[ob],rzuc.UV[ob],rzuc.T[ob],rzuc.N[ob])
    M=int(W*1.6); K1=np.array([.45,-.62,.64]); K2=np.array([0,-.42,-.9]); K1/=np.linalg.norm(K1); K2/=np.linalg.norm(K2)
    with ThreadPoolExecutor(2) as ex: c1,c2=ex.map(lambda d:cien(rzuc,Slonce(d,rzuc.P,M),p,n),(K1,K2))
    print('cienie %.1fs'%(time.time()-t0)); E=np.zeros((len(I),3)); amb=.5+.5*n[:,1]
    E+=np.array([.011,.021,.016])*(.5+amb)[:,None]
    E+=(np.clip(-(n@K1),0,1)*c1)[:,None]*np.array([.17,.105,.05])*np.exp(-np.clip(z-1200,0,9e9)/4200)[:,None]
    tyl=np.clip(-(n@K2),0,1)*c2; brzeg=np.clip(1+(n*v).sum(1),0,1)**2.5; hv=-(K2+v); hv/=np.linalg.norm(hv,axis=1,keepdims=True); blk=np.clip((n*hv).sum(1),0,1)**22*c2
    dp=np.linalg.norm(p-(SR+[0,500,1700]),axis=1); si=1/(1+(dp/1700)**2); E+=(tyl*1.5+brzeg*1.1*c2)[:,None]*np.array([1.30,.52,.16])*.62*si[:,None]
    for q,barwa,r in OGNIE:
        d=np.array(q,float)-p; l=np.linalg.norm(d,axis=1); g=np.clip((n*d).sum(1)/l*.8+.2,0,1)/(1+(l/r)**2)**1.5; E+=g[:,None]*np.array(barwa)
    # przyciemnienie w szczelinach: porownanie glebi z rozmyta glebia
    Z=np.where(zb>1e11,12000,zb).reshape(H,W).astype(np.float32); ao=np.ones((H,W),np.float32)
    for pr in(W//240,W//90):
        for a,b in((1,0),(-1,0),(0,1),(0,-1),(.7,.7),(-.7,.7),(.7,-.7),(-.7,-.7)): q=np.roll(Z,(int(b*pr),int(a*pr)),(0,1)); dz=Z-q; ao-=.075*((dz>8)&(dz<260))*np.clip(dz/60,0,1)
    im=np.zeros((W*H,3)); im[I]=kol*E*5.2*np.clip(ao.ravel()[I],.15,1)[:,None]+(blk*.5*si)[:,None]*np.array([1.2,.65,.28])
    # oczy Sniacego i portal
    im=im.reshape(H,W,3); y_,x_=np.mgrid[0:H,0:W]
    for ox in(-36.3,36.3): # zar w oczach Sniacego, jak na wzorze
        ex,ey,_=k.rzut(np.array([SR+[ox,628,-508]])); q=np.hypot(x_-ex[0],(y_-ey[0])*1.25)/W; im+=(np.exp(-(q/.0021)**2)*3.2+np.exp(-(q/.008)**2)*.35)[...,None]*np.array([1.,.27,.03])
    y,x=np.mgrid[0:H,0:W]; mg=1-np.exp(-np.clip(Z-3900,0,None)/3000); X,Y,_=k.rzut(np.array([SR+[0,260,1700]])); r=np.hypot((x-X[0])/W,(y-Y[0])/W*1.15); sw=np.exp(-(r/.17)**2)*.75+.10*np.exp(-(r/.36)**2); mgla=np.array([.007,.012,.009])+sw[...,None]*np.array([.80,.27,.055]); im=im*(1-mg[...,None])+mgla*mg[...,None]
    return im,Z,k
OGNIE=[((10700,-3300,42050),(.80,.36,.12),430),((13300,-3300,42050),(.80,.36,.12),430),((9700,-3000,44000),(.42,.15,.045),800),((14300,-3000,44000),(.42,.15,.045),800),((12000,-2950,43700),(1.35,.80,.50),900),((8600,-2900,46200),(.38,.12,.035),900),((15400,-2900,46200),(.38,.12,.035),900)]
def wyglad_():
    wyglad.NOWE=['SLEEPER','MINECRAWLER','MINECRAWLERWARRIOR','ORCWARRIOR1','ORCSHAMAN','UNDEADORCWARRIOR','DEMON','DEMONLORD']; return wyglad.wczytaj()
def rozmyj(a,r): # rozmycie Gaussa przez FFT, a najpierw pomniejszenie, bo poswiata jest miekka
    n=max(1,int(r//3)); H,W=a.shape; h,w=H//n*n,W//n*n; b=a[:h,:w].reshape(h//n,n,w//n,n).mean((1,3)); fy=np.fft.fftfreq(b.shape[0])[:,None]; fx=np.fft.rfftfreq(b.shape[1])[None]; g=np.exp(-2*(math.pi*r/n)**2*(fx*fx+fy*fy)); b=np.fft.irfft2(np.fft.rfft2(b)*g,b.shape); return np.asarray(Image.fromarray(b.astype(np.float32)).resize((W,H),Image.BICUBIC))
def wykoncz(im,Z,k,W2,H2):
    H,W=im.shape[:2]; j=np.clip(im-.75,0,2.5); B=0
    for r in(W/300,W/90,W/30):
        B=B+np.stack([rozmyj(j[...,c],r) for c in range(3)],-1)
    o=im+B*.35; o=(o*(2.51*o+.03))/(o*(2.43*o+.59)+.14); o=np.clip(o,0,1)**(1/2.2); y,x=np.mgrid[0:H,0:W]; o*=np.clip(1.12-.62*((x/W-.5)**2*1.3+(y/H-.55)**2*2.2)*1.5,0,1)[...,None]; o*=(1-.78*np.exp(-((x/W-.5)/.15)**4)*np.clip((y/H-.60)/.16,0,1))[...,None]; o*=(1-.72*np.exp(-((x/W-.5)/.21)**4)*np.clip((.225-y/H)/.10,0,1))[...,None]
    # nastroj pierwotnego menu Gothica: przygaszone, oliwkowe barwy, a dol przechodzi w czern
    l=o@np.array([.3,.59,.11]); o=l[...,None]*np.array([.98,1.02,.86])*.20+o*.80; o=np.clip(o,0,1)**1.12*.88; o=o*(1+(1-np.clip(l*2.4,0,1))[...,None]*np.array([-.22,.16,.10]))+(np.clip(1-abs(y/H-.36)/.36,0,1)*np.clip(1-l*2.5,0,1))[...,None]*np.array([.004,.022,.013]); o*=(1-.80*np.clip((y/H-.70)/.30,0,1)**1.3)[...,None]
    return Image.fromarray((np.clip(o,0,1)*255).astype(np.uint8)).resize((W2,H2),Image.LANCZOS).filter(ImageFilter.UnsharpMask(1.0,45,2))
if __name__=='__main__':
    w=int(sys.argv[1]) if len(sys.argv)>1 else 2560; t=time.time(); im,Z,k=obraz(w,w*9//16); a=wykoncz(im,Z,k,min(w,1920),min(w,1920)*9//16); a.save(O+'tlo_menu.png'); import teren; w<1920 or teren.zapisz(a.resize((2048,1024),Image.LANCZOS).convert('RGBA'),'RTS_TLO'); print('razem %.1fs'%(time.time()-t))
