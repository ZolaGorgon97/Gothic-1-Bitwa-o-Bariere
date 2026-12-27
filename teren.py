# Teren frakcji wokol kwatery: jedna duza tekstura 1024 z postrzepionym brzegiem, zlozona z tekstur ziemi Gothica
import math,numpy as np
from PIL import Image,ImageFilter
from czesci import tex
import io,struct,gen
N,CM=1024,4200 # px, cm
yy,xx=np.mgrid[0:N,0:N]; X=(xx+.5)/N*CM-CM/2; Z=(yy+.5)/N*CM-CM/2; R=np.hypot(X,Z)
def szum(cm,sd,okt=4): # 0..1, kilka oktaw
    r=np.random.default_rng(sd); o=np.zeros((N,N)); w=0; a=1.
    for k in range(okt):
        n=max(2,int(CM/cm*2**k)); q=Image.fromarray(r.random((n+1,n+1)).astype(np.float32)).resize((N,N),Image.BICUBIC); o+=a*np.asarray(q); w+=a; a*=.55
    o/=w; return (o-o.min())/(o.max()-o.min())
def kaf(n,cm=900,jas=1.):
    im=Image.fromarray(tex(n+'.TGA')).convert('RGB'); k=max(8,int(round(N/CM*cm))); a=np.asarray(im.resize((k,k),Image.LANCZOS),float); return a[yy%k,xx%k]*jas
def st(v,a,b): t=np.clip((v-a)/(b-a),0,1); return (t*t*(3-2*t))[...,None]
def mix(a,b,m): return a*(1-m)+b*m
def droga(ka,sz,sd): # wydeptana sciezka od kwatery na zewnatrz
    k=math.radians(ka); l=X*math.cos(k)+Z*math.sin(k); p=-X*math.sin(k)+Z*math.cos(k)+(szum(900,sd,2)-.5)*420; return st(-abs(p)+(l<0)*-9999.,-sz,-sz*.45)
def frakcja(f):
    s1,s2=szum(700,10+f),szum(260,20+f)
    if f==0: # Stary Oboz: ubita ziemia i piach, bruk przy zamku, trakt od bramy
        c=mix(kaf('OCODFLLIGHTGROUNDLI'),kaf('OCODFLSAND'),st(s1-(R-900)/2600,.3,.6)); c=mix(c,kaf('OCODFLSAND',700,1.08),droga(225,330,7)); c=mix(c,kaf('OCODFLROUGHSTONE',500,1.25),st(s2*420-(R-640),0,260)); c=mix(c,kaf('OCODFLSTONEFLOORMI',620,1.1),st(s1*500-(R-430),60,200))
    if f==1: # Nowy Oboz: szara skala, spekany kamien, kamieniste bloto na skraju
        c=mix(kaf('NCODFLGREY01LI'),kaf('NCODFLGREY04',1000),st(s1,.42,.58)); c=mix(c,kaf('NCODFLDIRT',800),st(s2,.6,.72)); c=mix(c,kaf('NCODWASTONEMUD',800),st(s2*700+R,1500,1850))
    if f==2: # Bagno: ciemne torfowisko, korzenie, kaluze czarnej wody
        c=mix(kaf('PCODFLSWAMP01',900,1.05),kaf('PCODFLSWAMP02',1000,1.1),st(s1,.4,.6)); c=mix(c,kaf('PCODFLTREE01',700),st(s2*300-(R-560),0,200))
        w=np.where(R>760,s2*.6+s1*.4,0); c=mix(c,c*.45,st(w,.55,.61)); wo=kaf('SWAMP_A0',800)*1.5+np.array([10,24,20]); c=mix(c,wo,st(w,.6,.63))
    if f==3: # Orkowie: jalowa brunatna ziemia, spieczony kamien, pogorzeliska z zarem
        c=mix(kaf('ORKODFLFLOOR01',900,1.25),kaf('ORKODFLFLOORWAY06',900,.85),st(s1,.5,.68)); c=mix(c,kaf('ORKODFLTRFLOOR07',800),st(s2*500-(R-600),40,220)); w=np.where(R>800,s2,0); c=mix(c,kaf('ORKODFLFLOOR03',700,.6),st(w,.62,.7)); z=np.asarray(Image.fromarray(tex('TPL_LAVA_A0.TGA')).convert('RGB').resize((200,200)),float)[yy%200,xx%200]; c=mix(c,z*.8,st(w,.76,.82)*st(szum(60,40,2),.52,.66)*.8)
    a=st(-(R+(szum(420,30+f)-.5)*760+(szum(90,50+f,2)-.5)*160),-1720,-1430)[...,0]; a*=np.clip((CM/2-40-R)/120,0,1)
    a=np.where((a>.02)&(a<.98),np.clip(a+(np.random.default_rng(f).random((N,N))-.5)*.14,0,1),a) # ziarno, bo DXT3 ma tylko 16 stopni alfy
    return Image.fromarray(np.dstack([np.clip(c,0,255),a*255]).astype(np.uint8),'RGBA')
