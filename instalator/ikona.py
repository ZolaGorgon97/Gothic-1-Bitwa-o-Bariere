# ikona skrotu: kamienny medalion z runami i blaskiem Bariery (grafiki z gry gracza), w srodku obrazek; kazdy rozmiar rysowany osobno
# ikona.py CEL.ico [obrazek.png]; bez obrazka: twierdza Starego Obozu z modeli gry
import sys,numpy as np,zenkit
from PIL import Image,ImageFilter,ImageEnhance
from czesci import tex
N=1024
def gl(a,r): return np.asarray(Image.fromarray((np.clip(a,0,1)*255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(r))).astype(float)/255
def runy():
    t=zenkit.Texture.load(open('out/RTS_RUNY-C.TEX','rb').read()); return np.frombuffer(bytes(t.mipmap_rgba(0)),np.uint8).reshape(t.height,t.width,4)[...,3].astype(float)/255
def tarcza(pas): # pas: szerokosc obreczy z runami (0 = male rozmiary, sama obrecz)
    y,x=np.mgrid[0:N,0:N]; dx,dy=(x-N/2+.5)/(N/2),(y-N/2+.5)/(N/2); r=np.hypot(dx,dy); R0=.985; ob=.05 if pas else .1
    k=tex('MENU_INGAME.TGA')[...,:3]; h,w=k.shape[:2]; k=k[h//5:h*4//5,w//5:w*4//5]; k=np.asarray(Image.fromarray(k).resize((N,N),Image.BICUBIC)).astype(float); k=k/k.mean()
    b=np.clip(1-r/(R0-ob-pas),0,1); c=k*np.array([13,17,26])+(b**.8)[...,None]*np.array([52,112,190])+(b**3)[...,None]*np.array([90,110,80]) # blask Bariery za srodkiem
    def obr(a,b): # metalowa obrecz, swiatlo z lewej z gory
        q=np.clip((r-a)/(b-a),0,1); n=np.cos(np.pi*q); L=np.clip(.52-n*(dx*.6+dy*.8)/np.maximum(r,.01)*-.62,.1,1.3); m=np.clip(np.minimum(r-a,b-r)*N/2/1.5,0,1); return L*(.8+.2*np.sin(np.pi*q)),m
    if pas:
        a,z=R0-ob-pas,R0-ob; q=np.clip((r-a)/pas,0,1); t=runy(); H,W=t.shape; kat=(np.arctan2(dx,-dy)/(2*np.pi)*2)%1; w=t[np.clip(((1-q)*(H-1)).astype(int),0,H-1),(kat*W).astype(int)%W]*(r>a)*(r<z)
        c=np.where(((r>a)&(r<z))[...,None],k*np.array([20,17,15]),c); c+=gl(w,7)[...,None]*np.array([120,62,10])*.9; c=c*(1-w[...,None])+w[...,None]*np.array([246,200,112])
    for a,b in([(R0-ob,R0)]+([(R0-ob-pas-.022,R0-ob-pas)] if pas else [])):
        L,m=obr(a,b); c=c*(1-m[...,None])+m[...,None]*L[...,None]*np.array([188,186,190])*(.75+.25*k/ k.max()*3).clip(.6,1.15)
    A=np.clip((R0-r)*N/2/1.5,0,1); return Image.fromarray(np.dstack([np.clip(c,0,255),A*255]).astype(np.uint8),'RGBA')
def rob(im,n,obraz):
    pas=.15 if n>=96 else 0; t=tarcza(pas)
    if obraz: # obrazek z tlem wypelnia caly srodek medalionu, brzeg przyciemniony
        r=.985-(.05+pas+.022 if pas else .1); m=int(r*N)//2*2; k=.13; w,h=im.size; im=im.convert('RGB').crop((int(w*k),int(h*k),int(w*(1-k)),int(h*(1-k)))).resize((m,m),Image.LANCZOS)
        y,x=np.mgrid[0:m,0:m]; o=np.hypot(x-m/2+.5,y-m/2+.5)/(m/2); q=np.asarray(ImageEnhance.Contrast(im).enhance(1.12)).astype(float)*np.clip(1.12-.75*o**4,0,1.1)[...,None]
        im=Image.fromarray(np.dstack([np.clip(q,0,255),np.clip((1-o)*m/3,0,1)*255]).astype(np.uint8),'RGBA'); t.alpha_composite(im,((N-m)//2,(N-m)//2)); t=t.resize((n,n),Image.LANCZOS); return t if n>=128 else t.filter(ImageFilter.UnsharpMask(.7,90,0))
    im=im.crop(im.getchannel('A').point(lambda v:255*(v>30)).getbbox()); s=im.width/im.height>1.25
    q=(.985 if s else .74 if pas else .84)*N/max(im.size); im=im.resize((round(im.width*q),round(im.height*q)),Image.LANCZOS); a=im.getchannel('A')
    im=ImageEnhance.Contrast(ImageEnhance.Brightness(im).enhance(1.18 if n>64 else 1.4)).enhance(1.12); im.putalpha(a)
    p=((N-im.width)//2,(N-im.height)//2+(N//40 if s else 0)); M=Image.new('L',(N,N)); M.paste(a,p); C=Image.fromarray((gl(np.asarray(M)/255.,22)*225).astype(np.uint8)) # cien
    w=Image.new('RGBA',(N,N)); w.paste((0,0,0,255),(10,18),C); T=t.getchannel('A'); w.putalpha(Image.fromarray(np.minimum(np.asarray(w.getchannel('A')),np.asarray(T)))); t.alpha_composite(w); O=Image.new('RGBA',(N,N)); O.paste(im,p); t.alpha_composite(O)
    t=t.resize((n,n),Image.LANCZOS); return t if n>=128 else t.filter(ImageFilter.UnsharpMask(.7,90,0))
if __name__=='__main__':
    im=Image.open(sys.argv[2] if len(sys.argv)>2 else 'build/ikb_0.png').convert('RGBA'); L=[rob(im,n,len(sys.argv)<3) for n in(256,128,96,64,48,32,24,16)]
    L[0].save(sys.argv[1],sizes=[i.size for i in L],append_images=L[1:])
