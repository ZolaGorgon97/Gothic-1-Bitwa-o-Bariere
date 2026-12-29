# Podtytul moda w stylu logo Gothic (grube kamienne wersaliki, jasna faza, ciemny srodek) -> out/RTS_TYT0-4; bez grafiki z AI
import sys,numpy as np
from PIL import Image,ImageDraw,ImageFont,ImageFilter,ImageChops
import teren,gen
NAP=['BITWA O BARIERĘ','BATTLE FOR THE BARRIER','KAMPF UM DIE BARRIERE','БИТВА ЗА БАРЬЕР',"БИТВА ЗА БАР’ЄР"]
POD=['AŻ RUNĄ MURY','UNTIL THE WALLS FALL','BIS DIE MAUERN FALLEN','ПОКА НЕ РУХНУТ СТЕНЫ','ПОКИ НЕ ВПАДУТЬ МУРИ'] # nazwa wersji, drugi wiersz
F1=ImageFont.truetype('C:/Windows/Fonts/palab.ttf',330); F2=ImageFont.truetype('C:/Windows/Fonts/palab.ttf',272)
def maska(n):
    x=70; L=[]; po=1
    for c in n:
        if c==' ': x+=95; po=1; continue
        F=F1 if po else F2; po=0; L.append((c,F,x)); x+=F.getlength(c)+17
    im=Image.new('L',(int(x)+60,470)); d=ImageDraw.Draw(im)
    for c,F,q in L: d.text((q,330),c,font=F,fill=255,anchor='ls')
    im=gen.maks(im,13); a=im
    for _ in range(3): a=a.filter(ImageFilter.MaxFilter(3))
    return ImageChops.lighter(im,ImageChops.darker(a,im.filter(ImageFilter.GaussianBlur(3)).point(lambda v:255 if v>70 else 0)))
def szum(h,w,r,K,w0=.72):
    z=np.zeros((h,w)); a=1
    for k in K: z+=a*np.asarray(Image.fromarray((r.random((h//k+3,w//k+3))*255).astype(np.uint8)).resize((w,h),Image.BICUBIC))/255; a*=w0
    return (z-z.mean())/z.std()
def odl(ins,R): # odleglosc od krawedzi, dokladnie do R
    h,w=ins.shape; B=(R+1)**2; o=np.pad(~ins,R,constant_values=True); v=np.full((h,w+2*R),B); d=np.full((h,w),B) # najpierw w pionie, potem w poziomie
    for y in range(-R,R+1): v[o[R+y:R+y+h]]=np.minimum(v[o[R+y:R+y+h]],y*y)
    for x in range(-R,R+1): d=np.minimum(d,v[:,R+x:R+x+w]+x*x)
    return np.where(ins,np.where(d<=R*R,d,B)**.5,0)
def zrob(i,n):
    r=np.random.default_rng(7+i); m=maska(n); a=np.asarray(m)/255.; h,w=a.shape; g=szum(h,w,r,(40,20,10,5)); s=szum(h,w,r,(7,3,2),.9)
    wyr=np.clip(szum(h,w,r,(26,13,6))-1.75,0,1)*13; a=np.where(odl(a>.5,14)>wyr,a,0) # drobne wyszczerbienia brzegu
    a=np.asarray(Image.fromarray((a*255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(1.2)))/255.; ins=a>.5; B=13; d=odl(ins,20)
    H=np.minimum(d,B); H=sum(np.roll(np.roll(H,y,0),x,1) for y in range(-2,3) for x in range(-2,3))/25; gy,gx=np.gradient(H); L=np.clip(gx*.6+gy*.8,-1,1) # swiatlo z gory z lewej
    y=np.linspace(0,1,h)[:,None]; f=np.clip(.60+L*.42+g*.07+s*.09,.12,1.15)[...,None]*(np.array([214,216,214])*(1-y[...,None]*.5)+np.array([150,172,206])*y[...,None]*.5)
    p=np.clip(.80+g*.20+s*.16,.25,1.7)[...,None]*(np.array([42,52,46])*(1-y[...,None])+np.array([34,46,76])*y[...,None]); p+=np.clip(s-1.5,0,1)[...,None]*60
    t=np.clip((d-B+g*.8)/1.5,0,1)[...,None]; c=f*(1-t)+p*t; c*=(1-.72*np.exp(-((d-B-1.5)/2.2)**2)*ins)[...,None]; c*=(1-.55*np.clip(1-d/3,0,1))[...,None]
    sh=np.asarray(Image.fromarray((a*255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(10)))/255.; sh=np.clip(np.roll(np.roll(sh,11,0),9,1)*1.25,0,.9)
    A=a+(1-a)*sh; return Image.fromarray(np.dstack([np.clip(c*(a/np.maximum(A,1e-3))[...,None],0,255),A*255]).astype(np.uint8),'RGBA')
if __name__=='__main__':
    pod=Image.new('RGBA',(1024,1280),(24,30,26,255))
    for i,n in enumerate(NAP):
        o=Image.new('RGBA',(1024,256)); y=0
        for t,sz,wy in((n,1024,152),(POD[i],800,100)): # oba wiersze przyciete do liter i cienia
            q=zrob(i,t); q=q.crop(q.getbbox()); k=min(sz/q.width,wy/q.height); q=q.resize((round(q.width*k),round(q.height*k)),Image.LANCZOS); o.alpha_composite(q,((1024-q.width)//2,y)); y+=q.height+4
        o.save('out/tyt%d.png'%i); teren.zapisz(o,'RTS_TYT%d'%i); pod.alpha_composite(o,(0,i*256)); print(i,q.size,y)
    pod.convert('RGB').save('out/b.png')
