# Portrety jednostek, bohaterow i stworow oraz obrazki mocy: modele z gry, wygladzone swiatlo, cien, tlo frakcji.
# Uklad atlasow RTS_ICON i RTS_ICO2 (8x8 po 128) zostaje taki sam jak w ikony.py
import sys,math,re,numpy as np
from concurrent.futures import ProcessPoolExecutor
from PIL import Image,ImageFilter
import ikony,ikonbud,wyglad
from ikonbud import mip,probka,raster,baza
from modele import mrm
O=ikonbud.O; TLO=[(150,64,42),(62,98,140),(74,116,62),(142,92,50),(96,92,86)]
def licz(tr,yaw,pit,lo,hi,S=640,szer=.95,gain=1.9,klucz=(.85,-.75,.75),cx=None,marg=.95,dwustr=1):
    P=np.array([t[0] for t in tr],float); UV=np.array([t[1] for t in tr],float); T=[t[2] for t in tr]
    view=np.array([math.sin(yaw)*math.cos(pit),-math.sin(pit),math.cos(yaw)*math.cos(pit)]); r,u,d=baza(view); Q=np.stack([P@r,P@u,P@d],-1)
    H=np.ptp(Q[...,1]); a0=Q[...,1].min()+lo*H; a1=Q[...,1].min()+hi*H; s=(Q[...,1]>=a0)&(Q[...,1]<=a1); xs=Q[...,0][s]; xm=(np.percentile(xs,2)+np.percentile(xs,98))/2 if cx is None else cx
    k=S*marg/max(a1-a0,min(np.ptp(xs),szer*(a1-a0)) if lo>0 else np.ptp(xs)); X=(Q[...,0]-xm)*k+S/2; Y=S/2-(Q[...,1]-(a0+a1)/2)*k if lo<=0 else S*(1-.02)-(Q[...,1]-a0)*k
    # wygladzone normalne: srednia scian o wspolnym punkcie
    N=np.cross(P[:,1]-P[:,0],P[:,2]-P[:,0]); key=np.round(P.reshape(-1,3),1); _,ix=np.unique(key,axis=0,return_inverse=True); ix=ix.reshape(-1); A=np.zeros((ix.max()+1,3)); np.add.at(A,ix,np.repeat(N,3,0)); A/=np.linalg.norm(A,axis=1,keepdims=True)+1e-9; VN=A[ix].reshape(-1,3,3)
    L1=r*klucz[0]+u*klucz[1]+d*klucz[2]; L1/=np.linalg.norm(L1); lr,lu,ld=baza(L1); q=P.reshape(-1,3); ks=(S-8)/max(np.ptp(q@lr),np.ptp(q@lu)); ox,oy=(q@lr).min(),(q@lu).min(); SM=np.full((S,S),1e9); skala=np.ptp(q,0).max()
    def cien(i,ys,xs_,m,a,b,c,dd,Ar):
        z=SM[ys,xs_]; m=m&(dd<z)
        if m.any():
            t=mip(T[i],1)
            if t[...,3].min()<100: m=m&(probka(t,a*UV[i][0,0]+b*UV[i][1,0]+c*UV[i][2,0],a*UV[i][0,1]+b*UV[i][1,1]+c*UV[i][2,1])[...,3]>110)
            z[m]=dd[m]
    raster((P@lr-ox)*ks+4,(P@lu-oy)*ks+4,P@ld,S,cien); im=np.zeros((S,S,3)); zb=np.full((S,S),1e9); al=np.zeros((S,S),bool)
    def rys(i,ys,xs_,m,a,b,c,dd,Ar):
        z=zb[ys,xs_]; m=m&(dd<z)
        if not m.any(): return
        U=a[m]*UV[i][0,0]+b[m]*UV[i][1,0]+c[m]*UV[i][2,0]; V=a[m]*UV[i][0,1]+b[m]*UV[i][1,1]+c[m]*UV[i][2,1]; t0=mip(T[i],0); e=np.ptp(UV[i],0)*[t0.shape[1],t0.shape[0]]; l=max(0,int(math.log2(max(1,math.sqrt(max(e[0]*e[1],1)/max(Ar,1)))))); px=probka(mip(T[i],l),U,V); ok=px[:,3]>110
        if not ok.any(): return
        mm=np.zeros_like(m); mm[m]=ok; m=mm; px=px[ok]; aa,bb,cc=a[m][:,None],b[m][:,None],c[m][:,None]; W=aa*P[i][0]+bb*P[i][1]+cc*P[i][2]; n=aa*VN[i][0]+bb*VN[i][1]+cc*VN[i][2]; n/=np.linalg.norm(n,axis=1,keepdims=True)+1e-9; fl=N[i]@view>0; n=-n if fl else n
        lx=((W@lr-ox)*ks+4); ly=((W@lu-oy)*ks+4); w_=W@ld; sh=0
        for ax,ay in((-1.5,-.5),(.5,-1.5),(1.5,.5),(-.5,1.5)):
            jx=np.clip((lx+ax).astype(int),0,S-1); jy=np.clip((ly+ay).astype(int),0,S-1); sh=sh+(SM[jy,jx]>w_-skala*.018)/4
        k1=np.clip(-(n@L1),0,1)*sh; rim=np.clip(1+(n@view),0,1)**2.2*np.clip(.45-n@r*.9,0,1); amb=.5+.5*n[:,1]
        Lx=k1[:,None]*np.array([1.22,1.05,.82])+rim[:,None]*np.array([.55,.68,.95])*.85+np.array([.30,.32,.38])*(.6+.6*amb)[:,None]
        pol=np.clip(-(n@(L1+view)/np.linalg.norm(L1+view)),0,1)**24*sh*.22; im[ys,xs_][m]=px[:,:3]*Lx*gain+(pol*255)[:,None]; z[m]=dd[m]; al[ys,xs_][m]=1
    raster(X,Y,Q[...,2],S,rys); return im,al
