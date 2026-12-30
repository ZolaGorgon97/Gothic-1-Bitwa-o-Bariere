# Kursory myszy: ucieta dlon z rekawem frakcji i render przedmiotu z gry jako znak czynnosci, osobny komplet dla kazdej frakcji.
# Atlas RTS_KUR 1024x1024: cwiartka na frakcje, w niej 16 pol po 128. Kolejnosc pol jak enum Kurs w src/gra/panel.h.
import math,numpy as np
from PIL import Image,ImageFilter
import teren
Z,C,Y,B,N=(110,222,52),(255,48,30),(255,200,40),(80,180,255),(12,8,5)
BARWA=((206,34,36),(60,128,232),(74,164,58),(166,104,54))
S=512
def obrys(im,kol,g,cz):
    q=g+cz+3; m=Image.new('RGBA',(im.width+2*q,im.height+2*q)); m.paste(im,(q,q)); a=m.getchannel('A'); o=Image.new('RGBA',m.size)
    for r,k in((g+cz,N),(g,kol)): b=a.filter(ImageFilter.MaxFilter(2*r+1)).filter(ImageFilter.GaussianBlur(1.6)); w=Image.new('RGBA',m.size,k+(255,)); w.putalpha(b); o.alpha_composite(w)
    o.alpha_composite(m); return o
# ---------- ucieta dlon: bryla 3D liczona z odleglosci, skora i rekaw z tekstur Gothica ----------
from functools import lru_cache
def _tk(n,x0,y0,x1,y1): # kawalek tekstury gry, odbity, zeby sie powtarzal bez szwu
    import czesci; a=czesci.tex(n+'.TGA')[y0:y1,x0:x1,:3].astype(float); a=np.concatenate([a,a[:,::-1]],1); return np.concatenate([a,a[::-1]])
def _pr(a,u,v): # probka z powtarzaniem, u i v w powtorzeniach
    h,w=a.shape[:2]; return a[(v*h).astype(int)%h,(u*w).astype(int)%w]
def _kaps(p,a,b,ra,rb):
    a=np.array(a,float); d=np.array(b,float)-a; q=p-a; t=np.clip(q@d/(d@d),0,1); return np.linalg.norm(q-t[:,None]*d,axis=1)-(ra+(rb-ra)*t)
def _gl(a,b,k): h=np.clip(.5+.5*(b-a)/k,0,1); return b*(1-h)+a*h-k*h*(1-h) # gladkie polaczenie
STROJ=(dict(rek=('HUM_GRDM_ARMOR_V0',150,4,250,170),pas=('HUM_GRDS_ARMOR_V0',196,4,254,176),brzeg=('HUM_GRDS_ARMOR_V0',262,4,300,32),sk='HUM_BODY_NAKED_V0_C1',j=(1.5,1.9,1.9)),
    dict(rek=('HUM_SLDS_ARMOR_V0',184,4,240,176),pas=('HUM_GRDM_ARMOR_V0',264,206,380,240),brzeg=('HUM_SLDS_ARMOR_V0',20,34,104,92),sk='HUM_BODY_NAKED_V0_C1',j=(1.75,2.6,1.35),futro=1),
    dict(rek=('HUM_NOVS_ARMOR_V0',146,296,252,400),pas=('HUM_TPLS_ARMOR_V0',184,34,244,176),brzeg=('HUM_TPLS_ARMOR_V0',184,34,244,176),sk='HUM_BODY_NAKED_V0_C0',j=(1.7,2.1,2.1)),
    dict(rek=('ORC_BODYSLAVE_V0',30,40,150,130),pas=('HUM_GRDM_ARMOR_V0',264,206,380,240),brzeg=('ORC_BODYSLAVE_V0',30,40,150,130),sk='ORC_BODYSLAVE_V0',j=(1.35,2.3,1.35),futro=1,ork=1))
