# Obrazek startowy 500x200 (okienko "loading" Gothica): twarz Sniacego z jego modelu w grze, logo Gothic z gry i tytul moda -> out/start0-4.jpg
import sys,math,numpy as np
from PIL import Image,ImageDraw,ImageFilter,ImageFont
from scena import *
import wyglad,tytul
NAP=[('BITWA','O BARIERĘ'),('BATTLE FOR','THE BARRIER'),('KAMPF UM','DIE BARRIERE'),('БИТВА','ЗА БАРЬЕР'),('БИТВА',"ЗА БАР’ЄР")]
def twarz(W,H,kat=.30,dal=430,fov=.62,sx=0,sy=0):
    wyglad.NOWE=['SLEEPER']; g=postac(wyglad.wczytaj()['SLEEPER'],'S_FISTRUN',0,czesc='HEAD|JAW'); q=g.P.reshape(-1,3); s=(q.min(0)+q.max(0))/2; print('glowa',q.min(0),q.max(0))
    k=Kamera(s+np.array([math.sin(kat)*dal,-20,math.cos(kat)*dal]),s,fov,W,H,sx,sy); zb,t,b=raster(g,k); I,p,n,v,kol=powierzchnia(g,k,zb,t,b)
    N=lambda *a:np.array(a,float)/np.linalg.norm(a)
    E=np.array([.05,.055,.06])*(1+.5*n[:,1])[:,None]+np.clip(n@N(.75,.55,.5),0,1)[:,None]**1.2*np.array([.62,.66,.74])+np.clip(n@N(-.5,-.55,.55),0,1)[:,None]*np.array([.95,.26,.07])+(np.clip(1+(n*v).sum(1),0,1)**3)[:,None]*np.array([.55,.14,.05])
    o=np.zeros((W*H,3)); a=np.zeros(W*H); o[I]=kol*E*3.0; a[I]=1; return o.reshape(H,W,3),a.reshape(H,W),k,s
def zloz(i,c,a):
    W,H=1500,600; rn=np.random.default_rng(3)
    y,x=np.mgrid[0:H,0:W]; sz=tytul.szum(H,W,rn,(160,80,40,20)); t=np.exp(-(((x-300)/420)**2+((y-330)/300)**2))
    tl=(np.array([26,3,2])*(1+.35*sz)[...,None]+np.array([95,20,6])*(t*(1+.25*sz))[...,None]).clip(0,255)*np.clip(1.15-.5*(y/H),0,1)[...,None]
    f=(c/(c+.75)*1.35).clip(0,1)**(1/2.0)*255; f*=np.clip(1.12-.45*np.clip((y/H-.55)/.45,0,1),0,1)[...,None]; f*=np.clip(1-.72*np.clip((x-470)/170,0,1),0,1)[...,None]; tl=tl*(1-a[...,None])+f*a[...,None]
    im=Image.fromarray(tl.clip(0,255).astype(np.uint8)).convert('RGBA')
    # logo GOTHIC z menu gry
    g=Image.fromarray(np.dstack([tex('MENU_GOTHIC.TGA')[0]]).clip(0,255).astype(np.uint8)); g=g if g.mode=='RGBA' else g.convert('RGBA'); g=g.crop(g.getchannel('A').point(lambda v:255 if v>20 else 0).getbbox()); gh=round(850*g.height/g.width); g=g.resize((850,gh),Image.LANCZOS); al=g.getchannel('A')
    cn=Image.new('RGBA',(W,H)); cn.paste((0,0,0,255),(622,30),al); im.alpha_composite(cn.filter(ImageFilter.GaussianBlur(12))); im.alpha_composite(cn.filter(ImageFilter.GaussianBlur(5)))
    e=np.asarray(g).astype(float); e[...,:3]=(e[...,:3]*1.15).clip(0,255); im.alpha_composite(Image.fromarray(e.astype(np.uint8),'RGBA'),(622,30))
    w=NAP[i]; Y=300
    for t_ in w:
        q=tytul.zrob(i,t_); q=q.crop(q.getbbox()); k=min(810/q.width,(128 if len(w)>1 else 170)/ (470*.62)); k=min(k,132/q.height) ; q=q.resize((round(q.width*k),round(q.height*k)),Image.LANCZOS)
        e=np.asarray(q).astype(float); e[...,:3]=(e[...,:3]*np.array([1.35,1.2,1.05])+np.array([14,4,2])).clip(0,255); q=Image.fromarray(e.astype(np.uint8),'RGBA')
        im.alpha_composite(q,(1048-q.width//2,Y)); Y+=140
    im=im.convert('RGB').resize((500,200),Image.LANCZOS).filter(ImageFilter.UnsharpMask(.6,60,1))
    d=ImageDraw.Draw(im); d.rectangle((0,0,499,199),outline=(122,32,20)); d.rectangle((1,1,498,198),outline=(60,12,8)); return im
if __name__=='__main__':
    c,a,k,s=twarz(1500,600,.26,430,.98,-.315,.02)
    for i in range(5): zloz(i,c,a).save('out/start%d.jpg'%i,quality=95,subsampling=0)
    o=Image.new('RGB',(1520,620),(90,90,90))
    for i in range(5): o.paste(Image.open('out/start%d.jpg'%i),(i%3*510,i//3*210))
    o.save('out/a.png'); Image.open('out/start0.jpg').resize((1000,400),Image.LANCZOS).save('out/b.png')
