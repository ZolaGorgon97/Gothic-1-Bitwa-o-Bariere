# Modele wersji 3.8 z plikow gry: wieza Xardasa, katapulty, wyspa i groble na jeziorze
import sys,math,random,numpy as np
from bud import *
import gen
def wiezaX():
    c=(-11482,2887,-34231); A=P[T]; mn_,mx_=A.min(1),A.max(1); s=(mn_[:,0]>c[0]-2600)&(mx_[:,0]<c[0]+2600)&(mn_[:,2]>c[2]-2600)&(mx_[:,2]<c[2]+2600)&(mx_[:,1]>1500)&~GM[TM]
    R=norm(tri(np.where(s)[0])); return put(R,s=.335,yaw=deg(200),y=-6)
def drewno(b): return [(np.array(p,float),np.array(uv,float),m+'.TGA') for m,F in b.f.items() for p,uv in F]
def belka(b,m,a,c,g): # belka od a do c o przekroju g
    a,c=np.array(a,float),np.array(c,float); d=c-a; L=np.linalg.norm(d); d/=L; u=np.cross(d,(0,1,0) if abs(d[1])<.9 else (1,0,0)); u/=np.linalg.norm(u); v=np.cross(d,u); Q=[(-1,-1),(1,-1),(1,1),(-1,1)]; k=[tuple(a+(u*x+v*y)*g/2) for x,y in Q]; q=[tuple(c+(u*x+v*y)*g/2) for x,y in Q]
    for i in range(4):
        j=(i+1)%4; b.quad(m,k[j],k[i],q[i],q[j],tile=120.)
    b.quad(m,k[0],k[1],k[2],k[3],tile=120.); b.quad(m,q[3],q[2],q[1],q[0],tile=120.)
def kolo(b,x,z,r=38,g=13):
    n=14; W=gen.WD
    for i in range(n):
        a,c=2*math.pi*i/n,2*math.pi*(i+1)/n; pa=[(x+sx*g/2,r+q*math.sin(t),z+q*math.cos(t)) for sx in(-1,1) for q in(r,r*.74) for t in(a,c)]
        o0,o1,i0,i1,O0,O1,I0,I1=pa
        b.quad(W,o0,o1,O1,O0,tile=60.); b.quad(W,O0,O1,o1,o0,tile=60.); b.quad(W,i0,o0,o1,i1,tile=60.); b.quad(W,i1,o1,o0,i0,tile=60.); b.quad(W,I0,O0,O1,I1,tile=60.); b.quad(W,I1,O1,O0,I0,tile=60.); b.quad(W,i0,i1,I1,I0,tile=60.); b.quad(W,I0,I1,i1,i0,tile=60.)
    for i in range(3): t=math.pi*i/3; belka(b,gen.WL,(x,r+r*.8*math.sin(t),z+r*.8*math.cos(t)),(x,r-r*.8*math.sin(t),z-r*.8*math.cos(t)),8)
    belka(b,W,(x-12,r,z),(x+12,r,z),15)
def katapulta(f):
    b=gen.M(); D,J=gen.WD,gen.WL
    for s in(-1,1):
        belka(b,D,(s*52,48,-135),(s*52,48,135),20); belka(b,D,(s*52,48,10),(s*46,150,10),17); belka(b,J,(s*52,50,95),(s*47,140,18),12); belka(b,J,(s*52,50,-70),(s*47,130,4),12)
        for z in(-95,95): kolo(b,s*76,z)
    for z in(-125,-50,60,125): belka(b,D,(-60,48,z),(60,48,z),17)
    for z in(-95,95): belka(b,D,(-82,38,z),(82,38,z),11)
    belka(b,D,(-58,150,14),(58,150,14),20); belka(b,'OCODWAPUTZMITBALKEN' if 0 else J,(-64,62,10),(64,62,10),26) # os z linami
    for x in range(-40,41,10): belka(b,J,(x,49,-10),(x,75,16),5)
    R=drewno(b)+g('MIN_LOB_STONE_V2_30',1,0,0,0,0,1)[:0]
    # zapas kamieni i znak frakcji z gry
    R+=g('MIN_LOB_STONE_V2_30',1,-20,95,20,56,46)+g('MIN_LOB_STONE_V2_30',1,22,100,80,56,42)
    if f==0: R+=g('OW_PALISSADE',x=0,z=142,yaw=0,fit=120,y=20)
    if f==1: R+=g('OC_FIREWOOD_V1',x=0,z=-112,fit=80,y=56)
    if f==2: R+=g('PC_LOB_FIREBOWL',.32,0,-112,0,56)
    return R