@lru_cache(None)
def dlon(f,H=620): # prawa dlon od grzbietu, palcem wskazujacym w gore; obraz RGBA
    q=STROJ[f]; ork=q.get('ork',0); g=1.22 if ork else 1.; rs=np.random.RandomState(5+f); fz=rs.uniform(0,6.28,8)
    X0,X1,Y0,Y1=-1.15,.95,-2.25,1.75; s=H/(Y1-Y0); W=int((X1-X0)*s); x,y=np.meshgrid(X0+(np.arange(W)+.5)/s,Y1-(np.arange(H)+.5)/s); x=x.ravel(); y=y.ravel()
    kon=1.5 if ork else 1.45
    def czesci_(p): # odleglosci: skora, paznokcie, rekaw, pas, brzeg, mieso, kosc
        X,Y,Z_=p[:,0],p[:,1],p[:,2]
        e=np.abs(p-np.array([.02,-.02,0]))-np.array([.27,.32,.05])*np.array([g,1,g]); d=np.linalg.norm(np.maximum(e,0),axis=1)+np.minimum(e.max(1),0)-.16
        d=_gl(d,_kaps(p*np.array([1,1,1.25]),(0,-.3,0),(0,-1.75,0),.27*g,.29*g)*.85,.16)
        for x_,l,r in((-.02,.86,.125),(.21,.8,.118),(.41,.68,.1)): # zgiete palce
            x_*=g; r*=g; k=np.minimum(_kaps(p,(x_,.38,.08),(x_,l,.03),r*1.05,r),_kaps(p,(x_,l,.03),(x_-.03,l-.22,-.36),r,r*.9)); d=_gl(d,k,.05)
        i=np.minimum(_kaps(p,(-.27*g,.35,.06),(-.29*g,.86,.1),.145*g,.13*g),_kaps(p,(-.29*g,.86,.1),(-.29*g,kon-.12,.05),.128*g,.098*g)); d=_gl(d,i,.045)
        for a,r in(((-.27*g,.44,.17),.07),((-.02*g,.45,.19),.065),((.21*g,.41,.18),.06),((.4*g,.33,.13),.055),((-.29*g,.87,.2),.045)): d=_gl(d,np.linalg.norm(p-np.array(a),axis=1)-r*g,.09) # kostki
        t=_gl(_kaps(p,(-.2,-.3,.02),(-.6*g,.04,.08),.2*g,.15*g),_kaps(p,(-.6*g,.04,.08),(-.66*g,.46,.1),.145*g,.105*g),.05); d=_gl(d,t,.1)
        if ork: n=np.minimum(_kaps(p,(-.29*g,kon-.1,.1),(-.31*g,kon+.24,.0),.085,.012),_kaps(p,(-.66*g,.46,.14),(-.66*g,.78,.06),.085,.012))
        else: n=np.minimum(np.linalg.norm((p-np.array([-.29,kon-.12,.115]))/np.array([.062,.09,.05]),axis=1),np.linalg.norm((p-np.array([-.66,.47,.175]))/np.array([.066,.09,.05]),axis=1))*.05-.05
        th=np.arctan2(X,Z_); R=np.hypot(X,Z_*1.15); fal=.02*np.sin(5*th+fz[0])+.014*np.sin(9*th+fz[1])
        ro=.40*g+.09*np.clip((-.72-Y),0,1)+fal*.7; rek=np.maximum(R-ro,np.abs(Y+1.18)-.40-fal)*.8
        pas=np.maximum(R-ro-.035,np.abs(Y+1.2)-.13)*.8
        fu=(.035*np.sin(17*th+fz[2])+.03*np.sin(29*th+9*Y+fz[3])) if q.get('futro') else 0
        br=np.linalg.norm(np.stack([np.maximum(np.abs(R-ro)-.02,0),np.maximum(np.abs(Y+.80)-.07,0)],1),axis=1)-.055-fu*.8
        post=.05*np.sin(4*th+fz[4])+.045*np.sin(7*th+fz[5])+.03*np.sin(13*th+fz[6]); mie=np.maximum(R-.31*g-.02*np.sin(6*th+fz[7]),np.abs(Y+1.62)-.2-post)*.75
        for x_,l,r in((-.2,-2.06,.05),(.12,-2.14,.045),(.02,-1.97,.04)): mie=_gl(mie,_kaps(p,(x_*g,-1.7,.12),(x_*g,l,.12),.06,r),.06) # krople
        ko=np.minimum(_kaps(p,(-.1*g,-1.6,.13),(-.12*g,-1.98,.14),.075*g,.085*g),_kaps(p,(.13*g,-1.6,.12),(.15*g,-1.9,.13),.06*g,.07*g))
        return np.stack([np.maximum(d,-1.55-Y),n,rek,pas,br,mie,ko])
    F=lambda p:czesci_(p).min(0)
    z=np.full(x.shape,1.); zyw=np.arange(x.size); traf=np.zeros(x.size,bool)
    for _ in range(60):
        p=np.stack([x[zyw],y[zyw],z[zyw]],1); d=F(p); traf[zyw[d<.004]]=1; z[zyw]-=np.maximum(d,.003)*.85; zyw=zyw[(d>=.004)&(z[zyw]>-.8)]
        if not len(zyw): break
    I=np.where(traf)[0]; p=np.stack([x[I],y[I],z[I]],1); h=.006; n=np.stack([F(p+h*o)-F(p-h*o) for o in np.eye(3)],1); n/=np.linalg.norm(n,axis=1)[:,None]+1e-9
    m=czesci_(p).argmin(0); ao=np.clip(1-sum((r-F(p+n*r))*w for r,w in((.05,4.),(.13,2.),(.28,.9))),.12,1)
    th=np.arctan2(p[:,0],p[:,2])/(2*math.pi); Y=p[:,1]; kol=np.zeros((len(I),3)); j=q['j']
    sk=_tk(q['sk'],*((262,160,500,325) if not ork else (30,20,140,120))); c=_pr(sk,p[:,0]*.45+.3,Y*.3+.1)
    c=c*.5+sk.mean((0,1))*.5
    if ork: c=c*np.array([.95,.9,.75])*1.0+np.array([10,12,4])
    if f==2: # tatuaz Bractwa na grzbiecie dloni
        r=np.hypot(p[:,0]-.03,Y-.02); w=((np.abs(r-.2)<.028)|(r<.07)|((np.abs(p[:,0]-.03)<.024)&(np.abs(Y+.02)<.36)&(r>.2)))&(n[:,2]>.5); c=np.where(w[:,None],np.array([38,52,62.]),c)
    pal=np.exp(-((Y-.45)/.12)**2)+np.exp(-((Y-.88)/.07)**2); c=c*(1-np.clip(pal,0,1)[:,None]*np.array([.02,.12,.14]))
    kr=np.clip((-1.3-Y)/.3,0,1)[:,None]; c=c*(1-kr)+np.array([120,20,14.])*kr
    uv=lambda t,a,b:_pr(t,th*a+.13,Y*b)
    T=[c,np.full_like(c,(206,170,138) if not ork else (54,46,36)),uv(_tk(*q['rek']),2,1.1)*j[0],uv(_tk(*q['pas']),3,1.6)*j[1],uv(_tk(*q['brzeg']),4,2.2)*j[2],None,np.full_like(c,(226,210,172))]
    sz=.5+.5*np.sin(p[:,0]*38+2.2*np.sin(Y*9+fz[0])+fz[1]); T[5]=np.array([158,20,15.])*(1-.5*sz[:,None]) # wlokna miesa
    for i,t in enumerate(T): kol[m==i]=t[m==i]
    if ork and 1: w=(m==0)&(Y<-.35); kol[w]=(_pr(_tk('ORC_BODYSLAVE_V0',30,40,150,130),p[:,0]*.8,Y*.8)*1.1)[w]*np.clip((-Y-.35)*4,0,1)[w][:,None]+kol[w]*(1-np.clip((-Y-.35)*4,0,1)[w][:,None])
    L=np.array([-.45,.55,.72]); L/=np.linalg.norm(L); dif=np.clip(n@L,0,1); hv=L+np.array([0,0,1.]); hv/=np.linalg.norm(hv); sp=np.clip(n@hv,0,1)**np.array([22,30,30,24,30,40,30])[m]*np.array([.16,.3,.08,.3,.08,.5,.25])[m]
    kol=kol*(.34+1.02*dif)[:,None]*(.25+.75*ao)[:,None]+255*(sp*ao)[:,None]; im=np.zeros((H*W,4),np.uint8); im[I,:3]=(255*np.clip(kol/255,0,1)**.86); im[I,3]=255
    o=Image.fromarray(im.reshape(H,W,4),'RGBA'); return o.crop(o.getbbox())
