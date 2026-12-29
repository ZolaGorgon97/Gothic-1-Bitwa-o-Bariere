# Flaga osady: niska, z trojkatnym proporcem i znakiem runy zamiast godla obozu (osady nie mozna zamienic w twierdze). Znak pochodzi z runy ITAR_RUNE_42.
import numpy as np
from PIL import Image,ImageFilter
import teren,baner,gen
from bud import *
def znak(w): # znak z runy ITAR_RUNE_42 (tekstura ITARRUNES), bez kolka i ramki, kremowa farba jak godla na flagach
    import czesci
    t=Image.fromarray(czesci.tex('ITARRUNES')).convert('RGB'); k=t.width//8; c=t.crop((7*k,3*k,8*k,4*k)).resize((640,640),Image.BICUBIC)
    a=np.asarray(c,float); y,x=np.mgrid[0:640,0:640]; j=a[...,:2].min(-1)-a[...,2]*.4; j[np.hypot(x-320,y-320)>208]=0 # zolty, tylko wewnatrz kolka
    m=np.asarray(Image.fromarray(j.clip(0,255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(9)),float); m=np.clip((m-88)/14+.5,0,1)
    l=np.asarray(Image.fromarray(a.max(-1).clip(0,255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(3)),float); l=np.clip((l-60)*.75+110,0,255)[...,None]/255*np.array([238,226,196])
    q=Image.fromarray(l.clip(0,255).astype(np.uint8)).convert('RGBA'); q.putalpha(Image.fromarray((m*255).astype(np.uint8))); q=q.crop(Image.fromarray(((m>.3)*255).astype(np.uint8)).getbbox()); return q.resize((w,round(q.height*w/q.width)),Image.LANCZOS)
def proporzec(f): # plotno obozu bez godla, uciete w trojkat; znak w szerszej czesci
    c=[(176,22,26),(44,92,176),(58,120,46),(122,80,46),(150,146,136)][f]; t=baner.wlasne(c,256,256,2); im,al=t if isinstance(t,tuple) else (t.convert('RGB'),t.getchannel('A'))
    im=im.convert('RGB').resize((256,256)); y,x=np.mgrid[0:256,0:256]; m=np.clip((122-4*np.sin(x/19.)*(x/256)-np.abs(y-128)-x*.40)/3,0,1); al=Image.fromarray((m*255).astype(np.uint8))
    e=np.asarray(al.filter(ImageFilter.GaussianBlur(5)),float)/255; b=np.asarray(im,float)*(.45+.55*np.clip((e-.5)*3,0,1))[...,None]; im=Image.fromarray(b.clip(0,255).astype(np.uint8))
    z=znak(142); M=Image.new('L',(256,256)); M.paste(z.getchannel('A'),(14,128-z.height//2)); k=M.filter(ImageFilter.MaxFilter(9)); im.paste((20,12,8),(0,0),k.filter(ImageFilter.GaussianBlur(1.5))); im.paste(z.convert('RGB'),(14,128-z.height//2),z.getchannel('A'))
    im=im.convert('RGBA'); im.putalpha(al); return im
def flaga(f):
    b=gen.M(); W=gen.WD; b.frus(W,0,-60,0,10,6,560,8); b.frus(W,0,500,0,11,11,12,8); b.frus(W,0,512,0,13,0,46,6); N=7
    P=lambda i,j:(6+i*250/N,485-j*230,14*np.sin(i/N*4.2)*(.25+i/N)); n='RTS_OSB%d'%f
    for i in range(N):
        A,B,C_,D=[(P(i+a,j),((i+a)/N,1-j)) for a,j in((0,1),(1,1),(1,0),(0,0))]
        for t in((A,B,C_),(A,C_,D)): b.tri(n,*[tuple(map(tuple,q)) for q in zip(*t)])
        for t in((B,A,D),(B,D,C_)): b.tri(n,*[tuple(map(tuple,q)) for q in zip(*t)])
    for m,x,z,s,a in(('MIN_LOB_STONE_V2_30',-40,14,110,10),('MIN_LOB_STONE_V2_30',36,20,95,120),('MIN_LOB_STONE_V2_30',4,-40,100,230)):
        for p,u,t in g(m,1,x,z,a,-22,s): b.tri(t,tuple(map(tuple,np.asarray(p))),tuple(map(tuple,np.asarray(u))))
    b.write('RTS_OS%d'%f)
if __name__=='__main__':
    im=Image.new('RGB',(5*270,280),(70,80,60))
    for f in range(5): t=proporzec(f); teren.zapisz(t,'RTS_OSB%d'%f); im.paste(t,(f*270+8,12),t); flaga(f)
    im.save('out/b.png')
