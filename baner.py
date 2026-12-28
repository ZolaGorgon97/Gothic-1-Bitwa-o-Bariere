# banery dowodcow: drzewce, plotna i znaki z Gothica 1, plotno w kolorze gracza
import gen,teren,numpy as np
from gen import *
from PIL import Image,ImageDraw,ImageFilter
import random
PAL='E04030 4080FF 30C848 F8D028 A050F0 FF8018 30D8D8 FFA0D0 F4F4F4 96582C E81898 1E7840 3038B8 B8F838'.split()
def paleta(): # te same kolory co PAL w src/gra/opcje.h (instalator ma caly kod zlaczony w src/plugin.cpp)
    import re,glob
    k=''.join(open(f,encoding='utf-8').read() for f in ['src/plugin.cpp']+sorted(glob.glob('src/gra/*.h')))
    assert re.findall(r'0xFF([0-9A-F]{6})',re.search(r'\bPAL\[\]\s*=\s*\{(.*?)\}',k,re.S)[1])==PAL,'inne kolory w grze'
    return [tuple(int(h[i:i+2],16) for i in(0,2,4)) for h in PAL]
# wszystko z Gothica 1: plotno to flaga MODIFLAG01 bez miecza, znaki to miecz z tarcza, kilof, bozek Sniacego, symbol ze swiatyni orkow i maska z menu
_mem={}
def _tx(n):
    import czesci; return czesci.tex(n+'.TGA').copy()
def _czyste(): # sama tkanina: miejsce po mieczu wypelnione czerwonymi pikselami z tych samych wierszy
    a=_tx('MODIFLAG01'); c=a[...,:3].astype(int); cz=(c[...,0]>c[...,1]*3)&(c[...,0]>c[...,2]*3)&(c[...,0]>70); r=random.Random(5)
    for y in range(0,46):
        P=[x for x in range(4,29) if cz[y,x] and a[y,x,3]>200 and not 7<x<22] or [x for x in range(4,29) if cz[y,x]]
        for x in range(8,22):
            if (not cz[y,x] or a[y,x,3]<200) and P: a[y,x]=a[y,min(P,key=lambda q:abs(q-x)+r.random()*9)]; a[y,x,3]=255
    return a
def _model(n,yaw,pit,obrot=0,jas=1.5): # model z gry na przezroczystym tle
    import czesci; from modele import mrm
    q=np.array(czesci.render([(p,u,t) for p,u,t in mrm(n) if t],512,yaw=yaw,pit=pit,gain=jas)); al=np.where((q==(70,80,60)).all(2),0,255).astype(np.uint8); q[al==0]=0
    return Image.fromarray(np.dstack([q,al]),'RGBA').rotate(obrot,Image.BICUBIC)