def ramie(): # poczatek ukladu to os obrotu, ramie pionowo w gore
    b=gen.M(); belka(b,gen.WD,(0,-28,0),(0,165,0),15); belka(b,gen.WL,(-9,60,0),(-9,75,0),20); R=drewno(b)
    b=gen.M(); b.frus(gen.WD,0,0,0,12,34,24,10); K=[(p@np.array([[1,0,0],[0,0,-1],[0,1,0]]).T,u,t) for p,u,t in drewno(b)]
    R+=[(p+np.array([0,178,-4]),u,t) for p,u,t in K]+[(p[[0,2,1]]+np.array([0,178,-4]),u[[0,2,1]],t) for p,u,t in K]+g('MIN_LOB_STONE_V2_30',1,0,-8,0,160,44); return R
def platforma(R0,groblaL=0):
    b=gen.M(); r=random.Random(3); K1,K2='OCODFLSTONEFLOORMI','OCODWAORKWALL'
    if not groblaL:
        n=28
        for i in range(n):
            a,c=-2*math.pi*i/n,-2*math.pi*(i+1)/n; A=lambda q,t,y:(q*math.cos(t),y,q*math.sin(t)); b.quad(K2,A(R0,c,-260),A(R0,a,-260),A(R0*.985,a,34),A(R0*.985,c,34),tile=260.); w=[A(R0*.985,a,34),A(R0*.985,c,34)]
            b.tri(K1,(w[0],(0,34,0),w[1]),tuple((p[0]/260,p[2]/260) for p in(w[0],(0,34,0),w[1])))
        for i in range(22): a=2*math.pi*(i+.5)/22; (i%11 not in(0,5,10) or 1) and abs(math.sin(2*a))>.35 and b.box(K2,R0*.95*math.cos(a),30,R0*.95*math.sin(a),150,46+r.uniform(-8,14),44,rot=-a+math.pi/2)
    else:
        L=groblaL; w=165; Q=lambda x,y,z:(x,y,z); b.quad(K1,Q(-w,33,-L),Q(w,33,-L),Q(w,33,L),Q(-w,33,L),tile=260.); b.quad(K2,Q(w,-260,-L),Q(w,-260,L),Q(w,33,L),Q(w,33,-L),tile=260.); b.quad(K2,Q(-w,-260,L),Q(-w,-260,-L),Q(-w,33,-L),Q(-w,33,L),tile=260.)
        for s in(-1,1):
            for z in(-L*.55,L*.5): b.box(K2,s*(w-12),30,z,30,40+r.uniform(-8,10),110)
    return drewno(b)
def kisc(a,b): # wycinek z atlasu jedzenia Gothica jako osobna tekstura kisci
    import teren; from PIL import Image as I; t=I.fromarray(tex('ITFOOD.TGA')).convert('RGBA'); w,h=t.size; f=np.floor(a); a,b=a-f,b-f; q=t.crop([int(v) for v in(a[0]*w,a[1]*h,math.ceil(b[0]*w),math.ceil(b[1]*h))]).resize((64,64),I.LANCZOS); teren.zapisz(q,'RTS_KISC')
def main():
    b=mrm('OW_BUSHES_01'); q=np.concatenate([t[0] for t in b]); g=np.random.default_rng(4); J=mrm('ITFO_PLANTS_FLAMEBERRY_01'); bez=list(b); UU=np.concatenate([t[1] for t in J]); U0,U1=UU.min(0),UU.max(0); kisc(U0,U1) # Gothic nie ma bzu: jego krzak z kisciami fioletowych jagod
    for i in range(13):
        c=q[g.integers(len(q))]*[.8,1,.8]; c[1]=max(c[1],q[:,1].max()*g.uniform(.72,.98)); bez+=[(p*s*[1,1.5,1]+c+[0,h,0],(u-U0)/(U1-U0),'RTS_KISC.TGA') for s,h in((1.5,0),(.95,34)) for p,u,t in J]
    M_BEZ=[('RTS_BEZ',bez)]
    im=Image.new('RGB',(1500,900)); M=[('RTS_XAR',wiezaX())]+[('RTS_KAT%d'%f,katapulta(f)) for f in range(3)]+[('RTS_RAM',ramie()),('RTS_WYSPA',platforma(985)),('RTS_GROBLA',platforma(0,206))]+M_BEZ
    for i,(n,t) in enumerate(M):
        q=np.concatenate([x[0] for x in t]); print(n,zapisz(t,n),len(t),(q.max(0)-q.min(0)).astype(int),q.min(0).astype(int)); im.paste(render(t,370,yaw=.785,pit=.7),(i%4*375,i//4*450))
    im.save('out/a.png')
if __name__=='__main__': main()
