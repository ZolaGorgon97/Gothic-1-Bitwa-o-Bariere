# Kajdany na skorze trolli orkow: wariant V1 tekstury trolla z zelazna obrecza na nadgarstku i zwojem lancucha (tekstury Gothica).
# Dolny lewy rog TRO_BODY (u 0-.5, v .8-.99) to przedramie; nic innego z niego nie korzysta.
import numpy as np
from PIL import Image,ImageFilter
import teren
from czesci import tex
def T(n): q=tex(n); return q.convert('RGBA') if isinstance(q,Image.Image) else Image.fromarray(np.asarray(q).astype(np.uint8)).convert('RGBA')
S=1024; W=528
def zelazo(h): # wypukla obrecz: ciemne zelazo, jasniejszy srodek, ranty i nity
    m=np.asarray(T('MOMEMETALS01.TGA').convert('L').resize((256,256),Image.LANCZOS)).astype(float); m=(m-m.mean())/(m.std()+1e-6); m=np.tile(m,(1,3))[:h,:W]; y,x=np.mgrid[0:h,0:W]; t=y/(h-1)
    l=74+13*m+46*np.exp(-((t-.36)/.13)**2)-34*np.exp(-((t-.80)/.16)**2)
    for r in(0,h-13): k=(y>=r)&(y<r+13); q=(y-r)/12; l=np.where(k,58+70*np.clip(1-abs(q-.3)*2.4,0,1)+8*m,l)
    for r in(13,h-15): l=np.where((y>=r)&(y<r+3),14,l)
    for cx in range(33,W,66):
        d=np.hypot(x-cx,y-h/2); l=np.where(d<11,30,l); l=np.where(d<9,96+60*np.clip(1-np.hypot(x-cx+3,y-h/2+3)/8,0,1)-20*np.clip((y-h/2)/9,0,1),l)
    return np.clip(np.stack([l*1.0,l*.97,l*.92],-1),0,255)
def lancuch(): # pozioma tasma lancucha z tekstury gry
    c=T('MOMECHAIN02.TGA'); a=np.asarray(c.getchannel('A')); c=c.rotate(90,expand=True) if c.height>=c.width else c; b=c.getbbox(); return c.crop((0,b[1],c.width,b[3]))
if __name__=='__main__':
    im=T('TRO_BODY_V0.TGA').convert('RGB').resize((S,S),Image.LANCZOS); o=np.asarray(im).astype(float); h=88; y0=S-10-h
    cie=np.zeros((S,S)); cie[y0-8:y0+h,0:W]=1; cie=np.asarray(Image.fromarray((cie*255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(9))).astype(float)/255; o*=(1-.65*cie)[...,None]
    im=Image.fromarray(o.clip(0,255).astype(np.uint8)); ob=zelazo(h); im.paste(Image.fromarray(ob.astype(np.uint8)),(0,y0)); im.paste(im.crop((0,S-14,W,S-10)).resize((W,10)),(0,S-10))
    l=lancuch(); g=l.getbbox(); l=l.crop(g).rotate(90,expand=True); pel=l.resize((60,42),Image.LANCZOS); bok=l.resize((44,15),Image.LANCZOS); t=Image.new('RGBA',(W,54)) # ogniwa na przemian plasko i bokiem
    for x in range(0,W,66): t.alpha_composite(pel,(x,6)) if x+60<=W else None
    for x in range(-22,W,66): q=Image.new('RGBA',(W+200,54)); q.paste(bok,(x+107,20)); t.alpha_composite(q.crop((100,0,100+W,54)))
    for y in(y0-60,):
        m=Image.new('L',(S,S)); m.paste(t.getchannel('A'),(0,y+5)); im.paste((10,7,5),(0,0),m.filter(ImageFilter.GaussianBlur(4))); a=np.asarray(t).astype(float); a[...,:3]=np.clip(a[...,:3]*1.35+12,0,255); t=Image.fromarray(a.astype(np.uint8)); im.paste(t,(0,y),t)
    teren.zapisz(im.convert('RGBA'),'TRO_BODY_V1'); teren.zapisz(T('TRO_ARMS_V0.TGA').convert('RGBA'),'TRO_ARMS_V1'); im.crop((0,700,560,1024)).resize((1120,648)).save('out/b.png'); print('kajdany')
