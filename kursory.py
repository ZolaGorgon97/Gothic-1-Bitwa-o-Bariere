# Kursory myszy malowane jak godla na flagach, osobny komplet dla kazdej frakcji.
# Atlas RTS_KUR 1024x1024: cwiartka na frakcje, w niej 16 pol po 128. Kolejnosc pol jak enum Kurs w src/gra/panel.h.
import math,numpy as np
from PIL import Image,ImageFilter
import baner,teren
from baner import _Rys,_maluj,_miecz,_topor
from ikonroz import godlo,grot,luk,przes,ostrze,kostur,kilof,znaki,KOL
Z,C,Y,B,N=(110,222,52),(255,48,30),(255,200,40),(80,180,255),(12,8,5)
BARWA=((206,34,36),(60,128,232),(74,164,58),(166,104,54))
S=512
def farba(cz,f,w): # namalowany znak przyciety do rozmiaru w
    z=_maluj(cz,KOL[f],35); z=z.crop(z.getchannel('A').point(lambda v:255*(v>40)).getbbox()); m=w/max(z.size); return z.resize((round(z.width*m),round(z.height*m)),Image.LANCZOS)
def obrys(im,kol,g,cz):
    q=g+cz+3; m=Image.new('RGBA',(im.width+2*q,im.height+2*q)); m.paste(im,(q,q)); a=m.getchannel('A'); o=Image.new('RGBA',m.size)
    for r,k in((g+cz,N),(g,kol)): b=a.filter(ImageFilter.MaxFilter(2*r+1)).filter(ImageFilter.GaussianBlur(1.6)); w=Image.new('RGBA',m.size,k+(255,)); w.putalpha(b); o.alpha_composite(w)
    o.alpha_composite(m); return o
def grot_f(f): # wskaznik frakcji, ostrzem w gore
    if f==0: # krotki miecz strazy
        o=_Rys(210); o.pol([(500,10),(610,210),(600,640),(400,640),(390,210)]); o.kresk([(505,60),(610,210),(600,640),(510,640)],40,14); o.maz([(500,90),(500,620)],16,16,1); o.maz([(300,680),(700,680)],74,74); o.maz([(500,700),(500,930)],78,78); o.maz([(499,950),(501,950)],120,120)
        for y in(770,830,890): o.maz([(462,y+12),(538,y-10)],15,15,1)
        return [o]
    if f==1: # krysztal magicznej rudy
        o=_Rys(211); o.pol([(500,10),(700,420),(650,820),(500,970),(350,820),(300,420)]); o.maz([(500,30),(470,470),(490,960)],20,18,1); o.maz([(305,425),(470,475),(695,425)],18,18,1); o.kresk([(480,480),(690,430),(645,820),(495,960)],46,16); return [o]
    if f==2: # lisc bagiennego ziela
        o=_Rys(212); o.maz([(500,985),(500,760)],60,50); o.pol([(500,10),(610,190),(700,430),(670,640),(500,840),(330,640),(300,430),(390,190)]); o.maz([(500,90),(500,840)],20,20,1)
        for y in(300,420,540,660): o.maz([(500,y+60),(620,y-30)],16,11,1); o.maz([(500,y+60),(380,y-30)],16,11,1)
        return [o]
    o=_Rys(213,1); o.pol([(520,10),(640,200),(600,300),(720,420),(640,520),(690,640),(560,690),(400,690),(340,470),(390,220)]); o.maz([(505,130),(480,400),(500,640)],24,16,1); o.maz([(330,715),(690,700)],66,60); o.maz([(505,720),(500,985)],90,84) # zebaty noz orkow
    for y in(800,865,925): o.maz([(455,y+12),(548,y-14)],18,15,1)
    return [o]
