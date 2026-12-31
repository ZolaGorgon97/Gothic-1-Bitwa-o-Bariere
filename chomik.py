# Bestia z kodu ZOLA: uproszczony chomik w stylu modeli Gothica (malo trojkatow, mala tekstura). Dane: src/chomik.npz (chomik_zrodlo.py)
import numpy as np,gen
from PIL import Image
from swiat import zapisz1
D=np.load('src/chomik.npz'); MAT=list(D['mat']); Z={'Body':'RTS_CHOMIK','Art':'RTS_CHOMIC','ArtOutline':'RTS_CHOMIC','PawOutline':'RTS_CHOMIC'}
SK=560 # wysokosc w cm; silnik nie rysuje modeli mocno powiekszanych macierza, wiec skala jest w siatce
os_=lambda p:(float(-p[0]*SK),float(p[2]*SK),float(-p[1]*SK)) # przod chomika patrzy w +z, y w gore
POD=[]
def futro(P): # kudly: pasma odstajace od ciala, grzbiet i zad masywniejsze, pysk zostaje gladki
    Q=P.copy(); x,y,z=P.T; a=np.arctan2(x,y); przod=np.clip((-y-.02)/.2,0,1)*(.75+.25*np.clip((z-.35)/.2,0,1))
    f=(.020*np.sin(a*9+z*17)+.014*np.sin(a*15-z*31+1.3)+.012*np.sin(z*43+a*4))*(1-przod); zad=.045*np.exp(-((z-.2)/.16)**2)*np.clip(y*4+.3,0,1)+.03*np.exp(-((z-.22)/.13)**2)*np.clip(np.abs(x)*3.2-.35,0,1)
    r=np.hypot(x,y)+1e-6; w=np.clip(r/.12,0,1); Q[:,0]+=x/r*(f+zad)*w; Q[:,1]+=y/r*(f+zad)*w; return Q
def czesc(n,ids,sr=(0,0,0),pow_=1.,ogon=0):
    m=gen.M()
    for k in ids:
        P,F,U,I=D[f'P{k}'],D[f'T{k}'],D[f'U{k}'],D[f'M{k}']
        if k==0: P=futro(P)
        else:
            q=pow_ if k<9 else 1.3 if k<11 else 1.; c=np.array(D[f'c{k}']); c=c-np.array([0,0,.03]) if 9<=k<11 else c; P=(P-c)*q+c+np.array([0,-.045 if k in(5,7) else -.05 if k<9 else 0,0])
        for f,u,i in zip(F,U,I):
            tu=tuple((float(a[0]),1-float(a[1])) for a in u); p=tuple(os_(P[a]) for a in f)
            if 9<=k<11: # tyl ucha: futro zamiast ciemnego tla rysunku
                N=np.cross(P[f[1]]-P[f[0]],P[f[2]]-P[f[0]])
                if N[1]>0: tu=tuple((.78+float(P[a][0]-c[0])*.8,.25-float(P[a][2]-c[2])*.8) for a in f)
            m.tri(Z[MAT[i]],p,tu)
    if ogon: # krotki ogon z tylu
        R=[(0,.31,.10,.055),(0,.42,.12,.042),(0,.50,.17,.026),(0,.54,.22,.004)]; K=6
        W=[[(x+r*np.cos(2*np.pi*j/K),y,z+r*np.sin(2*np.pi*j/K)) for j in range(K+1)] for x,y,z,r in R]
        for A,B in zip(W,W[1:]):
            for j in range(K):
                for t in((A[j],B[j],B[j+1]),(A[j],B[j+1],A[j+1])): m.tri('RTS_CHOMIC',tuple(os_(np.array(v)) for v in t),tuple((.80+v[0],.3-v[2]) for v in t)); m.tri('RTS_CHOMIC',tuple(os_(np.array(v)) for v in t[::-1]),tuple((.80+v[0],.3-v[2]) for v in t[::-1]))
    s=os_(sr); POD.extend((t,p,u) for t,F in m.f.items() for p,u in F)
    for t in m.f: m.f[t]=[(p,tuple((q[0],1-q[1]) for q in u)) for p,u in m.f[t]] # silnik odwraca pion tekstury z 3DS
    print(n,m.write(n,tuple(-x for x in s)),[round(x,1) for x in s])
if __name__=='__main__':
    for b in('RTS_CHOMIK','RTS_CHOMIC','RTS_CHOMI'): zapisz1(Image.fromarray(D[b]),b)
    czesc('RTS_CHOM',[0,9,10,12,13,14,15],ogon=1)
    czesc('RTS_CHLP',[5],D['c5'],1.7); czesc('RTS_CHLL',[7],D['c7'],1.7); czesc('RTS_CHSP',[1],D['c1'],1.55); czesc('RTS_CHSL',[3],D['c3'],1.55)
