# Atlas ikon HUD (1024x1024, 8x8 po 128) z modeli, postaci i ekwipunku gry zainstalowanej u uzytkownika
import sys,math,struct,re,numpy as np,zenkit
from concurrent.futures import ProcessPoolExecutor
from PIL import Image,ImageDraw,ImageFilter
from czesci import tex; from modele import mrm
import wyglad
O='E:/Claude/gothic-rts/out/'; A=zenkit.Vfs(); A.mount_disk('D:/Steam/steamapps/common/Gothic/Data/anims.VDF')
def M(t): return np.array([[c.x,c.y,c.z,c.w] for c in t.columns],float).T
def tris(m,pos,tn=lambda t:t):
    R=[]
    for s in m.submeshes:
        W=s.wedges; tx=tn(s.material.texture)
        for t in s.triangles:
            w=[W[i] for i in t.wedges]; R.append((pos[[a.index for a in w]],np.array([(a.texture.x,a.texture.y) for a in w]),tx))
    return R
def postac(d):
    mds=d['mds'].upper().replace('.MDS',''); mds={'GOLEM':'GOLEM'}.get(mds,mds); h=zenkit.ModelHierarchy.load(A.find(mds+'.MDH')); N=h.nodes; Gm=[]
    for n in N: Gm.append((Gm[n.parent] if 0<=n.parent<len(Gm) else np.eye(4))@M(n.transform))
    body=re.sub(r'\.\w+$','',d.get('pancerz') or d['body']).upper(); m=zenkit.ModelMesh.load(A.find(body+'.MDM')); R=[]
    def tn(t): return re.sub(r'_V0_C0',f"_V{d['btex']}_C{d['skin']}",t) if 'NAKED' in t.upper() else t
    for s in m.meshes:
        W=s.weights; Q=np.zeros((len(W),3))
        for i,ws in enumerate(W):
            for w in ws: Q[i]+=w.weight*(Gm[w.index]@np.array([w.position.x,w.position.y,w.position.z,1]))[:3]
        R+=tris(s.mesh,Q,tn)
    ix={n.name.upper():i for i,n in enumerate(N)}
    def przy(mesh,node,tn=lambda t:t):
        q=np.array([(p.x,p.y,p.z,1) for p in mesh.positions],float)@Gm[ix[node]].T; return tris(mesh,q[:,:3],tn)
    for k,a in m.attachments.items():
        if k.upper() in ix: R+=przy(a,k.upper())
    if d.get('head'):
        mm=zenkit.MorphMesh.load(A.find(d['head'].upper()+'.MMB')); R+=przy(mm.mesh,'BIP01 HEAD',lambda t:re.sub('_V0_C0',f"_V{d['htex']}_C{d['skin']}",t) if t.upper().startswith('HUM_HEAD') else t)
    return R