def skala(n,cm): # przelacza plotno na inny rozmiar tekstury
    global N,CM,yy,xx,X,Z,R
    N,CM=n,cm; yy,xx=np.mgrid[0:N,0:N]; X=(xx+.5)/N*CM-CM/2; Z=(yy+.5)/N*CM-CM/2; R=np.hypot(X,Z)
def maly(f): # ziemia frakcji pod zwyklym budynkiem, ten sam material co przy twierdzy
    s1,s2=szum(420,110+f),szum(170,120+f)
    if f==0: c=mix(kaf('OCODFLLIGHTGROUNDLI'),kaf('OCODFLSAND',900,1.05),st(s1,.42,.6)); c=mix(c,kaf('OCODFLSTONEFLOORMI',620,1.05),st(s2*420-(R-330),60,240))
    if f==1: c=mix(kaf('NCODFLGREY01LI'),kaf('NCODFLGREY04',1000),st(s1,.42,.58)); c=mix(c,kaf('NCODFLDIRT',800),st(s2,.58,.7)); c=mix(c,kaf('NCODWASTONEMUD',800),st(s2*300+R,560,700))
    if f==2: c=mix(kaf('PCODFLSWAMP01',900,1.05),kaf('PCODFLSWAMP02',1000,1.1),st(s1,.4,.6)); c=mix(c,kaf('PCODFLTREE01',700),st(s2*300-(R-330),0,180)); w=np.where(R>380,s2,0); c=mix(c,c*.5,st(w,.6,.72))
    if f==3: c=mix(kaf('ORKODFLFLOOR01',900,1.25),kaf('ORKODFLFLOORWAY06',900,.85),st(s1,.5,.68)); c=mix(c,kaf('ORKODFLTRFLOOR07',800),st(s2*400-(R-330),40,200)); c=mix(c,kaf('ORKODFLFLOOR03',700,.6),st(np.where(R>380,s2,0),.6,.7))
    if f==4: # Wieza Xardasa: spalona ziemia, ciemna posadzka, pentagram z Wiezy Demonow
        c=mix(kaf('ORKODFLFLOOR03',800,.62),kaf('ORKODFLFLOORWAY06',800,.5),st(s1,.45,.65)); c=mix(c,kaf('OCODFLSTONEFLOORMI',560,.55),st(s2*160-(R-520),0,90)); c=c*np.array([.95,.86,1.1])
        z=np.asarray(Image.fromarray(tex('TPL_LAVA_A0.TGA')).convert('RGB').resize((110,110)),float)[yy%110,xx%110]; c=mix(c,c*.35,st(np.where(R>300,s2,0),.62,.7))
        import modele; q=np.zeros((N,N,4)); T=modele.mrm('DT_2ND_FLOOR_BANNKREIS'); r0=max(np.hypot(t[0][:,0],t[0][:,2]).max() for t in T); t0=tex('MODICARPET02.TGA').astype(float) # pentagram z podlogi Wiezy Demonow w Gothicu
        for p,u,_ in T:
            x,zz=p[:,0]*610/r0,p[:,2]*610/r0; D=(zz[1]-zz[2])*(x[0]-x[2])+(x[2]-x[1])*(zz[0]-zz[2])
            if abs(D)<1e-6: continue
            l0=((zz[1]-zz[2])*(X-x[2])+(x[2]-x[1])*(Z-zz[2]))/D; l1=((zz[2]-zz[0])*(X-x[2])+(x[0]-x[2])*(Z-zz[2]))/D; l2=1-l0-l1; m=(l0>=-1e-3)&(l1>=-1e-3)&(l2>=-1e-3); uv=(l0[m,None]*u[0]+l1[m,None]*u[1]+l2[m,None]*u[2])%1
            q[m,:3]=t0[np.minimum((uv[:,1]*t0.shape[0]).astype(int),t0.shape[0]-1),np.minimum((uv[:,0]*t0.shape[1]).astype(int),t0.shape[1]-1),:3]; q[m,3]=255
        v=Image.fromarray(q[...,3].astype(np.uint8)); c=mix(c,c*.35,np.asarray(v.filter(ImageFilter.GaussianBlur(7)),float)[...,None]/255*.8); c=mix(c,q[...,:3]*(.8+.35*s2[...,None]),np.asarray(v.filter(ImageFilter.GaussianBlur(.8)),float)[...,None]/255*(.8+.2*s1[...,None]))
    a=st(-(R+(szum(260,130+f)-.5)*(90 if f==4 else 300)+(szum(60,150+f,2)-.5)*(50 if f==4 else 90)),-690 if f==4 else -640,-610 if f==4 else -430)[...,0]; a*=np.clip((CM/2-12-R)/50,0,1)
    a=np.where((a>.02)&(a<.98),np.clip(a+(np.random.default_rng(f).random((N,N))-.5)*.14,0,1),a)
    return Image.fromarray(np.dstack([np.clip(c,0,255),a*255]).astype(np.uint8),'RGBA')