def _tarcza(w=150): # tarcza z oryginalnej flagi: ksztalt i kolor stamtad, faktura zlota z gry
    h=round(w*1.3); m=np.zeros((13,10)); m[:10]=1; m[10,1:9]=1; m[11,2:8]=1; m[12,4:6]=1
    M_=Image.fromarray((np.pad(m,1)*255).astype(np.uint8)).resize((w*12//10,h*15//13),Image.BICUBIC).filter(ImageFilter.GaussianBlur(w/22)).crop((w//10,h//13,w//10+w,h//13+h)); al=np.clip((np.asarray(M_).astype(float)-110)/30,0,1)
    g=_tx('OTWAGOLD')[...,:3]; g=np.asarray(Image.fromarray(g).resize((w*3//2,w*3//2),Image.BICUBIC)).astype(float)[:h,:w]; l=g.mean(2,keepdims=True); l=l/l.mean(); x=np.linspace(-1,1,w)[None,:,None]
    sr=np.array((214,152,34.)); t=sr*np.clip(l,.45,1.6)*(1.08-.3*np.abs(x))*np.where(np.abs(x)<.035,.62,1) # zloto z tarczy na fladze, faktura zlota ze swiatyni, gran posrodku
    we=np.asarray(M_.filter(ImageFilter.MinFilter(9))).astype(float); kr=np.clip((we-90)/60,0,1)[...,None]; t=t*(.35+.65*kr) # ciemny kant jak na oryginale
    return Image.fromarray(np.dstack([t,al*255]).clip(0,255).astype(np.uint8),'RGBA')
def _znak(f):
    if f==0: # miecz za tarcza
        z=_model('ITMW_1H_SWORD_BROAD_01',0,1.45,-90,jas=1.1); b=z.getchannel('A').getbbox(); z=z.crop(b); z=z.resize((round(z.width*1.35),z.height),Image.BICUBIC); t=_tarcza(190); w=max(z.width,t.width)+20
        q=Image.new('RGBA',(w,z.height)); q.alpha_composite(z,((w-z.width)//2,0)); y=round(z.height*.2); m=Image.new('L',q.size); m.paste(t.getchannel('A'),((w-t.width)//2,y)); q.paste((14,8,6,255),(0,0),m.filter(ImageFilter.MaxFilter(9))); q.alpha_composite(t,((w-t.width)//2,y)); z=q
    elif f==1: # dwa skrzyzowane kilofy
        a=_model('ITMW_2H_PICKAXE_01',0,1.45,-52); b=a.transpose(Image.FLIP_LEFT_RIGHT); z=Image.new('RGBA',a.size); z.alpha_composite(a); z.alpha_composite(b)
    elif f==2: z=_model('ITMI_STUFF_IDOL_SLEEPER_01',0,.1,jas=2.6)
    else:
        t=_tx('OTWASYMBOL' if f==3 else 'MENU_MASKE')[...,:3].astype(float)
        if f==3: m=np.clip((t[...,0]-t[...,1:].max(2)*1.5-14)/22,0,1); t=np.clip(t*1.25+(26,0,0),0,255) # czerwony znak bez marmuru
        else: # maska: czern dookola znika, oczy zostaja
            l=t.max(2)>26; o=np.zeros(l.shape,bool); o[0]=o[-1]=1; o[:,0]=o[:,-1]=1; o&=~l
            while 1:
                k=o.copy(); k[1:]|=o[:-1]; k[:-1]|=o[1:]; k[:,1:]|=o[:,:-1]; k[:,:-1]|=o[:,1:]; k&=~l
                if (k==o).all(): break
                o=k
            m=(~o).astype(float); t=np.clip(t*1.5+34,0,255)
        z=Image.fromarray(np.dstack([t,m*255]).clip(0,255).astype(np.uint8),'RGBA')
    return z.crop(z.getchannel('A').point(lambda v:255*(v>90)).getbbox())
def _farba(a,c): # przebarwia tylko czerwona tkanine; zlote brzegi i znak zostaja
    x=a[...,:3].astype(float); m=np.clip((x[...,0]-x[...,1:].max(2)*2.7)/22,0,1)[...,None]; l=x[...,:1]/172; b=a.copy(); b[...,:3]=np.clip(x*(1-m)+(np.array(c)*l+18*l**3)*m,0,255); return b
def plotno(f,k=None):
    if (f,k) in _mem: return _mem[f,k].copy()
    a=_czyste(); c=k or [None,(44,92,176),(58,120,46),(104,70,44),(140,136,126)][f]
    if c is not None: a=_farba(a,c)
    q=Image.fromarray(a,'RGBA'); im=q.convert('RGB').resize((128,256),Image.BICUBIC); al=q.getchannel('A').resize((128,256),Image.BICUBIC).point(lambda v:255 if v>118 else 0)
    if 1:
        z=_znak(f); w,h=((68,0),(92,0),(70,0),(98,0),(104,0))[f]; h=round(z.height*w/z.width)
        g=172 if f==0 else 128
        if h>g: w,h=round(w*g/h),g
        z=z.resize((w,h),Image.LANCZOS); y=(108 if f==0 else 96)-h//2; m=Image.new('L',(128,256)); m.paste(z.getchannel('A'),(64-w//2,y))
        if f==3: o=np.array(z).astype(float); o[...,:3]=np.array((244,230,196))*np.clip(o[...,:1]/225,.42,1)**1.2; z=Image.fromarray(o.astype(np.uint8),'RGBA') # na kolorze gracza znak koscianego koloru
        cien=m.filter(ImageFilter.MaxFilter(5)).filter(ImageFilter.GaussianBlur(1.2)); im.paste((18,10,8),(0,0),cien); im.paste(z.convert('RGB'),(64-w//2,y),z.getchannel('A')); al.paste(255,(0,0),m.filter(ImageFilter.MaxFilter(5)).point(lambda v:255*(v>90)))
    im=im.convert('RGBA'); im.putalpha(al); _mem[f,k]=im; return im.copy()
if __name__=='__main__':
    im=Image.new('RGB',(4*140,260),(70,80,60))
    PL=paleta(); im=Image.new('RGB',(len(PL)*70,4*134),(70,80,60))
    for f,nk in [(f,nk) for f in range(4) for nk in range(-1,len(PL))]:
        n='RTS_BAN%d'%f+('' if nk<0 else 'K%d'%nk); t=plotno(f,None if nk<0 else PL[nk]); teren.zapisz(t,n)
        if nk>=0: q=t.resize((64,128)); im.paste(q,(nk*70+3,f*134+3),q)
        b=M(); b.frus(WD,0,0,-28,5,4,430,6)
        # poprzeczka i plotno widoczne z obu stron, lekko wygiete
        for y0,y1,z0,z1 in((400,409,-33,-23),): 
            p=[(-52,y0,z0),(52,y0,z0),(52,y1,z0),(-52,y1,z0)]; q=[(52,y0,z1),(-52,y0,z1),(-52,y1,z1),(52,y1,z1)]; b.quad(WD,*p); b.quad(WD,*q); b.quad(WD,p[3],p[2],q[3],q[2]); b.quad(WD,q[1],q[0],p[1],p[0])
        N=4
        for k in range(N):
            h=lambda i:402-i*190/N; w=lambda i:-36-7*np.sin(i/N*3.1); u0,u1=1-k/N,1-(k+1)/N
            A,B,C,D=(-48,h(k+1),w(k+1)),(48,h(k+1),w(k+1)),(48,h(k),w(k)),(-48,h(k),w(k))
            uv=[(0,u1),(1,u1),(1,u0),(0,u0)]
            pl=lambda p,u:(b.tri(n,(p[0],p[1],p[2]),(u[0],u[1],u[2])),b.tri(n,(p[0],p[2],p[3]),(u[0],u[2],u[3]))); pl((A,B,C,D),[(0,u1),(1,u1),(1,u0),(0,u0)]); pl((B,A,D,C),[(1,u1),(0,u1),(0,u0),(1,u0)])
        b.write(n)
    im.save('out/a.png')