def rysuj(tr,size,yaw=0,pit=.15,dol=0,wys=1,gain=2.0,roll=0,marg=.96,szer=None):
    """dol/wys: wycinek wysokosci modelu (0..1 od dolu)"""
    S=size*2; P=np.array([t[0] for t in tr],float); c=(P.reshape(-1,3).min(0)+P.reshape(-1,3).max(0))/2; Q=P-c; cy,sy=math.cos(yaw),math.sin(yaw)
    x=Q[...,0]*cy+Q[...,2]*sy; z=-Q[...,0]*sy+Q[...,2]*cy; y=Q[...,1]; u=y*math.cos(pit)+z*math.sin(pit); d=z*math.cos(pit)-y*math.sin(pit)
    if roll: x,u=x*math.cos(roll)-u*math.sin(roll),x*math.sin(roll)+u*math.cos(roll)
    H=np.ptp(u); lo=u.min()+dol*H; hi=u.min()+wys*H; sel=(u>=lo)&(u<=hi); xm=(x[sel].min()+x[sel].max())/2; k=S*marg/max(hi-lo,(np.ptp(x[sel]) if szer is None else szer*(hi-lo)),1e-3)
    X=(x-xm)*k+S/2; Y=S/2-(u-(lo+hi)/2)*k; im=np.zeros((S,S,4)); zb=np.full((S,S),1e9); V=np.stack([x,u,d],-1)
    for i,(p,uv,tn) in enumerate(tr):
        a,b=X[i],Y[i]; x0,x1=max(0,int(a.min())),min(S-1,int(a.max())+1); y0,y1=max(0,int(b.min())),min(S-1,int(b.max())+1); D=(b[1]-b[2])*(a[0]-a[2])+(a[2]-a[1])*(b[0]-b[2])
        if abs(D)<1e-6 or x1<x0 or y1<y0: continue
        gx,gy=np.meshgrid(np.arange(x0,x1+1),np.arange(y0,y1+1)); l0=((b[1]-b[2])*(gx-a[2])+(a[2]-a[1])*(gy-b[2]))/D; l1=((b[2]-b[0])*(gx-a[2])+(a[0]-a[2])*(gy-b[2]))/D; l2=1-l0-l1
        dd=l0*d[i][0]+l1*d[i][1]+l2*d[i][2]; t=tex(tn); h,w=t.shape[:2]; px=t[((l0*uv[0][1]+l1*uv[1][1]+l2*uv[2][1])*h).astype(int)%h,((l0*uv[0][0]+l1*uv[1][0]+l2*uv[2][0])*w).astype(int)%w]
        ok=(l0>=-.001)&(l1>=-.001)&(l2>=-.001)&(dd<zb[y0:y1+1,x0:x1+1])&(px[...,3]>100); n=np.cross(V[i][1]-V[i][0],V[i][2]-V[i][0]); n/=np.linalg.norm(n)+1e-9
        if n[2]>0: n=-n
        L=.5+.6*max(0,n@np.array([-.45,.6,-.66])); r=im[y0:y1+1,x0:x1+1]; r[ok,:3]=np.clip(px[ok][:,:3]*L*gain,0,255); r[ok,3]=255; zb[y0:y1+1,x0:x1+1][ok]=dd[ok]
    a=Image.fromarray(im.astype(np.uint8)); f=np.asarray(a.convert('RGBa').resize((size,size),Image.BOX).convert('RGBA')); return Image.fromarray(f)
def nieco(im,o):  # ciemny obrys, zeby ikona odcinala sie od tla
    a=im.getchannel('A'); g=Image.new('RGBA',im.size,(12,8,6,0)); g.putalpha(a.filter(ImageFilter.MaxFilter(5)).filter(ImageFilter.GaussianBlur(1))); g.alpha_composite(im); return g
def bron(n,size=60):
    t=[]
    for k in (n.upper(),'ITRW_CROSSBOW_01' if 'CROSS' in n.upper() else 'ITRW_BOW_LONG_01'):
        try: t=mrm(k)
        except Exception: t=[]
        if t: break
    P=np.array([x[0] for x in t]).reshape(-1,3); s=np.ptp(P,0); ax=np.argsort(-s); T=[(p[:,[ax[1],ax[0],ax[2]]],u,x) for p,u,x in t]  # najdluzsza os w gore
    return nieco(rysuj(T,size,.25,.0,roll=-.75 if s[ax[0]]>2*s[ax[1]] else 0,gain=2.3),1)
def log():
    t=[x[2] for x in mrm('OW_LOB_TREE_V5')]; b=[x for x in dict.fromkeys(t) if 'TOP' not in x.upper()][0]; R=[]
    for cx,cy in((-52,0),(52,0),(0,88)):
        for k in range(12):
            a0,a1=k*math.pi/6,(k+1)*math.pi/6; q=lambda a,z:(cx+50*math.cos(a),cy+50*math.sin(a),z); f=lambda *p:np.array(p,float)
            R+=[(f(q(a0,0),q(a1,0),q(a1,260)),f((k/6,0),(k/6+.17,0),(k/6+.17,2)),b),(f(q(a0,0),q(a1,260),q(a0,260)),f((k/6,0),(k/6+.17,2),(k/6,2)),b),(f(q(a0,0),q(a1,0),(cx,cy,0)),f((.5+.4*math.cos(a0),.5+.4*math.sin(a0)),(.5+.4*math.cos(a1),.5+.4*math.sin(a1)),(.5,.5)),'OWODWAOLDWOOD.TGA')]
    return R
