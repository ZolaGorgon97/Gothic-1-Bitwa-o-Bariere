# znaki poziomow z przedmiotow gry: stara moneta = 1 poziom, kolo zebate w ksztalcie gwiazdy = 5 poziomow (RTS_POZ, 2 x 128)
import numpy as np
from PIL import Image,ImageFilter
from bud import G,put
from czesci import render
import teren
TLO=None
def znak(n,moc,barwa):
    a=np.array(render(put(G(n),fit=100),512,yaw=0,pit=1.5).convert('RGB'),float); t=a[2,2]; m=(np.abs(a-t).sum(2)>12)
    y,x=np.where(m); a,m=a[y.min():y.max()+1,x.min():x.max()+1],m[y.min():y.max()+1,x.min():x.max()+1]
    g=a.mean(2,keepdims=True); a=np.clip((a*(1-barwa[1])+g*np.array(barwa[0])*barwa[1])*moc,0,255)
    q=Image.fromarray(np.dstack([a,m*255.]).astype(np.uint8),'RGBA').resize((104,104),Image.LANCZOS)
    o=Image.new('RGBA',(128,128)); o.paste(q,(12,12)); al=o.split()[3].filter(ImageFilter.MaxFilter(15)) # ciemny brzeg, zeby znak nie ginal na trawie
    c=Image.new('RGBA',(128,128),(14,8,4,255)); c.putalpha(al); c.alpha_composite(o); return c
if __name__=='__main__':
    im=Image.new('RGBA',(256,128)); im.paste(znak('ITMI_STUFF_OLDCOIN_01',1.45,((1.3,1.0,.35),.25)),(0,0)); im.paste(znak('ITMI_STUFF_GEARWHEEL_01',1.9,((1.45,1.1,.45),.75)),(128,0))
    print(teren.zapisz(im,'RTS_POZ'))
    p=Image.new('RGB',(900,200),(96,104,50)); p.paste(im.resize((400,200)),(0,0),im.resize((400,200)))
    for i,s in enumerate((13,16,22)):
        for l in range(1,11):
            x=430+(l-1)%5*92; y=10+i*62+(l>5)*28; w=0
            for k in range(l//5): c=im.crop((128,0,256,128)).resize((s,s),Image.LANCZOS); p.paste(c,(x+int(w),y),c); w+=s*.95
            for k in range(l%5): c=im.crop((0,0,128,128)).resize((s,s),Image.LANCZOS); p.paste(c,(x+int(w),y),c); w+=s*.62
    p.save('out/a.png')