# ---------- przedmioty z gry: render modelu z tekstura, rownolegle, najwieksza plaszczyzna do widza ----------
@lru_cache(None)
def przedmiot(n,H=560,kat=0,odb=0,czesc=None): # dluga os pionowo; zwraca RGBA
    import scena; s=scena.rzecz(n); P=np.array([t[0] for t in s],float); UV=np.array([t[1] for t in s],float); TX=[t[2] for t in s]
    q=P.reshape(-1,3); e1,e2,e3=np.cross(P[:,1]-P[:,0],P[:,2]-P[:,0]).T; ar=np.linalg.norm(np.stack([e1,e2,e3],1),axis=1)[:,None]; c=(P.mean(1)*ar).sum(0)/ar.sum(); d=P.mean(1)-c; w,v=np.linalg.eigh((d*ar).T@d)
    ax=v[:,2]; bx=v[:,1]; cz=np.cross(bx,ax); R=np.stack([bx,ax,cz],1); X=(P-c)@R
    # ciezszy koniec (glowica) do gory
    lo,hi=X[...,1].min(),X[...,1].max(); 
    sz=lambda m:np.ptp(X[m][...,0]) if m.any() else 0
    yy=X[...,1].mean(1); g,d_=sz(yy>hi-(hi-lo)*.3),sz(yy<lo+(hi-lo)*.3)
    if (d_>g)!=bool(odb): X=X*np.array([-1,-1,1])
    lo=X.reshape(-1,3).min(0); hi=X.reshape(-1,3).max(0); k=(H-4)/max(hi[0]-lo[0],hi[1]-lo[1]); W=int((hi[0]-lo[0])*k)+4; h=int((hi[1]-lo[1])*k)+4
    x=(X[...,0]-lo[0])*k+2; y=(hi[1]-X[...,1])*k+2; z=X[...,2]; im=np.zeros((h,W,4)); zb=np.full((h,W),-1e9); L=np.array([-.45,.6,.66]); L/=np.linalg.norm(L)
    N=np.cross(X[:,1]-X[:,0],X[:,2]-X[:,0]); N/=np.linalg.norm(N,axis=1)[:,None]+1e-9; N*=np.where(N[:,2]<0,-1,1)[:,None]
    import czesci
    for i in range(len(X)):
        a,b,c_=[(x[i,j],y[i,j]) for j in range(3)]; D=(b[1]-c_[1])*(a[0]-c_[0])+(c_[0]-b[0])*(a[1]-c_[1])
        if abs(D)<1e-6: continue
        x0,x1=max(0,int(min(x[i]))),min(W-1,int(max(x[i]))+1); y0,y1=max(0,int(min(y[i]))),min(h-1,int(max(y[i]))+1); yy,xx=np.mgrid[y0:y1+1,x0:x1+1]; px,py=xx+.5,yy+.5
        u=((b[1]-c_[1])*(px-c_[0])+(c_[0]-b[0])*(py-c_[1]))/D; v_=((c_[1]-a[1])*(px-c_[0])+(a[0]-c_[0])*(py-c_[1]))/D; w_=1-u-v_; Z_=u*z[i,0]+v_*z[i,1]+w_*z[i,2]; m=(u>=-.002)&(v_>=-.002)&(w_>=-.002)&(Z_>zb[y0:y1+1,x0:x1+1])
        if not m.any(): continue
        t=czesci.tex(TX[i]); th,tw=t.shape[:2]; uv=u[m][:,None]*UV[i,0]+v_[m][:,None]*UV[i,1]+w_[m][:,None]*UV[i,2]; tt=t[(uv[:,1]*th).astype(int)%th,(uv[:,0]*tw).astype(int)%tw].astype(float)
        q_=tt[:,3]>100; Y_,X_=yy[m][q_],xx[m][q_]; dif=max(0,N[i]@L); hv=L+np.array([0,0,1]); hv/=np.linalg.norm(hv); sp=max(0,N[i]@hv)**24
        im[Y_,X_,:3]=tt[q_,:3]*(.55+1.25*dif)+60*sp; im[Y_,X_,3]=255; zb[Y_,X_]=Z_[m][q_]
    im[...,:3]=255*np.clip(im[...,:3]/255,0,1)**.72; return Image.fromarray(im.clip(0,255).astype(np.uint8),'RGBA')