def siatka(f,n='RTS_GND',K=10):
    m=gen.M(); n='%s%d'%(n,f); h=CM/2*1.3*(1.6 if n=='RTS_GNM4' else 1); p=lambda i,j:((i/K*2-1)*h,5.,(j/K*2-1)*h); u=lambda i,j:(i/K,j/K)
    for i in range(K):
        for j in range(K):
            q=((i,j),(i+1,j),(i+1,j+1),(i,j+1)); m.tri(n,[p(*q[k]) for k in(0,1,2)],[u(*q[k]) for k in(0,1,2)]); m.tri(n,[p(*q[k]) for k in(0,2,3)],[u(*q[k]) for k in(0,2,3)])
    m.write(n)
def dxt3(q): # PIL psuje 4-bitowa alfe DXT3, wiec wpisujemy ja sami
    b=io.BytesIO(); q.save(b,'DDS',pixel_format='DXT3'); d=np.frombuffer(b.getvalue()[128:],np.uint8).copy().reshape(-1,16); w,h=q.size
    A=np.round(np.asarray(q)[...,3]/17.).astype(np.uint16).reshape(h//4,4,w//4,4).transpose(0,2,1,3).reshape(-1,4,4); r=A[...,0]|A[...,1]<<4|A[...,2]<<8|A[...,3]<<12
    d[:,:8]=np.ascontiguousarray(r.astype('<u2')).view(np.uint8).reshape(-1,8); return d.tobytes()
def zapisz(im,n): # DXT3 z mipmapami (art.ztex ma tylko 16 poziomow i zero mipmap)
    M=[]; q=im
    while min(q.size)>=4:
        M.append(dxt3(q)); assert len(M[-1])==q.width*q.height
        q=im.resize((q.width//2,q.height//2),Image.BOX)
    open(gen.O+n+'-C.TEX','wb').write(b'ZTEX'+struct.pack('<7I',0,12,im.width,im.height,len(M),im.width,im.height)+bytes((90,80,60,255))+b''.join(M[::-1]))
if __name__=='__main__':
    A=Image.new('RGB',(1600,800)); tla=['OCODFLGRAS']*4
    for f in range(4):
        im=frakcja(f); zapisz(im,'RTS_GND%d'%f); siatka(f); t=Image.fromarray(kaf('OCODFLGRAS').astype(np.uint8)); t.paste(im,(0,0),im); A.paste(t.resize((400,400)),(f*400,0)); A.paste(t.crop((300,600,700,1000)),(f*400,400))
    skala(512,1385)
    for f in range(5): im=maly(f); zapisz(im,'RTS_GNM%d'%f); siatka(f,'RTS_GNM',9 if f==4 else 6); t=Image.fromarray(kaf('OCODFLGRAS').astype(np.uint8)); t.paste(im,(0,0),im); A.paste(t.resize((400,400)),(f%4*400,400 if f<4 else 0))
    A.save('out/a.png')