def bud3ds(n):
    if n[:-1]=='RTS_HQ': return sum([bud3ds(n+c) if c else bud3ds(n+'.') for c in('','B','C','D')],[]) # zamek jest w czterech plikach
    n=n.rstrip('.')
    # nasze zlozone budynki (z geometrii gry) z plikow 3DS
    b=open(O+n+'.3DS','rb').read(); R=[]; mats={}
    def kid(i,j):
        while i<j: t,l=struct.unpack_from('<HI',b,i); yield t,i+6,i+l; i+=l
    def z(i): e=b.index(b'\0',i); return b[i:e].decode(),e+1
    for t,i,j in kid(0,len(b)):
        for t,i,j in kid(i,j):
            if t!=0x3D3D: continue
            for t,i,j in kid(i,j):
                if t==0xAFFF:
                    nm=tx=''
                    for a,p,q in kid(i,j):
                        if a==0xA000: nm=z(p)[0]
                        if a==0xA200:
                            for c,r,s in kid(p,q):
                                if c==0xA300: tx=z(r)[0]
                    mats[nm]=tx
                if t==0x4000:
                    _,i=z(i)
                    for a,p,q in kid(i,j):
                        if a!=0x4100: continue
                        V=U=F=None; fm=[]
                        for c,r,s in kid(p,q):
                            if c==0x4110: k=struct.unpack_from('<H',b,r)[0]; V=np.frombuffer(b,'<f4',k*3,r+2).reshape(-1,3)[:,[0,2,1]]
                            if c==0x4140: k=struct.unpack_from('<H',b,r)[0]; U=np.frombuffer(b,'<f4',k*2,r+2).reshape(-1,2)*[1,-1]
                            if c==0x4120:
                                k=struct.unpack_from('<H',b,r)[0]; F=np.frombuffer(b,'<u2',k*4,r+2).reshape(-1,4)[:,:3]
                                for e,g,h in kid(r+2+k*8,s):
                                    if e==0x4130: m,g=z(g); k2=struct.unpack_from('<H',b,g)[0]; fm.append((m,np.frombuffer(b,'<u2',k2,g+2)))
                        for m,ix in fm: R+=[(V[F[x]],U[F[x]],mats.get(m,m)) for x in ix]
    return R
RUNA={0:'ITAR_RUNE_14',1:'ITAR_RUNE_20',2:'ITAR_RUNE_30',3:'ITRW_2H_ORCSTAFF_01'}
def zadanie(a):
    k,arg=a
    try:
        if k=='bud': return nieco(rysuj(bud3ds(arg),128,-.7854 if (arg=='RTS_MAG1' or arg.startswith('RTS_HQ')) else .55,.6 if (arg=='RTS_MAG1' or arg.startswith('RTS_HQ')) else .55,gain=1.9),1)
        if k=='nic': return Image.new('RGBA',(128,128))
        if k=='runa': return nieco(rysuj(mrm(arg[0]),128,arg[1] if len(arg)>1 else 0,arg[1] if len(arg)>1 else 1.35,gain=2.4),1)
        if k=='ork' : return nieco(rysuj(mrm('ITMI_NUGGET_01'),128,.4,.5,gain=2.2),1)
        if k=='baner': import baner; q=baner.plotno(arg); im=Image.new('RGBA',(128,128)); q=q.resize((62,124),Image.LANCZOS); im.paste(q,(33,2),q); return nieco(im,1)
        if k=='log': return nieco(rysuj(log(),128,.6,.45),1)
        d,b,typ=arg; t=postac(d); hum=bool(d.get('head'))
        if typ=='glowa': return nieco(rysuj(t,128,math.pi+.3,.05,.76,1,szer=.9),1)
        im=rysuj(t,128,math.pi-.35,.05,.52,1,szer=.95,gain=1.7) if hum else rysuj(t,128,math.pi+(.8 if typ==3 else -.35),.12,gain=1.7)
        im=nieco(im,1)
        if b: im.alpha_composite(bron(b,66),(62,60))
        return im
    except Exception as e: import traceback; return repr(a)[:80]+traceback.format_exc()[-400:]
