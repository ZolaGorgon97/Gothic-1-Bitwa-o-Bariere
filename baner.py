# banery dowodcow: drzewce i okucia z tekstur gry, plotna wlasne (kolor i prosty znak frakcji)
import gen,teren,numpy as np
from gen import *
from PIL import Image,ImageDraw,ImageFilter
import random
PAL='E04030 4080FF 30C848 F8D028 A050F0 FF8018 30D8D8 FFA0D0 F4F4F4 96582C E81898 1E7840 3038B8 B8F838'.split()
def paleta(): # te same kolory co PAL w src/plugin.cpp
    import re,os
    if os.path.exists('src/plugin.cpp'): assert re.findall(r'0xFF([0-9A-F]{6})',re.search(r'PAL\[\]=\{(.*?)\}',open('src/plugin.cpp',encoding='utf-8').read())[1])==PAL,'inne kolory w grze'
    return [tuple(int(h[i:i+2],16) for i in(0,2,4)) for h in PAL]
def barwy(c): # plotno w kolorze gracza, znak jasny na ciemnym i odwrotnie
    l=(.3*c[0]+.59*c[1]+.11*c[2]); return tuple(int(v*.86) for v in c),((44,30,20) if l>128 else (244,226,170))
def plotno(f,k=None):
    K=[((128,22,20),(226,178,70)),((28,62,120),(214,226,236)),((38,84,40),(222,206,120)),((58,40,28),(214,190,150)),((122,116,104),(66,60,52))][f] if k is None else barwy(k); s=4; W,H=128*s,256*s
    im=Image.new('RGB',(W,H),K[0]); d=ImageDraw.Draw(im); c=K[1]; q=lambda *p:[(x*s,y*s) for x,y in p]
    d.rectangle((5*s,5*s,W-5*s,H),outline=c,width=4*s)
    if f==0: # baszta z blankami
        d.polygon(q((38,170),(42,92),(34,92),(34,64),(46,64),(46,76),(58,76),(58,64),(70,64),(70,76),(82,76),(82,64),(94,64),(94,92),(86,92),(90,170)),fill=c); d.rectangle((56*s,132*s,72*s,170*s),fill=K[0])
    if f==1: # skrzyzowane kilofy nad fala
        for m in(1,-1):
            a=lambda x:64+m*(x-64); d.line(q((a(36),158),(a(90),76)),fill=c,width=7*s); d.line(q((a(66),66),(a(88),74),(a(104),94)),fill=c,width=8*s,joint='curve')
        for y in(178,194): d.line([(x*s,(y+5*np.sin(x*.16))*s) for x in range(22,107,2)],fill=c,width=5*s)
    if f==2: # lisc bagienny
        for a in(-68,-36,0,36,68):
            r=np.radians(a); L=78-abs(a)*.45; n=np.array((np.sin(r),-np.cos(r))); t=np.array((-n[1],n[0])); o=np.array((64,152)); d.polygon([tuple(p*s) for p in(o,o+n*L*.5+t*9,o+n*L,o+n*L*.5-t*9)],fill=c)
        d.line(q((64,150),(64,182)),fill=c,width=5*s)
    if f==3: # slady trzech pazurow i dwa kly
        for x in(40,62,84): d.polygon(q((x+12,60),(x+17,66),(x-2,150),(x-8,158)),fill=c)
        for m in(1,-1): d.polygon(q((64+m*34,172),(64+m*18,172),(64+m*20,204)),fill=c)
    if f==4: # niczyj: szare plotno z golym kregiem
        d.ellipse((34*s,82*s,94*s,142*s),outline=c,width=7*s); d.line(q((64,60),(64,164)),fill=c,width=6*s)
    im=im.resize((128,256),Image.LANCZOS); a=np.array(im).astype(float); R=np.random.RandomState(f); n=np.array(Image.fromarray((R.rand(64,32)*255).astype(np.uint8)).resize((128,256),Image.BICUBIC))/255.
    a*=(.72+.4*n)[...,None]*(1+.07*((np.arange(256)[:,None]+np.arange(128)[None])%2))[...,None]*(1.08-.35*(np.arange(256)/255.)**3)[:,None,None]
    al=np.full((256,128),255,np.uint8); r=random.Random(f)
    for x in range(128): # postrzepiony dol z dwoma zebami
        y=int(214+34*abs(((x/64.)%1)*2-1)+r.randint(-3,3)); al[y:,x]=0
    return Image.fromarray(np.dstack([a.clip(0,255).astype(np.uint8),al]),'RGBA')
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
            pl=lambda p,u:(b.tri(n,(p[0],p[1],p[2]),(u[0],u[1],u[2])),b.tri(n,(p[0],p[2],p[3]),(u[0],u[2],u[3]))); pl((A,B,C,D),[(0,1-u1),(1,1-u1),(1,1-u0),(0,1-u0)]); pl((B,A,D,C),[(1,1-u1),(0,1-u1),(0,1-u0),(1,1-u0)])
        b.write(n)
    im.save('out/a.png')
