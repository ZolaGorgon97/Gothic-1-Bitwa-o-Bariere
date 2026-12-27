# tekstury wiazek, smug i fal uderzeniowych: grafiki czarow z Gothica z czarnym tlem zamienionym na przezroczystosc
import numpy as np
from PIL import Image
from czesci import tex
import teren
def z(n,cel,w,h,obr=0,k=1.,bialy=0):
    im=Image.fromarray(tex(n+'.TGA')).convert('RGB')
    if obr: im=im.rotate(90,expand=True)
    a=np.asarray(im.resize((w,h),Image.BICUBIC)).astype(float); l=a.max(-1); c=np.where(l[...,None]>8,a*255/np.maximum(l,1)[...,None],255)
    if bialy: c=np.full_like(a,255)
    teren.zapisz(Image.fromarray(np.dstack([np.clip(c,0,255),np.clip(l*k,0,255)]).astype(np.uint8),'RGBA'),cel)
z('XBEAM3','RTS_WIAZ',256,64,1,1.1,1); z('ZBEAM5','RTS_SMUG',64,64,1,1.1,1); z('LIGHTNING_BIG_A0','RTS_BLYS',256,128,0,1.3); z('MAGICDUMMY_2','RTS_FALA',256,256,0,1.2,1); z('SIMPLEGLOW','RTS_ZAR',128,128,0,1.7,1)
print('wiazki ok')
