# Znaki miejsc na mapie kampanii: kamienna plytka z gry i symbol z oryginalnych tekstur Gothica (runy, znak Sniacego,
# pentagram). Atlas RTS_KAMP: 8x4 pola po 128; 0-18 miejsca w kolejnosci KM_, 19-22 frakcje, 23 cytadela.
import numpy as np,czesci,teren
from PIL import Image,ImageFilter
def tx(n): return czesci.tex(n+'.TGA')[...,:3].astype(float)
R=tx('ITARRUNES')
def runa(w,k): # symbol z runy bez pierscienia: samo wnetrze pola
    c=R[w*64:w*64+64,k*64:k*64+64].max(2); y,x=np.mgrid[0:64,0:64]-31.5; r=np.hypot(x,y)
    return (c*np.clip((25.5-r)/2,0,1))[7:57,7:57]
def znak(n,x0=0,y0=0,x1=None,y1=None,neg=0):
    a=tx(n)[y0:y1,x0:x1]; return (a.max(2)-a.min(2)*neg).clip(0)
def pent(): # linie pentagramu sa ciemne, wiec odwrocone
    a=255-tx('MODERUNE03').max(2); y,x=np.mgrid[0:64,0:64]; return (a*np.clip((24-np.hypot(x-32,(y-28)))/2,0,1)-60).clip(0)[6:52,8:56]
def ryt(n): # znak wykuty w kamiennej plytce: jasniejszy od otoczenia
    a=tx(n).mean(2); b=np.asarray(Image.fromarray(a.astype(np.uint8)).filter(ImageFilter.GaussianBlur(14)),float); d=np.abs(a-b)
    y,x=np.mgrid[0:a.shape[0],0:a.shape[1]]/(a.shape[0]/2)-1; return d*np.clip((.7-np.hypot(x*1.1,y))*8,0,1)
SN=lambda:znak('OTWASYMBOL',neg=1.6); PENT=lambda:pent()
S=[lambda:runa(5,2),lambda:runa(4,4),lambda:runa(2,0),lambda:runa(4,1),lambda:runa(3,7),lambda:runa(3,2),lambda:runa(4,3),lambda:runa(4,5),PENT,SN,
   lambda:runa(2,5),lambda:runa(5,0),lambda:ryt('NCODWATILERUNE01'),lambda:ryt('NCODWATILERUNE02'),lambda:runa(1,7),lambda:runa(1,6),lambda:runa(0,1),lambda:runa(1,3),lambda:runa(1,4),
   lambda:runa(3,2),lambda:runa(2,5),SN,lambda:runa(1,4),lambda:R[3*64:4*64,4*64:5*64].max(2)[4:60,4:60]]
BAR=[(235,92,58),(112,172,240),(150,205,96),(226,186,92)] # Stary, Nowy, Bagno, orkowie
FR=[0,1,0,1,0,0,0,3,2,2,1,1,1,3,3,3,2,3,3,0,1,2,3,0]
def plytka(i,N=128):
    k=tx('NCODWATILERUNE0%d'%(i%3+1)); k=np.asarray(Image.fromarray(k.astype(np.uint8)).resize((N,N),Image.LANCZOS),float)
    y,x=np.mgrid[0:N,0:N]; d=np.minimum(np.minimum(x,N-1-x),np.minimum(y,N-1-y))
    s=np.roll(k,N//2,0)[:, ::-1]; w=np.clip((d-15)/5,0,1)[...,None]; sz=np.asarray(Image.fromarray(k.astype(np.uint8)).filter(ImageFilter.GaussianBlur(9)),float)
    zi=(s-np.asarray(Image.fromarray(s.astype(np.uint8)).filter(ImageFilter.GaussianBlur(5)),float))*.6
    t=k*1.15*(1-w)+(sz*.42+zi*.5)*w; t*=np.interp(d,[0,2,5,13,17,22],[.3,.8,1.15,1,.45,1])[...,None] # wglebienie
    g=S[i](); g=g/np.percentile(g[g>8],96); g=np.asarray(Image.fromarray((g.clip(0,1)*255).astype(np.uint8)).resize((96,96),Image.LANCZOS),float)/255
    m=np.zeros((N,N)); m[16:112,16:112]=np.clip((g-.12)/.7,0,1)
    c=np.asarray(Image.fromarray((m*255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(3)),float)/255; t*=1-.6*np.roll(np.roll(c,2,0),2,1)[...,None]
    b=np.array(BAR[FR[i]],float); t=t*(1-m[...,None])+(b*(.55+.45*m[...,None])+60*np.clip(m-.75,0,1)[...,None])*m[...,None]
    return np.dstack([t.clip(0,255),np.full((N,N),255.)]).astype(np.uint8)
if __name__=='__main__':
    A=Image.new('RGBA',(1024,512),(0,0,0,255))
    for i in range(len(S)): A.paste(Image.fromarray(plytka(i),'RGBA'),(i%8*128,i//8*128))
    teren.zapisz(A,'RTS_KAMP'); o=A.convert('RGB').resize((1536,768)); o.paste(A.convert('RGB').resize((400,200),Image.LANCZOS),(1130,560)); o.save('out/b.png')