def tlo(S,kol,srodek=(.5,.40)):
    y,x=np.mgrid[0:S,0:S]/S; r=np.hypot((x-srodek[0])*1.05,y-srodek[1]); g=np.exp(-(r/.42)**2)[...,None]; rn=np.random.default_rng(5); n=sum(np.asarray(Image.fromarray((rn.random((4*2**j,)*2)*255).astype(np.uint8)).resize((S,S),Image.BICUBIC)).astype(float)/255*w for j,w in enumerate((.45,.3,.25)))[...,None]
    return np.array(kol,float)*(.16+.95*g)*(.68+.64*n)
def sklej(im,al,kol,bron=None,S=640,tl=None):
    a=np.asarray(Image.fromarray(np.uint8(al*255)).filter(ImageFilter.GaussianBlur(.8))).astype(float)[...,None]/255; cie=np.asarray(Image.fromarray(np.uint8(al*255)).filter(ImageFilter.GaussianBlur(16))).astype(float)[...,None]/255
    B=(tlo(S,kol) if tl is None else tl)*(1-.6*np.roll(cie,(14,10),(0,1))); f=255*(1-np.exp(-im/165)); f=np.clip((f-8)*1.12,0,255); o=B*(1-a)+f*a; m=al.astype(float)
    I=Image.fromarray(np.clip(o,0,255).astype(np.uint8)).convert('RGBA')
    if bron is not None:
        q=bron; w=q.getchannel('A').filter(ImageFilter.GaussianBlur(9)).point(lambda v:int(v*.75)); c=Image.new('RGBA',q.size,(6,4,3,0)); c.putalpha(w); p=(S-q.width-14,int(S*.34)); I.alpha_composite(c,(p[0]+6,p[1]+8)); I.alpha_composite(q,p); z=np.zeros((S,S)); z[p[1]:p[1]+q.height,p[0]:p[0]+q.width]=np.asarray(q.getchannel('A'))/255.; m=np.maximum(m,z)
    I=I.convert('RGB').resize((128,128),Image.LANCZOS).filter(ImageFilter.UnsharpMask(.8,60,2)); x=np.linspace(-1,1,128); vx,vy=np.meshgrid(x,x); win=np.clip(1.28-(np.abs(vx)**3.2+np.abs(vy)**3.2)*.78,0,1); ob=np.asarray(Image.fromarray(np.uint8(m*255)).resize((128,128),Image.BOX))/255.*np.clip((1-np.maximum(np.abs(vx),np.abs(vy)))*9,0,1); win=np.maximum(win,ob*.95)
    return Image.fromarray(np.dstack([np.asarray(I),win*255]).astype(np.uint8),'RGBA')
