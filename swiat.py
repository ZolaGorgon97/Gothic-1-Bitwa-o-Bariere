# Wyglad map: ziemia wypieczona w duzych teksturach (DXT1), siatka swiata, woda, mosty i Bariera
import math,io,struct,sys,os,glob,numpy as np,gen
from PIL import Image,ImageFilter
from multiprocessing import Pool
import json
from mapa import wezly,D,Q,CELL,st,szum,uklad,klucz
from czesci import tex
from teren import dxt3
PX,GT=1024,8
def zapisz1(im,n,fmt='DXT1'):
    M=[]; q=im
    while min(q.size)>=4:
        b=io.BytesIO(); fmt=='DXT1' and q.save(b,'DDS',pixel_format=fmt); M.append(b.getvalue()[128:] if fmt=='DXT1' else dxt3(q)); q=im.resize((q.width//2,q.height//2),Image.BOX)
    open(gen.O+n+'-C.TEX','wb').write(b'ZTEX'+struct.pack('<7I',0,10 if fmt=='DXT1' else 12,im.width,im.height,len(M),im.width,im.height)+bytes((80,80,60,255))+b''.join(M[::-1]))
_k={}
def kaf(n,X,Z,cm,j=1.):
    if n not in _k: _k[n]=np.asarray(Image.fromarray(tex(n+'.TGA')).convert('RGB').resize((512,512),Image.BICUBIC),np.float32)
    t=_k[n]; return t[(Z/cm*512).astype(int)%512,(X/cm*512).astype(int)%512]*j
def pob(A,X,Z): # dwuliniowo z siatki co 50 cm
    n=A.shape[0]; x=np.clip(X/Q,0,n-1.001); z=np.clip(Z/Q,0,n-1.001); i=x.astype(int); j=z.astype(int); u=x-i; v=z-j
    return (A[j,i]*(1-u)+A[j,i+1]*u)*(1-v)+(A[j+1,i]*(1-u)+A[j+1,i+1]*u)*v
def mix(a,b,m): return a+(b-a)*m[...,None]
_m={}
def pola(m):
    if m not in _m:
        w=dict(np.load('build/mapa%d.npz'%m)); n=w['Y'].shape[0]; S=D[m]['S']; Y=w['Y']; gz,gx=np.gradient(Y,Q); bz,bx=np.gradient(w['bu'],Q); gx=gx+2.5*bx; gz=gz+2.5*bz; w['sl']=np.hypot(gx-2.5*bx,gz-2.5*bz); w['sh']=(1-1.25*(-gx*.75-gz*.3))/np.sqrt(1+gx*gx+gz*gz)
        for i,(cm,s) in enumerate(((2600,1),(1300,2),(520,3),(210,4))): w['n%d'%i]=szum(n,S,cm,m*77+s,3)
        # cien u podnoza gor
        r=np.asarray(Image.fromarray((np.clip(w['mt'],0,500)/2).astype(np.uint8)).filter(ImageFilter.BoxBlur(9)),np.float32)*2.; w['ao']=np.clip((r-w['mt'])/260,0,1); _m[m]=w
    return _m[m]
def ziemia(m,X,Z,w,f):
    c=D[m]; g1,g2,dirt,rock=c['tr']; n0,n1,n2,n3=(f('n%d'%i) for i in range(4))
    if c['w']==4: # cztery krainy: trawy, skaly, bagna, jalowa ziemia
        S=c['S']; x=X/S-.5+(n0-.5)*.16; z=Z/S-.5+(n1-.5)*.12; T=(('OCODFLGRAS','OWODFLGRASSDA','OCODFLSAND'),('PCODFLSWAMP01','OCODFLDARKDIRTSTONE','PCODFLSWAMP02'),('ORKODFLFLOORWAY06','ORKODFLFLOOR01','ORKODFLFLOOR03'),('NCODFLGRAS','NCODFLGREY01LI','NCODFLGREY04'))
        k=np.stack([-z,x,z,-x],-1)*14; k=np.exp(k-k.max(-1,keepdims=True)); k/=k.sum(-1,keepdims=True); C=0
        for i,(a,b,e) in enumerate(T):
            if k[...,i].max()<.01: continue
            q=mix(kaf(a,X,Z,900),kaf(b,X,Z,1050),st(n1+.25*(n3-.5),.5,.66)); q=mix(q,kaf(e,X,Z,800),st(n2*.6+n0*.4+.2*(n3-.5),.6,.72)*.8); C=C+q*k[...,i:i+1]
        return C
    q=mix(kaf(g1,X,Z,900),kaf(g2,X,Z,1070),st(n1+.3*(n3-.5),.46,.62)); return mix(q,kaf(dirt,X,Z,800),st(n2*.55+n0*.45+.22*(n3-.5),.62,.74)*.75)
def kafel(a):
    m,i,j=a; c=D[m]; k=c['k']; L=c['S']/k; w=pola(m); s=L/(PX-2*GT); v=(np.arange(PX)+.5-GT)*s; X,Z=np.meshgrid(np.clip(i*L+v,0,c['S']-1),np.clip((j+1)*L-v,0,c['S']-1)); f=lambda n:pob(w[n],X,Z)
    dr=np.random.default_rng(m*1000+i*10+j).random((PX,PX)); n2,n3=f('n2'),f('n3'); C=ziemia(m,X,Z,w,f); sl,mt,d,dep,rd=f('sl'),f('mt'),f('d'),f('dep'),f('rd'); rock=c['tr'][3]
    # rumosz i skala
    C=mix(C,kaf('NCODWASTONEMUD' if c['w']!=3 else 'NCODPASTONEMUD',X,Z,700,.95),st(mt+120*(n2-.5),8,75)*.85); R=mix(kaf(rock,X,Z,1300,1.12),kaf('NCODWADARKROCK01',X+300,Z,900,1.05),st(n2,.5,.7)*.6)
    C=mix(C,R,np.maximum(st(mt+170*(n2-.5)+60*(n3-.5),70,190),st(sl+.3*(n3-.5),.5,.8)))
    # brzeg: wilgotny piach, dalej mul i ciemne dno
    br=d+260*(n2-.5)+90*(n3-.5); pi='NCODFLDIRT' if c['w']==1 else 'OCODFLSAND'
    C=mix(C,kaf(pi,X,Z,700,.92),st(br,-260,-40)*(mt<60)*.9); C=mix(C,C*np.float32((.55,.6,.58)),st(d+60*(n3-.5),-50,60)); C=mix(C,kaf('NCODFLLAKE01',X,Z,800,.6),st(dep,35,95)); C=mix(C,C*np.float32((.35,.5,.6)),st(dep,70,190))
    # droga: ubita ziemia, dwie koleiny, trawa posrodku, kamyki i nierowny skraj
    e=rd+150*(n2-.5)+75*(n3-.5); dk={0:('OCODFLLIGHTGROUNDLI','OCODFLSAND'),1:('NCODFLDIRT','OCODFLLIGHTGROUNDLI'),2:('OCODFLLIGHTGROUNDLI','NCODFLDIRT'),3:('OCODFLSAND','OCODFLLIGHTGROUNDLI'),4:('OCODFLLIGHTGROUNDLI','NCODFLDIRT')}[c['w']]
    r=mix(kaf(dk[0],X,Z,620,.98),kaf(dk[1],X,Z,540,.92),st(f('n1')+.4*(n3-.5),.42,.6)); r*=(1-.30*np.exp(-((rd+30*(n3-.5)-88)/30)**2)+.08*np.exp(-((rd-45)/22)**2))[...,None]
    r=mix(r,kaf('NCODWASTONEMUD',X,Z,520,1.1),st(n3*.7+n2*.3,.68,.8)*.6); r=mix(r,ziemia(m,X,Z,w,f)*.9,np.exp(-(rd/26)**2)*st(n2,.42,.62)*.75); su=1-st(dep,20,60)
    C=mix(C,C*.8,st(-e,-330,-190)*.6*su); C=mix(C,r,st(-e+30*(dr-.5),-215,-150)*su)
    sh=np.clip(f('sh'),.42,1.45); C=C*((.90+.2*f('n1'))*sh*(1-.32*f('ao')))[...,None]*1.04
    im=Image.fromarray(np.clip(C,0,255).astype(np.uint8),'RGB'); zapisz1(im,'RTS_M%d_%d%d'%(m,i,j)); return m,i,j,im.resize((120,120),Image.BOX)
def swiat():
    w=gen.M(); C=400
    for m,c in enumerate(D):
        S=c['S']; ox=m*60000; G=S//C; k=c['k']; T=G//k; d_=np.load('build/mapa%d.npz'%m); Y=wezly(d_['Y'],d_['dep']); g=GT/PX; u=1-2*g
        for z in range(G):
            for x in range(G):
                i,j=x//T,z//T; n='RTS_M%d_%d%d'%(m,i,j); q=[(x,z),(x+1,z),(x+1,z+1),(x,z+1)]; V=[(ox+a*C,float(Y[b,a]),b*C) for a,b in q]; U=[(g+(a-i*T)/T*u,g+(b-j*T)/T*u) for a,b in q]
                w.tri(n,(V[0],V[1],V[2]),(U[0],U[1],U[2])); w.tri(n,(V[0],V[2],V[3]),(U[0],U[2],U[3]))
        E=S//(S//1200 or 1) if S%1200==0 else S//(S//1000); N=S//E; rim=4; H=lambda a,b:(lambda d:0. if d==0 else min(d,2)/2*(gen.noise(a,b,2,m)-.35)*420)(max(-a,a-N,-b,b-N,0))
        for a in range(-rim,N+rim):
            for b in range(-rim,N+rim):
                if 0<=a<N and 0<=b<N: continue
                q=[(a,b),(a+1,b),(a+1,b+1),(a,b+1)]; V=[(ox+p*E,H(p,r),r*E) for p,r in q]; U=[(p*E/900.,-r*E/900.) for p,r in q]; n=c['tr'][0]
                w.tri(n,(V[0],V[1],V[2]),(U[0],U[1],U[2])); w.tri(n,(V[0],V[2],V[3]),(U[0],U[2],U[3]))
    return w.write('RTSWORLD')
def dod(b,n,P,U,obie=1):
    b.tri(n,(P[0],P[1],P[2]),(U[0],U[1],U[2])); b.tri(n,(P[0],P[2],P[3]),(U[0],U[2],U[3]))
    if obie: b.tri(n,(P[2],P[1],P[0]),(U[2],U[1],U[0])); b.tri(n,(P[3],P[2],P[0]),(U[3],U[2],U[0]))
LW=[]
SF='build/swiat_%s.json'; ST={}
def stan(co):
    if co not in ST:
        try: ST[co]=json.load(open(SF%co))
        except Exception: ST[co]={}
    return ST[co]
def pliki(co,m): # stan z poprzedniego razu nic nie znaczy, jesli pliki mapy zostaly skasowane
    if co=='tex': return len(glob.glob(gen.O+'RTS_M%d_*'%m))==D[m]['k']**2
    return os.path.exists(gen.O+'RTS_WODA%d-C.TEX'%m) and len(glob.glob(gen.O+'RTS_WOD%d_*.3DS'%m))==len(stan(co)[str(m)][1])
def aktualne(co,m): return stan(co).get(str(m),[0])[0]==klucz(m,'swiat.py') and pliki(co,m) # czy pliki tej mapy sa z tej samej mapy i skryptu
def zapamietaj(co,m,v=0): stan(co)[str(m)]=[klucz(m,'swiat.py'),v]; json.dump(ST[co],open(SF%co,'w'))
def pary(n,W): return 'static const std::vector<V> %s[%d]={%s};\n'%(n,len(W),','.join('{'+','.join('{%d,%d}'%tuple(p) for p in w)+'}' for w in W))
def woda1(m): # tafla z miekka linia brzegu: przezroczystosc wprost z glebokosci
        c=D[m]
        for f in glob.glob(gen.O+'RTS_WODA%d-*'%m)+glob.glob(gen.O+'RTS_WOD%d_*'%m): os.remove(f)
        w=pola(m); S=c['S']; G=S//400; dep=w['dep']; v=(np.arange(1024)+.5)*S/1024; X,Z=np.meshgrid(v,v); d=pob(dep,X,Z); n=pob(w['n3'],X,Z)-.5
        a=kaf(('OWODSEA_A0','SWAMP_A0')[c['w']==1],X,Z,1500)*(1.35,1.3)[c['w']==1]+np.float32(((4,16,20),(8,18,10))[c['w']==1]); a=a*(1.12-.42*st(d,60,220))[...,None]; e=np.exp(-((d-42+20*n)/9)**2)[...,None]; a=a+(np.float32((205,220,215))-a)*e*.35
        al=st(d+18*n,28,58)*(120+75*st(d,60,200)); zapisz1(Image.fromarray(np.dstack([np.clip(a,0,255),al]).astype(np.uint8),'RGBA'),'RTS_WODA%d'%m,'DXT3')
        B={}; k=0 # kawalki 12x12 oczek, bo silnik ma limit przezroczystych trojkatow
        for z in range(G):
            for x in range(G):
                if dep[z*8:z*8+9,x*8:x*8+9].max()<20: continue
                b=B.setdefault((x//12,z//12),gen.M()); k+=1; q=[(x,z),(x+1,z),(x+1,z+1),(x,z+1)]; dod(b,'RTS_WODA%d'%m,[(p*400.-(x//12*12+6)*400,-24.,r*400.-(z//12*12+6)*400) for p,r in q],[(p/G,1-r/G) for p,r in q],0)
        for n,b in enumerate(B.values()): b.write('RTS_WOD%d_%d'%(m,n))
        print('woda',m,k,len(B),flush=True); return [((x*12+6)*400,(z*12+6)*400) for x,z in B]
def woda():
    M=range(len(D)); zm=[m for m in M if not aktualne('woda',m)]
    if zm:
        with Pool(min(4,len(zm))) as p:
            for m,l in zip(zm,p.map(woda1,zm)): zapamietaj('woda',m,l)
    for m in M: LW.append(ST['woda'][str(m)][1])
    open('src/woda.h','w').write('// srodki kawalkow wody (swiat.py)\n'+pary('LW',LW))
MO=[]
def mosty(W):
    for w in W:
        MO.append([])
        for a,e in w['mo']:
            b=gen.M()
            L=math.dist(a,e)+260; ang=math.atan2(e[0]-a[0],e[1]-a[1]); mx,mz=round((a[0]+e[0])/2),round((a[1]+e[1])/2); cx=cz=0.; ca,sa=math.cos(ang),math.sin(ang); r=np.random.default_rng(int(mx)); f=lambda p,l:(cx+p*ca+l*sa,cz-p*sa+l*ca); n=int(L/46)
            for i in range(n): x,z=f(r.uniform(-9,9),-L/2+(i+.5)*L/n); b.box(gen.WD if i%3 else gen.WL,x,24+r.uniform(-2,2),z,530+r.uniform(-25,25),11,41,rot=ang)
            for s in(-1,1):
                x,z=f(s*185,0); b.box(gen.WD,x,-4,z,34,28,L-60,rot=ang); m=max(2,int(L/230))
                for i in range(m+1): x,z=f(s*262,-L/2+25+i*(L-50)/m); b.frus(gen.WD,x,-240,z,17,13,370,6)
                for y in(82,122): x,z=f(s*262,0); b.box(gen.WL,x,y,z,14,12,L-40,rot=ang)
            b.write('RTS_MOST%d_%d'%(w['m'],len(MO[-1]))); MO[-1].append((mx,mz))
    open('src/mosty.h','w').write('// srodki mostow (swiat.py)\n'+pary('MO',MO))
def bariera():
    a=np.asarray(Image.fromarray(tex('BARRIERE.TGA')).convert('RGB').resize((512,512),Image.BICUBIC),float); yy=np.linspace(1,0,512)[:,None]; r=np.random.default_rng(5)
    q=szum(512,512,170,3,4); q=(q+q[:,::-1]+q[::-1]+q[::-1,::-1])/4
    for t in range(3):
        b=np.roll(np.roll(a,(0,190,340)[t],1),(0,120,300)[t],0); l=b.max(2)/255; vl=(.16+.14*q)*(t==0); z=np.clip(np.clip((1-yy)*3.2,0,1)*np.where(yy<.04,1.3,1),0,1); al=np.clip(l*(.75 if t==0 else 1)+vl,0,1)*z; al=np.clip(al+(yy<.035)*.45*(t==0),0,1)
        rgb=np.clip(b*1.15+np.array([40,95,190])*(1-l[...,None]),0,255); zapisz1(Image.fromarray(np.dstack([rgb,al*255]).astype(np.uint8),'RGBA'),'RTS_BAR%d'%t,'DXT3')
    for m,c in enumerate(D):
        S=float(c['S']); n=int(S//1600)
        for t in range(3):
            b=gen.M(); H=1500.
            for i in range(n):
                p,e=i*S/n,(i+1)*S/n
                for A,B in(((p,0),(e,0)),((p,S),(e,S)),((0,p),(0,e)),((S,p),(S,e))): dod(b,'RTS_BAR%d'%t,[(A[0],-160.,A[1]),(B[0],-160.,B[1]),(B[0],H,B[1]),(A[0],H,A[1])],[(i,.002),(i+1,.002),(i+1,.998),(i,.998)])
            b.write('RTS_BAR%d%s'%(m,'ABC'[t]))
def kopce(): # ziemny podest pod budynkiem na pochylosci
    for s in(3,4,5,6):
        b=gen.M(); r=s*100.-15; n='OCODFLLIGHTGROUNDLI'; h=-3.; R=r+230; T=(('A',r,h),('B',R,h-210)); c=[(-1,-1),(1,-1),(1,1),(-1,1)]
        dod(b,n,[(x*r,h,z*r) for x,z in c],[(x*r/600,z*r/600) for x,z in c],0)
        for i in range(4):
            p,q=c[i],c[(i+1)%4]; P=[(p[0]*r,h,p[1]*r),(q[0]*r,h,q[1]*r),(q[0]*R,h-210,q[1]*R),(p[0]*R,h-210,p[1]*R)]; dod(b,n,P,[(0,0),(2*r/600,0),(2*r/600,.5),(0,.5)])
        b.write('RTS_KOPIEC%d'%s)
if __name__=='__main__':
    co=sys.argv[1:] or ['tex','swiat','woda','most','bar','kop']
    if 'tex' in co:
        wl='wlasne' in co
        zm=[m for m in range(len(D)) if not wl or m>4 and not aktualne('tex',m)]
        for m in range(10):
            if m in zm or m>=len(D):
                for f in glob.glob(gen.O+'RTS_M%d_*'%m): os.remove(f)
        Z=[(m,i,j) for m,c in enumerate(D) if m in zm for i in range(c['k']) for j in range(c['k'])]; A=Image.new('RGB',(1860,1860))
        if Z:
          with Pool(7) as p:
            for m,i,j,im in p.imap_unordered(kafel,Z): k=D[m]['k']; q=600//k; A.paste(im.resize((q,q)),(m%3*620+i*q,m//3*620+(k-1-j)*q))
        if not wl: A.save('out/a.png')
        for m in zm: zapamietaj('tex',m)
    for t in('RTS_WODA','RTS_WOD','RTS_MOST','RTS_BAR'): # pozostalosci po usunietych mapach
        for m in range(len(D),10):
            for f in glob.glob(gen.O+t+'%d*'%m): os.remove(f)
    if 'woda' in co: woda()
    if 'bar' in co: bariera()
    if 'kop' in co: kopce()
    if 'most' in co: mosty([uklad(m) for m in range(len(D))])
    if 'swiat' in co: print('swiat',swiat())
