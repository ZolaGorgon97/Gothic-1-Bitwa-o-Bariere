# ikona_moda.py: robi GothicRTS.ico z out/ikona_zrodlo.png (biale tlo -> przezroczyste)
import numpy as np
from PIL import Image, ImageDraw, ImageFilter
a=np.asarray(Image.open('out/ikona_zrodlo.png').convert('RGB')).astype(float); mn=a.min(2)
m=Image.fromarray(np.where(mn>190,255,0).astype('uint8')); w,h=m.size
b=Image.new('L',(w+2,h+2),255); b.paste(m,(1,1)); ImageDraw.floodfill(b,(0,0),128)
tlo=Image.fromarray(np.where(np.asarray(b)[1:-1,1:-1]==128,255,0).astype('uint8'))
kraw=np.asarray(tlo.filter(ImageFilter.MaxFilter(5)))>0
al=np.where(kraw,np.clip(1-mn/255,0,1),1.0); al=np.where(al<.04,0,al)
rgb=np.where(al[...,None]>0,(a-255*(1-al[...,None]))/np.maximum(al[...,None],.01),0).clip(0,255)
im=Image.fromarray(np.dstack([rgb,al*255]).astype('uint8'),'RGBA'); im=im.crop(im.getchannel('A').point(lambda v:255*(v>30)).getbbox())
n=max(im.size); q=Image.new('RGBA',(n,n)); q.paste(im,((n-im.width)//2,(n-im.height)//2))
d=Image.new('RGBA',(1024,1024),(24,26,32,255)); t=q.resize((900,900),Image.LANCZOS); d.alpha_composite(t,(62,62)); d.convert('RGB').save('Ikona do Discorda.png')
q=q.resize((256,256),Image.LANCZOS); q.save('out/GothicRTS.ico',sizes=[(k,k) for k in(16,32,48,64,128,256)])
p=Image.new('RGB',(900,300),(30,60,100)); ImageDraw.Draw(p).rectangle((450,0,900,300),fill=(235,235,235))
for X in(0,450):
    x=X+10
    for k in(256,64,48,32):
        t=q.resize((k,k),Image.LANCZOS); p.paste(t,(x,20) if k==256 else (X+290,20+{64:0,48:80,32:140}[k]),t)
p.save('out/a.png')