def ztex(im,name):
    m=[]; w,h=im.size; r=np.random.default_rng(1)
    while min(im.size)>=8:
        a=np.asarray(im).astype(float); a[...,:3]=np.where(a[...,3:]>0,a[...,:3],14); a=np.clip(np.floor(a/17+r.random(a.shape[:2])[...,None]*(a[...,3:]>0)*[1,1,1,0]+np.array([0,0,0,.5])),0,15).astype(np.uint16)
        m.append((a[...,3]<<12|a[...,0]<<8|a[...,1]<<4|a[...,2]).astype('<u2').tobytes()); im=im.convert('RGBa').resize((im.size[0]//2,im.size[1]//2),Image.BOX).convert('RGBA')
    open(O+name+'-C.TEX','wb').write(b'ZTEX'+struct.pack('<7I',0,6,w,h,len(m),w,h)+bytes((60,60,60,255))+b''.join(m[::-1]))
if __name__=='__main__':
    W=wyglad.wczytaj(); v=zenkit.DaedalusVm.load(wyglad.D); v.register_external_default(lambda s:None)
    def br(n,zap,f,typ):
        if typ==6: return RUNA[f]
        for i in W[n].get('it',[]):
            x=v.init_instance(v.get_symbol_by_index(i),wyglad.DT.ITEM).visual.upper().split('.')[0]
            if x.startswith('ITRW') if typ==2 else x.startswith('ITMW'): return x
        return (zap or '').replace('ITMW2HORC','ITMW_2H_ORC').replace('SWORD01','SWORD_01').replace('AXE01','AXE_01').replace('AXE03','AXE_03') or None
    Z=[('bud',f'RTS_{b}{f}') for f in range(4) for b in('HQ','DOM','KOP','KOS' if f<3 else 'HQ','MAG')]
    Z+=[('post',(W[n],br(n,z,f,t) if t in(1,2,4,5,6) else None,t)) for f in range(4) for t,(n,z) in enumerate(wyglad.JED[f]) if t]
    Z+=[('post',(W[n],br(n,z,wyglad_f,6 if n in('PC_MAGE','ORC_2200_SHAMAN','PC_PSIONIC') else 5),5)) for (n,z),wyglad_f in zip(wyglad.BOH,(1,0,1,3,2,0,0,0))]
    Z+=[('ork',0),('log',0),('post',(W['VLK_501_BUDDLER'],None,'glowa'))]
    for q,f in((35,0),(43,1),(51,2),(18,3)): Z[q]=('bud','RTS_LES%d'%f) # chaty lesniczego w miejscu powtorzonych demonow
    Z2=[('bud','RTS_WIE%d'%f) for f in range(4)]+[('bud','RTS_DOM%s%d'%(o,f)) for f in range(4) for o in('','B','C')]+[('post',(W[n],None,3)) for n in wyglad.DZIKIE]+[('post',(W['SKELETON'],'ITMW_1H_SWORD_OLD_01',1)),('post',(W['ZOMBIE'],None,3))]
    R_=lambda n:('runa',('ITAR_RUNE_%s'%n,)); Z2+=[R_('25'),('post',(W['DEMON'],None,3)),('post',(W['SKELETON'],None,'glowa')),('post',(W['GRD_245_GARDIST'],None,1)),('runa',('OC_SAECKE_01',.6)),R_('22'),R_('27'),R_('09'),R_('02'),R_('07'),R_('04'),R_('20')]
    Z2+=[('baner',f) for f in range(5)]+[('post',(W[n],None,3)) for n in wyglad.WODNE]
    assert len(Z2)<=48,len(Z2); Z2+=[('nic',0)]*(48-len(Z2)) # 112-119: moce z wersji 4.9
    Z2+=[('runa',('MIN_LOB_STONE_V2_30',.6)),R_('42'),R_('18'),R_('21'),R_('26'),R_('06'),('post',(W['UNDEADORCWARRIOR'],None,'glowa')),('runa',('ITAR_SCROLL_34',.9))]
    with ProcessPoolExecutor(6) as ex: R=list(ex.map(zadanie,Z+Z2))
    R,R2=R[:len(Z)],R[len(Z):]; a2=Image.new('RGBA',(1024,1024),(14,14,14,0))
    for i,r in enumerate(R2):
        if isinstance(r,str): print('2:',i,r); continue
        a2.paste(r,(i%8*128,i//8*128))
    ztex(a2,'RTS_ICO2'); a2.save(O+'atlas_b.png'); b2=Image.new('RGBA',a2.size,(38,30,24,255)); b2.alpha_composite(a2); b2.convert('RGB').save(O+'atlas2.png')
    at=Image.new('RGBA',(1024,1024),(14,14,14,0))
    for i,r in enumerate(R):
        if isinstance(r,str): print(i,r); continue
        at.paste(r,(i%8*128,i//8*128))
    old=Image.open(O+'ikony.png').convert('RGBA') if not __import__('os').path.exists('build/kursor.png') else None
    if old is not None: old.crop((192,128,256,192)).resize((128,128),Image.LANCZOS).save('build/kursor.png')
    at.paste(Image.open('build/kursor.png'),(7*128,7*128)); print(len(R),'ikon'); ztex(at,'RTS_ICON'); at.save(O+'atlas_a.png'); bg=Image.new('RGBA',at.size,(38,30,24,255)); bg.alpha_composite(at); bg.convert('RGB').save(O+'atlas.png')