def ekwipunek(n,S=640):
    t=[]
    for k in(n.upper(),'ITRW_CROSSBOW_01' if 'CROSS' in n.upper() else 'ITRW_BOW_LONG_01'):
        try: t=mrm(k)
        except Exception: t=[]
        if t: break
    P=np.array([x[0] for x in t]).reshape(-1,3); s=np.ptp(P,0); ax=np.argsort(-s); dl=s[ax[0]]>2*s[ax[1]]; T=[(p[:,[ax[1],ax[0],ax[2]]],u,x) for p,u,x in t]
    if dl: q=.62; T=[(np.stack([p[:,0]*math.cos(q)+p[:,1]*math.sin(q),-p[:,0]*math.sin(q)+p[:,1]*math.cos(q),p[:,2]],-1),u,x) for p,u,x in T]
    im,al=licz(T,.0 if dl else .25,0,0,1,S=420,gain=2.3); im=255*(1-np.exp(-im/150)); return Image.fromarray(np.dstack([np.clip(im,0,255),al*255]).astype(np.uint8),'RGBA').resize((int(S*.5),)*2,Image.LANCZOS)
def portret(a):
    d,b,typ,f=a; t=ikony.postac(d); hum=bool(d.get('head')); kol=TLO[f]
    if typ=='glowa': im,al=licz(t,math.pi+.3,.03,.74,1,szer=1.0)
    elif hum: im,al=licz(t,math.pi-.38,.03,.55,1,szer=1.0,gain=1.6)
    else: im,al=licz(t,math.pi+(.8 if typ==3 else -.38),.14,.0 if typ in(3,7) else .42,1,szer=1.05,gain=1.8)
    return sklej(im,al,kol,ekwipunek(b) if b else None)
def moc(a):
    kind,arg,kol,styl=a; S=640; y,x=np.mgrid[0:S,0:S]/S-.5; r=np.hypot(x,y); fi=np.arctan2(y,x); K=np.array(kol,float); rn=np.random.default_rng(len(str(arg))*7+styl)
    B=K*(.10+.75*np.exp(-(r/.30)**2))[...,None]
    if styl==0: # promienie
        q=sum(np.cos(fi*n+p)*w for n,p,w in((7,.3,.4),(12,1.1,.35),(19,2.,.25))); B=B+K*(np.clip(q,0,1)**1.5*np.exp(-((r-.30)/.17)**2)*.9)[...,None]
    if styl==1: # wir
        q=np.cos(fi*3+r*26)*.5+.5; B=B+K*(q**3*np.exp(-((r-.33)/.13)**2)*1.0)[...,None]
    if styl==2: # iskry spadajace
        for _ in range(26):
            cx,cy=rn.random(2)-.5; l=.05+.10*rn.random(); u=(x-cx)*.55+(y-cy)*.83; v=(x-cx)*.83-(y-cy)*.55; B=B+K*(1.5*np.exp(-(v/.006)**2)*np.exp(-np.clip(u,0,9)/.012)*np.exp(np.minimum(u,0)/l))[...,None]
    if styl==3: # kregi
        B=B+K*sum(np.exp(-((r-q)/.008)**2)*w for q,w in((.36,.9),(.42,.6),(.47,.35)))[...,None]
    B=255*(1-np.exp(-B/170))
    if kind=='post': t=ikony.postac(arg[0]); im,al=licz(t,math.pi+arg[1],arg[2],arg[3],1,szer=1.0,gain=2.0)
    else:
        t=mrm(arg[0]); im,al=licz(t,arg[1],arg[1] if kind=='runa' else .6,0,1,gain=2.3,marg=.66,klucz=(.55,-.6,.9)); im=im*(.75+.25*K/K.max())
    return sklej(im,al,kol,tl=B)
