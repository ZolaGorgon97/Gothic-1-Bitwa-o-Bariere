# Przewodnicy stad: szary wilk i czarny orkowy pies, z siersci z gry, z czerwonymi oczami -> out/WOL_BODY_V1, DOG_BODY_V1
import numpy as np,zenkit
from PIL import Image
from scena import tex
import teren
OKO={'WOL':(102,142),'DOG':(118,141)} # srodek oka na teksturze 512x512
for n in('WOL','DOG'):
    a=tex(n+'_BODY_V0.TGA')[0]; c=a[...,:3]; l=c@np.array([.3,.59,.11]); mx=c.max(2); nas=(mx-c.min(2))/np.maximum(mx,1)
    k=np.stack([l*.62+10,l*.63+11,l*.66+14],-1) if n=='WOL' else np.stack([l*.20+3,l*.20+3,l*.235+5],-1); zyw=np.clip((nas-.55)/.2,0,1)*np.clip((mx-110)/50,0,1); jas=np.clip((l-185)/40,0,1) # oczy, pysk i zeby zostaja
    m=np.maximum(zyw,jas)[...,None]; b=k*(1-m)+c*.8*m
    y,x=np.mgrid[0:a.shape[0],0:a.shape[1]]; r=np.hypot((x-OKO[n][0])/1.15,y-OKO[n][1]); e=np.clip((10.5-r)/2.5,0,1)[...,None]; ja=np.clip(l/170,.0,1)[...,None] # czerwone oko: ksztalt i blik z oryginalu
    b=b*(1-e)+(np.array([205,14,6])+np.array([50,60,30])*ja)*e; h=np.exp(-(r/17)**2)[...,None]*(1-e); b=b+np.array([95,6,2])*h; o=np.dstack([b,a[...,3]]); teren.zapisz(Image.fromarray(np.clip(o,0,255).astype(np.uint8),'RGBA'),n+'_BODY_V1'); print(n,a.shape,'zostaje %.1f%%'%(100*m.mean()))
    q=lambda t:np.asarray(Image.fromarray(t.clip(0,255).astype(np.uint8)).crop((60,100,180,190)).resize((960,720)))
    Image.fromarray(np.hstack([q(c),q(o[...,:3])]).clip(0,255).astype(np.uint8)).save('out/przew_%s.png'%n)