MIECZ=('ITMW_1H_SWORD_BROAD_03','ITMW_1H_SWORD_LONG_04','ITMW_2H_SWORD_LIGHT_03','ITMW_2H_ORCSWORD_01'); MLOT=('ITMW_1H_SLEDGEHAMMER_01','ITMW_1H_WARHAMMER_01','ITMW_1H_SLEDGEHAMMER_01','ITMW_2H_ORCMACE_01')
TOPOR=('ITMW_1H_AXE_01','ITMW_1H_HATCHET_01','ITMW_1H_AXE_OLD_01','ITMW_2H_ORCAXE_01'); RUNA=('ITAR_RUNE_26','ITAR_RUNE_22','ITAR_RUNE_01','ITARRUNESTONE_DEF')
def szer(m,k): return m.resize((max(1,round(m.width*k)),m.height),Image.LANCZOS) # smukle przedmioty musza byc grubsze, zeby bylo je widac w 30 pikselach
def obr(m,kat): o=m.rotate(kat,Image.BICUBIC,expand=True); return o.crop(o.getbbox())
def naj(L,w=1.): # obrazy na wspolnym srodku
    W=max(m.width for m in L); H=max(m.height for m in L); o=Image.new('RGBA',(W,H))
    for m in L: o.alpha_composite(m,((W-m.width)//2,(H-m.height)//2))
    return o
def rz_miecze(f):
    m=szer(przedmiot(MIECZ[f],odb=f<3),1.15 if f==3 else 1.9)
    if f==3: m=obr(m,-8)
    a=obr(m,40); b=obr(m.transpose(Image.FLIP_LEFT_RIGHT),-40); return naj([a,b])
def krot(m,k): return m.crop((0,0,m.width,int(m.height*k))) # krotszy trzonek: glowica wieksza w tym samym polu
def rz_mlot(f): return obr(szer(krot(przedmiot(MLOT[f]),.8 if f==1 else .72),1.25),-32)
def rz_topor(f): return obr(szer(krot(przedmiot(TOPOR[f]),.7),1.45),-32)
def rz_kilof(f): # kilof i brylka rudy
    m=obr(szer(krot(przedmiot('ITMW_2H_PICKAXE_01'),.72),1.35),-32); r=przedmiot('ITMI_NUGGET_01',250); o=Image.new('RGBA',(max(m.width,480),m.height)); o.alpha_composite(m); o.alpha_composite(r,(o.width-r.width,o.height-r.height)); return o
def rz_runa(f): return przedmiot(RUNA[f])
def rz_rog(f): return obr(przedmiot('ITMI_ALARMHORN_01'),-50)
def rz_mapa(f): return obr(przedmiot('ITWR_MAP_01'),-8)
def rz_choragiew(f): # wiszaca choragiew ze Starego Obozu, sukno w barwie frakcji
    m=obr(przedmiot('OC_LOB_FLAG_SMALL'),10); a=np.asarray(m).astype(float).copy(); r=np.clip((a[...,0]-np.maximum(a[...,1],a[...,2]))/110,0,1)[...,None]
    if f: j=a[...,:3].max(2,keepdims=True)/235; a[...,:3]=a[...,:3]*(1-r)+np.array(BARWA[f],float)*j*r
    return szer(Image.fromarray(a.clip(0,255).astype(np.uint8),'RGBA').crop((0,0,m.width,int(m.height*.8))),1.9)
def rz_strzala(f): m=przedmiot('ITAM_ARROW_01',900).rotate(180); return szer(m.crop((0,int(m.height*.62),m.width,m.height)),2.6)
def wskaznik(f,w,kol=None,g=11): # czubek w lewym gornym rogu
    k=dlon(f).rotate(38,Image.BICUBIC,expand=True); k=k.crop(k.getbbox()); k.thumbnail((w,w),Image.LANCZOS); return obrys(k,kol or BARWA[f],g,6)
def znak(sym,kol,w=268,g=15): m=w*1.28/max(sym.size); q=sym.resize((round(sym.width*m),round(sym.height*m)),Image.LANCZOS); q=obrys(q,kol,g,8); q.thumbnail((w,w),Image.LANCZOS); return q
def pole(f,sym=None,kol=None,wk=None): # dlon, a w wolnym rogu pod nia przedmiot z gry
    o=Image.new('RGBA',(S,S)); o.alpha_composite(wskaznik(f,470,wk,12 if wk else 9),(0,0))
    if sym: s=znak(sym,kol); o.alpha_composite(s,(2,S-s.height-2))
    return o
def cel(f): # cztery strzaly z gry, grotami do srodka
    k=rz_strzala(f); o=Image.new('RGBA',(S,S)); m=205/k.height; k=obrys(k.resize((round(k.width*m),round(k.height*m)),Image.LANCZOS),Z,11,6)
    for i in range(4): t=Image.new('RGBA',(S,S)); t.alpha_composite(k,(S//2-k.width//2,S//2-18-k.height)); o.alpha_composite(t.rotate(90*i))
    return o
def sam(sym,kol): # sam znak na srodku pola, bez dloni
    s=znak(sym,kol,S-6,16); o=Image.new('RGBA',(S,S)); o.alpha_composite(s,((S-s.width)//2,(S-s.height)//2)); return o
def komplet(f):
    return [pole(f),pole(f,wk=Z),pole(f,wk=(255,120,20) if f==0 else C),sam(rz_miecze(f),C),sam(rz_miecze(f),Y),pole(f,rz_mlot(f),Z),pole(f,rz_mlot(f),C),pole(f,rz_topor(f),Z),pole(f,rz_kilof(f),Z),pole(f,rz_runa(f),B),pole(f,rz_runa(f),C),cel(f),
        pole(f,rz_rog(f),Z),pole(f,rz_mapa(f),Y),pole(f,rz_choragiew(f),Y),pole(f,rz_rog(f),Y)]
if __name__=='__main__':
    from concurrent.futures import ProcessPoolExecutor
    with ProcessPoolExecutor(4) as ex: L=list(ex.map(komplet,range(4)))
    A=Image.new('RGBA',(1024,1024)); V=Image.new('RGB',(16*122,4*122),(74,86,52))
    for f in range(4):
        for i,q in enumerate(L[f]):
            A.paste(q.resize((124,124),Image.LANCZOS),(f%2*512+i%4*128+2,f//2*512+i//4*128+2)); m=q.resize((116,116),Image.LANCZOS); V.paste(m,(i*122+3,f*122+3),m)
    teren.zapisz(A,'RTS_KUR'); V.save('out/b.png'); print('64 kursory')