def zadanie(a):
    try: return {'p':portret,'m':moc}[a[0]](a[1])
    except Exception: import traceback; return str(a)[:90]+traceback.format_exc()[-500:]
def plan():
    import zenkit
    W=wyglad.wczytaj(); v=zenkit.DaedalusVm.load(wyglad.D); v.register_external_default(lambda s:None)
    def br(n,zap,f,typ):
        if typ==6: return ikony.RUNA[f]
        for i in W[n].get('it',[]):
            x=v.init_instance(v.get_symbol_by_index(i),wyglad.DT.ITEM).visual.upper().split('.')[0]
            if x.startswith('ITRW') if typ==2 else x.startswith('ITMW'): return x
        return (zap or '').replace('ITMW2HORC','ITMW_2H_ORC').replace('SWORD01','SWORD_01').replace('AXE01','AXE_01').replace('AXE03','AXE_03') or None
    A={}; B={}; i=20
    for f in range(4):
        for t,(n,z) in enumerate(wyglad.JED[f]):
            if t: A[i]=('p',(W[n],br(n,z,f,t) if t in(1,2,4,5,6) else None,t,f)); i+=1
    fb=(1,0,1,3,2,0,0,0)
    for (n,z),f in zip(wyglad.BOH,fb): A[i]=('p',(W[n],br(n,z,f,6 if n in('PC_MAGE','ORC_2200_SHAMAN','PC_PSIONIC') else 5),5,f)); i+=1
    for k,n in enumerate(wyglad.DZIKIE): B[16+k]=('p',(W[n],None,3,4))
    j=16+len(wyglad.DZIKIE); B[j]=('p',(W['SKELETON'],'ITMW_1H_SWORD_OLD_01',1,4)); B[j+1]=('p',(W['ZOMBIE'],None,3,4))
    R=lambda n:('runa',('ITAR_RUNE_%s'%n,1.35)); m=[(*R('25'),(255,96,24),2),('post',(W['DEMON'],.7,.1,.25),(200,44,20),1),('post',(W['SKELETON'],.3,.05,.72),(120,180,90),3),('post',(W['GRD_245_GARDIST'],-.35,.03,.55),(210,60,40),0),('rzecz',('OC_SAECKE_01',.6),(220,170,70),0),(*R('22'),(90,170,255),1),(*R('27'),(255,216,70),0),(*R('09'),(80,230,110),3),(*R('02'),(110,240,90),1),(*R('07'),(60,220,120),0),(*R('04'),(150,240,70),2),(*R('20'),(110,200,255),3)]
    for k,q in enumerate(m): B[j+2+k]=('m',q)
    for k,n in enumerate(wyglad.WODNE): B[j+2+len(m)+5+k]=('p',(W[n],None,3,4))
    return A,B
def main():
    from swiat import zapisz1
    A,B=plan(); L=[('ICON',k,q) for k,q in A.items() if k not in(27,35,43,51)]+[('ICO2',k,q) for k,q in B.items()]
    with ProcessPoolExecutor(6) as ex: R=list(ex.map(zadanie,[q for _,_,q in L]))
    at={}
    for n,p in(('ICON','atlas_a.png'),('ICO2','atlas_b.png')): at[n]=Image.open(O+p).convert('RGBA')
    s=Image.new('RGB',(13*132,6*132),(20,18,16)); i=0
    for (n,k,_),r in zip(L,R):
        if isinstance(r,str): print(n,k,r); continue
        at[n].paste(r,(k%8*128,k//8*128)); s.paste(r,(i%13*132,i//13*132),r); i+=1
    for n in at: zapisz1(at[n],'RTS_'+n,'DXT3')
    s.save(O+'a.png'); print(i,'portretow i mocy')
if __name__=='__main__': main()