def runa(f):
    o=_Rys(220+f,f==3); o.pol([(300,20),(700,20),(980,300),(980,700),(700,980),(300,980),(20,700),(20,300)]); R=[(330,95),(670,95),(905,330),(905,670),(670,905),(330,905),(95,670),(95,330),(330,95)]
    for p in zip(R,R[1:]): o.maz(list(p),22,22,1)
    return [o,godlo(f,.62)]
def rog(f):
    o=_Rys(230,f==3); o.maz([(170,120),(300,330),(480,520),(700,600),(860,560)],60,250); o.maz([(880,430),(905,690)],70,70); o.maz([(150,95),(185,140)],86,80)
    for a,b in(((265,340),(345,285)),((370,470),(465,380)),((520,600),(585,470)),((680,690),(705,510))): o.maz([a,b],26,26,1)
    return [o]
def choragiew(f):
    o=_Rys(240+f,f==3); o.maz([(140,20),(140,985)],66,66); o.pol([(170,60),(960,110),(780,350),(950,610),(170,640)]); return [o,przes(godlo(f),-40,-150,.46)]
def mlot(f):
    if f==3: return znaki(3,6)
    return znaki(0,6)
def bron(f):
    if f==0: return [_miecz(56,3).obr(38)]
    if f==1: return [_topor(6).obr(38)]
    if f==2: return [kostur().obr(38)]
    return [ostrze().obr(38)]
def topor(f): return [(ostrze() if f==3 else _topor(8)).obr(-38)]
W_=lambda f,w:farba(grot_f(f),f,w)
def wskaznik(f,w,kol=None,g=11): # czubek w lewym gornym rogu
    k=farba(grot_f(f),f,700).rotate(40,Image.BICUBIC,expand=True); k=k.crop(k.getbbox()); k.thumbnail((w,w),Image.LANCZOS); return obrys(k,kol or BARWA[f],g,6)
def pole(f,sym=None,kol=None,wk=None):
    o=Image.new('RGBA',(S,S)); w=wskaznik(f,290 if sym else 390,wk,15 if wk else 11); o.alpha_composite(w,(0,0))
    if sym: s=obrys(farba(sym,f,320),kol,15,7); s.thumbnail((350,350),Image.LANCZOS); o.alpha_composite(s,(S-s.width-2,S-s.height-2))
    return o
def cel(f):
    k=farba(grot_f(f),f,700).rotate(180); k.thumbnail((190,190),Image.LANCZOS); k=obrys(k,Z,13,6); o=Image.new('RGBA',(S,S))
    for i in range(4): t=Image.new('RGBA',(S,S)); t.alpha_composite(k,(S//2-k.width//2,S//2-34-k.height)); o.alpha_composite(t.rotate(90*i))
    return o
def komplet(f):
    return [pole(f),pole(f,wk=Z),pole(f,wk=(255,120,20) if f==0 else C),pole(f,bron(f),C),pole(f,bron(f),Y),pole(f,mlot(f),Z),pole(f,mlot(f),C),pole(f,topor(f),Z),pole(f,[q.obr(-38) for q in kilof()],Z),pole(f,runa(f),B),pole(f,runa(f),C),cel(f),
        pole(f,rog(f),Z),pole(f,znaki(f,2),Y),pole(f,choragiew(f),Y),pole(f,rog(f),Y)]
if __name__=='__main__':
    from concurrent.futures import ProcessPoolExecutor
    with ProcessPoolExecutor(4) as ex: L=list(ex.map(komplet,range(4)))
    A=Image.new('RGBA',(1024,1024)); V=Image.new('RGB',(16*122,4*122),(74,86,52))
    for f in range(4):
        for i,q in enumerate(L[f]):
            A.paste(q.resize((124,124),Image.LANCZOS),(f%2*512+i%4*128+2,f//2*512+i//4*128+2)); m=q.resize((116,116),Image.LANCZOS); V.paste(m,(i*122+3,f*122+3),m)
    teren.zapisz(A,'RTS_KUR'); V.save('out/b.png'); print('64 kursory')
