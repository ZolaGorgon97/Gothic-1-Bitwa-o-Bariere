# Interfejs frakcji zlozony z kawalkow zbroi z tekstur gry. Orkowie zostaja przy oryginalnych teksturach.
import numpy as np,teren
from PIL import Image,ImageFilter
def tx(n):
    import czesci; return czesci.tex(n+'.TGA').astype(float)
def skala(a,w,h): return np.asarray(Image.fromarray(a.clip(0,255).astype(np.uint8)).resize((w,h),Image.LANCZOS)).astype(float)
def wyt(n,x0,y0,x1,y1): return tx('HUM_%s_ARMOR_V0'%n)[y0:y1,x0:x1,:3] # kawalek zbroi, wspolrzedne w teksturze gry
def lustro(a,poz=1,pion=1): # odbicia, zeby powtorzony kawalek nie mial szwow
    if poz: a=np.concatenate([a,a[:,::-1]],1)
    return np.concatenate([a,a[::-1]]) if pion else a
def ciemn(a,sr,kon=1.): # srednia jasnosc bez zmiany barwy
    m=a.mean(); return ((a-m)*kon+m).clip(0,255)*sr/m
# 0 Stary Oboz: szata Gomeza, nabijana skora i klamra magnata, 1 Nowy Oboz: ciezki najemnik (futro, granatowe nabijane pasy, stal),
# 2 Oboz na Bagnie: szata nowicjusza i czarna plyta straznika swiatynnego
FR=[dict(pan=lambda:lustro(wyt('EBRM2',345,400,480,480),1,1),psr=33,pk=.9,kr=lambda:wyt('EBRS',208,4,250,168),ksr=44,rog=('EBRM2',104,326,154,378),lam=(176,138,70),wn=lambda:wyt('GRDM',0,446,256,510),slot=(196,176,140),zazn=(236,70,60),btn=(206,176,120)),
    dict(pan=lambda:lustro(wyt('SLDS',10,268,246,372),0,1),psr=44,kr=lambda:wyt('SLDS',184,4,240,192),ksr=74,rog=('SLDM',66,398,132,482),lam=(168,172,182),wn=lambda:lustro(wyt('SLDS',262,202,506,240)),slot=(188,192,200),zazn=(96,150,230),btn=(192,186,172)),
    dict(pan=lambda:lustro(wyt('NOVS',146,296,252,400)),psr=52,kr=lambda:wyt('TPLS',260,344,322,508),ksr=70,rog=('TPLS',90,398,144,454),lam=(70,140,146),wn=lambda:lustro(wyt('TPLS',62,320,170,370)),slot=(216,190,146),zazn=(90,200,200),btn=(214,186,140))]
def rama(q,N=256): # brzeg z pasa zbroi, w rogach okucia; w grze brzeg to .21 tekstury i powtarza sie bez rozciagania
    r=round(N*.21); L=N-2*r; o=np.zeros((N,N,3)); k=q['kr'](); w=k.shape[1]; h=min(k.shape[0],round(w*L/r)); k=ciemn(skala(k[:h],r,L),q['ksr'],1.1) # pas pionowy r x L
    o[r:N-r,:r]=k; o[r:N-r,N-r:]=k[:,::-1]; g=k.transpose(1,0,2); o[:r,r:N-r]=g; o[N-r:,r:N-r]=g[::-1]
    c=wyt(*q['rog']); c=ciemn(skala(c,r,r),105,1.1); y,x=np.mgrid[0:r,0:r]; kolo=np.clip((r*.47-np.hypot(y-r/2+.5,x-r/2+.5))/1.5,0,1)[...,None]; tlo=skala(k[:r],r,r)*.45
    n=c*kolo+tlo*(1-kolo)
    for a,b in((0,0),(0,N-r),(N-r,0),(N-r,N-r)): o[a:a+r,b:b+r]=n if b==0 else n[:,::-1]
    v=np.arange(N); e=np.minimum(v,N-1-v); d=np.minimum(e[None,:],e[:,None])
    o*=np.interp(d,[0,3,9,r-14,r-8],[.25,.7,1,1,.8])[...,None] # wypuklosc
    w=np.clip(1-np.abs(d-(r-6))/2.4,0,1)[...,None]; o=o*(1-w)+np.array(q['lam'],float)*.9*w; o*=np.where(d>r-3,.35,1)[...,None]; o[d>=r]=0
    return np.dstack([o,np.where(d<r,255.,0)])
def panel(q,N=256): return np.dstack([ciemn(skala(q['pan'](),N,N),q['psr'],q.get('pk',1.)),np.full((N,N),255.)])
def barw(n,c,moc,wn=None): # ramka pola albo przycisku: relief oryginalu w barwie stali, skory lub brazu
    a=tx(n); o=a.copy(); l=a[...,:3].max(2); c=np.array(c,float)/255; m=np.clip((l-(34 if wn is None else 2))/40,0,1)[...,None]*moc; o[...,:3]=a[...,:3]*(1-m)+(l[...,None]*c*1.25+8*c)*m
    if wn is not None: # wnetrze pola: drugi kawalek tej samej zbroi, ciemniejszy
        h,w=l.shape; w_=np.clip((60-np.abs(l-28)*2)/30,0,1)[...,None]; o[...,:3]=o[...,:3]*(1-w_)+ciemn(skala(wn,w,h),30)*w_
    return o
def zap(a,n): teren.zapisz(Image.fromarray(a.clip(0,255).astype(np.uint8),'RGBA'),n); return a
if __name__=='__main__':
    im=Image.new('RGB',(1280,3*300),(90,90,90))
    for f,q in enumerate(FR):
        T=[zap(rama(q),'RTS_U%dR'%f),zap(panel(q),'RTS_U%dP'%f),zap(barw('INV_SLOT',q['slot'],1,q['wn']()),'RTS_U%dS'%f),zap(barw('INV_SLOT_HIGHLIGHTED',q['slot'],1),'RTS_U%dH'%f),zap(barw('INV_SLOT_EQUIPPED_HIGHLIGHTED',q['zazn'],1),'RTS_U%dE'%f),zap(barw('MENU_CHOICE_BACK',q['btn'],1),'RTS_U%dB'%f)]
        x=0
        for t in T:
            i=Image.fromarray(t.clip(0,255).astype(np.uint8),'RGBA'); i=i.resize((210,210*i.height//i.width),Image.LANCZOS); im.paste(i,(x,f*300),i); x+=213
    im.save('out/b.png')
