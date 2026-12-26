# Drogi: pasy z postrzepionym brzegiem na wydeptanych ziemiach z tekstur gry; ksztalt z src/drogi.cpp (ten sam kod co w rozgrywce)
import math,numpy as np,gen
from PIL import Image,ImageDraw
from teren import tex,zapisz
SZ,DL=460.,1840.  # szerokosc i dlugosc kafla, cm
def tekstura(m):
    W,H=256,1024; r=np.random.default_rng(m); k=lambda n,c,j=1.: np.asarray(Image.fromarray(tex(n+'.TGA')).convert('RGB').resize((c,c),Image.LANCZOS),float)[np.arange(H)[:,None]%c,np.arange(W)[None]%c]*j
    def sz(n,mn=1.): # szum zapetlony wzdluz drogi
        a=r.random((n*4,n+1)); a=np.vstack([a,a[:1]]); return np.asarray(Image.fromarray(a.astype(np.float32)).resize((W,H),Image.BICUBIC))*mn
    N=[('OCODFLSAND','OCODFLLIGHTGROUNDLI',1.),('NCODFLDIRT','NCODFLGREY01LI',1.),('OCODFLSAND','NCODFLDIRT',1.),('OCODFLLIGHTGROUNDLI','OCODFLSAND',1.)][m]
    a,b=k(N[0],256,N[2]),k(N[1],256,N[2]); t=sz(4)*.6+sz(9)*.4; q=np.clip((t-.4)/.25,0,1)[...,None]; c=a*(1-q)+b*q
    x=(np.arange(W)+.5)/W*2-1; kol=np.exp(-((np.abs(x)-.36)/.13)**2)[None,:,None]; c=c*(1-.2*kol)       # koleiny
    al=np.clip((.86-np.abs(x)[None]-(sz(5)*.6+sz(17)*.4-.5)*.45)/.2,0,1); return Image.fromarray(np.dstack([np.clip(c,0,255),al*255]).astype(np.uint8),'RGBA')
def siatka(m,R):
    M=gen.M(); n='RTS_DROGA%d'%m
    for q in R:
        p=np.array(q); d=np.gradient(p,axis=0); d/=np.linalg.norm(d,axis=1)[:,None]; s=np.r_[0,np.cumsum(np.linalg.norm(np.diff(p,axis=0),axis=1))]/DL; L=p+np.c_[-d[:,1],d[:,0]]*SZ/2; Q=p-np.c_[-d[:,1],d[:,0]]*SZ/2
        for i in range(len(p)-1):
            v=[(L[i][0],4.5,L[i][1]),(L[i+1][0],4.5,L[i+1][1]),(Q[i+1][0],4.5,Q[i+1][1]),(Q[i][0],4.5,Q[i][1])]; u=[(0,s[i]),(0,s[i+1]),(1,s[i+1]),(1,s[i])]
            for t in((0,1,2),(0,2,3)):
                a=np.array([v[k] for k in t]); o=t if np.cross(a[1]-a[0],a[2]-a[0])[1]<0 else t[::-1]
                M.tri(n,[v[k] for k in o],[u[k] for k in o])
    return M.write(n)
if __name__=='__main__':
    D={}
    for l in open('build/drogi.txt'): a=list(map(float,l.split())); D.setdefault(int(a[0]),[]).append(list(zip(a[1::2],a[2::2])))
    im=Image.new('RGB',(2000,1000),(60,90,50))
    for m in range(4):
        t=tekstura(m); zapisz(t,'RTS_DROGA%d'%m); print(m,len(D[m]),siatka(m,D[m])); im.paste(t.resize((128,512)),(m*150,0),t.resize((128,512)))
        d=ImageDraw.Draw(im); S=(20000,20000,24000,26000)[m]
        for q in D[m]: d.line([(620+m%2*500+x/S*480,m//2*500+480-z/S*480) for x,z in q],fill=(220,190,120),width=4)
    im.save('out/a.png')
