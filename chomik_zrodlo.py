# Bestia ZOLA, krok autora: z awatara (E:/Claude/HamsterVTuber) robi src/chomik.npz: siatke z chomik_blender.py i gotowe tekstury
import numpy as np
from PIL import Image,ImageFilter
T='E:/Claude/HamsterVTuber/textures/'
def brud(im,w,h,sd): # stonowane barwy, ciemniejszy dol i ziarno jak na teksturach z 2001 roku
    a=np.asarray(im.resize((w,h),Image.LANCZOS),np.float32); r=np.random.default_rng(sd); g=a.mean(2,keepdims=True); a=g+(a-g)*.66
    n=lambda s:np.asarray(Image.fromarray((r.random((max(2,h//s),max(2,w//s)))*255).astype(np.uint8)).resize((w,h),Image.BICUBIC),np.float32)[...,None]/255-.5
    a=a*np.array([.58,.56,.53],np.float32)*(1+.45*n(28)+.45*n(9)+.34*n(3))
    return Image.fromarray(np.clip(a,0,255).astype(np.uint8)).filter(ImageFilter.UnsharpMask(1.2,90,2))
def lapy_(im): # tlo rysunku wokol lap i uszu na kolor skory lub futra, zeby uproszczona siatka nie lapala ciemnych plam
    a=np.asarray(im).copy()
    for x0,y0,x1,y1,st in((830,4,1486,250,.45),(4,320,632,550,.45),(1076,320,1324,510,.45),(4,554,732,744,.45),(375,4,828,250,0)):
        c=a[y0:y1,x0:x1].astype(np.float32); c0=c.max(2,keepdims=True)<(105 if st else 95); m=Image.fromarray((c0[...,0]*255).astype(np.uint8)).filter(ImageFilter.MaxFilter(5)); m=np.asarray(m,np.float32)[...,None]/255
        w=1-m; f=c*w; sz=w.copy(); wyn=f.copy(); wag=(w>0).astype(np.float32)
        for r in(4,10,24,60): # coraz szersza srednia z jasnych miejsc
            def bl(q): # srednia z okna przez sumy narastajace
                for o in(0,1):
                    z=np.concatenate([np.zeros_like(q.take([0],o)),q.cumsum(o,dtype=np.float64)],o); i=np.arange(q.shape[o]); q=((z.take(np.minimum(i+r+1,q.shape[o]),o)-z.take(np.maximum(i-r,0),o))/(2*r+1)).astype(np.float32)
                return q
            n=bl(sz); d=np.where(n>.02,bl(f)/np.maximum(n,.02),0); u=(wag==0)&(n>.02); wyn=np.where(u,d,wyn); wag=np.where(u,1,wag)
        wyn=np.where(wag>0,wyn,f.sum((0,1))/max(1,sz.sum())); k=m*(1-st*c0); a[y0:y1,x0:x1]=np.clip(c*(1-k)+wyn*k,0,255).astype(np.uint8)
    return Image.fromarray(a)
if __name__=='__main__':
    O=dict(np.load('dane/chomik.npz'))
    for a,b,w,h in(('hamster_body_lines','RTS_CHOMIK',512,256),('hamster_parts','RTS_CHOMIC',512,256)):
        im=Image.open(T+a+'.png').convert('RGB'); im=brud(lapy_(im) if b=='RTS_CHOMIC' else im,w,h,len(b)); im.save('build/'+b+'.png'); O[b]=np.asarray(im)
    im=Image.open('E:/Claude/HamsterVTuber/previews/1_neutral.png').convert('RGB'); w,h=im.size; q=int(w*.94); im=im.crop(((w-q)//2,int(h*.03),(w+q)//2,int(h*.03)+q)).resize((128,128),Image.LANCZOS)
    a=np.asarray(im,np.float32); t=np.clip((a.min(2,keepdims=True)-235)/20,0,1); a=a*np.array([.85,.8,.74])*(1-t)+np.array([52,34,24])*t;
    O['RTS_CHOMI']=a.astype(np.uint8); np.savez_compressed('src/chomik.npz',**O)
