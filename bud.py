# Sklada budynki frakcji z geometrii gry zainstalowanej u uzytkownika (wyciete domy z mapy swiata + modele z meshes.VDF)
import sys; from kaw import *; from modele import mrm; import gen
def norm(tr,flip=0):
    return [(p,u,t) if not flip else (p[[0,2,1]],np.asarray(u)[[0,2,1]],t) for p,u,t in tr if t]
def put(tr,s=1,yaw=0,x=0,z=0,y=0,fit=None,base=None):
    """srodek w xz na (x,z), podstawa na y; fit=docelowy wiekszy wymiar w poziomie"""
    A=np.concatenate([t[0] for t in tr]); c,q=math.cos(yaw),math.sin(yaw); R=np.array([[c,0,q],[0,1,0],[-q,0,c]]); B=A@R.T; mi,ma=B.min(0),B.max(0)
    if fit: s=fit/max(ma[0]-mi[0],ma[2]-mi[2])
    o=np.array([(mi[0]+ma[0])/2,mi[1] if base is None else base,(mi[2]+ma[2])/2])
    return [((p@R.T-o)*s+np.array([x,y,z]),u,t) for p,u,t in tr]
def C(n,y0=-9999,y1=9999,ex=None,box=None): return norm(tri(cut(*(box or K[n]),y0,y1,ex)))
def G(n): return norm(mrm(n),0)
def ork(x,z,r):
    m=np.array([bool(re.search('SKULLTEETH|TEXTIL|ORKODTRNCWANDDAFL',a[1])) for a in MT]); return norm(tri(np.where((mn[:,0]>x-r)&(mx[:,0]<x+r)&(mn[:,2]>z-r)&(mx[:,2]<z+r)&m[TM])[0]))
O1,O2=(-24943,-24644,430),(-24023,-24278,480)
deg=math.radians
def bud(f,k):
    heap=lambda x,z,w=330: put(G('OM_OREHEAP_SMALL_01'),x=x,z=z,fit=w,y=-12)+put(G('MIN_ORE_BIG_V1'),x=x,z=z,fit=w*.6,y=20)
    if k=='LES': # chata lesniczego: domek frakcji, sagi drewna, pniaki i mlode drzewka
        dom={0:lambda:put(G('OW_LONEHUT'),fit=600,yaw=deg(-20),x=-120,z=130),1:lambda:put(G('OW_PLANKHUTII'),fit=760,x=-90,z=130),2:lambda:put(G('MIN_LOB_SOLDIERSHUT'),fit=620,yaw=deg(70),x=-110,z=130),3:lambda:put(ork(*O2),fit=560,x=-130,z=130)}[f]()
        return dom+put(G('OC_FIREWOOD_V1'),fit=300,x=250,z=-310)+put(G('OC_FIREWOOD_V3'),fit=260,x=-60,z=-340,yaw=.4)+put(G('NC_LOB_LOG1'),fit=430,x=340,z=60,yaw=deg(80))+put(G('NC_LOB_LOG2'),fit=400,x=250,z=-90,yaw=deg(8))+sum([put([(p,u,t.replace('MOWOTREETOP','RTS_LISC')) for p,u,t in G('OW_LOB_TREE_V5')],fit=230,x=x,z=z,yaw=x) for x,z in((-360,-330),(370,350),(200,390))],[])
    if k in('DOMB','DOMC','WIE'): return nowe(f,k)
    if f==0:
        tower=lambda h: C('s_wieza',2300-h,ex='FENSTERX')
        if k=='HQ':  import zamek; return [(p*1.45,u,t) for p,u,t in zamek.zamek(put,norm,G)] # prawdziwy zamek Starego Obozu
        if k=='DOM': return put(G('OW_LONEHUT'),fit=700,yaw=deg(15))
        if k=='KOP': return put(G('OC_OLDSAWHOUSE_V1'),fit=1100,z=130)+heap(-330,-330)+put(G('OM_OREBOX_01'),s=1.3,x=60,z=-420)+put(G('OM_OREBOX_01'),s=1.3,x=330,z=-400,yaw=.5)
        if k=='KOS': return koszary0()
        if k=='MAG': return put(C('s_wieza',1500),s=.31)
    if f==1:
        if k=='HQ':  import obozy; return obozy.nowy(put,G,1960)
        if k=='DOM': return put(C('n_L',2380,ex='SAND|GREY|BROWNSTONE'),fit=740,yaw=deg(-20))
        if k=='KOP': return put(G('OW_PLANKHUTII'),fit=1150,z=100)+heap(-300,-380)+put(G('OM_OREBOX_01'),s=1.3,x=300,z=-330)
        if k=='KOS': return put(C('n_krata',1440,ex='BROWNSTONE|SAND'),fit=1130,yaw=deg(20))
        if k=='MAG': import komnata; return komnata.komnata(put,G) # siedziba Magow Wody
    if f==2:
        if k=='HQ':  import obozy; return obozy.swiatynia(put,G,1960)
        if k=='DOM': return put(C('b_dom'),fit=720,yaw=deg(25))
        if k=='KOP': return put(C('b_dlugi',ex='FLSTEG'),fit=1000,z=130)+heap(-300,-370)+put(G('OM_OREBOX_01'),s=1.3,x=250,z=-400)
        if k=='KOS': return put(C('b_k1',-3460,ex='FLSTEG'),fit=1130,yaw=deg(18))
        if k=='MAG': return put(G('OW_FOCUSPLATTFORM'),fit=780)+put(C('b_dom'),fit=500,yaw=deg(25),y=85)+sum([put(G('PC_LOB_FIREBOWL'),s=1.1,x=a*270,z=-200,y=60) for a in(-1,1)],[])
    if f==3:
        sk=lambda x,z,y=0:put(G('ORC_SKULLSONSTAFF'),s=2.2,x=x,z=z,yaw=x*.01,y=y)
        if k=='HQ':  import obozy; return obozy.orkowie(put,G,1960,ork(*O1))
        if k=='DOM': return put(ork(*O1),fit=700)
        if k=='KOP': return put(ork(*O2),fit=640,x=-220,z=180)+put(G('MIN_LOB_STONE_V2_30'),s=.75,x=300,z=220)+heap(280,-280,420)+put(G('ORC_BROKENCART'),s=.9,x=-270,z=-380)
        if k=='MAG': return put(G('OW_FOCUSPLATTFORM'),fit=780)+put(ork(*O2),fit=430,y=85,z=70)+sk(-250,-160,60)+sk(250,-160,60)+put(G('ORC_FIREPLACE_V1'),s=1.3,y=85,z=-250)
def g(n,s=1,x=0,z=0,yaw=0,y=0,fit=None): return put(G(n),s=s,x=x,z=z,yaw=deg(yaw),y=y,fit=fit)
def odkr(t,y): return [x for x in t if x[0][:,1].mean()<y] # bez dachu: na pomoscie stoi trzech strzelcow
def drabina(x,z,h,yaw=0,y=0,pochyl=.1): # drabina z gry, docieta skala do wysokosci pomostu; stoi z przodu wiezy (-z) i opiera sie o nia
    import zenkit; v=zenkit.Vfs(); v.mount_disk('D:/Steam/steamapps/common/Gothic/Data/anims.VDF'); m=zenkit.Model.load(v.find('LADDER_10.MDL').data).mesh.attachments['BIP01 LADDER']; Q=np.array([(p.x,p.y,p.z) for p in m.positions],float); R=[]
    for b in m.submeshes:
        W=b.wedges
        for t in b.triangles: w=[W[i] for i in t.wedges]; R.append((Q[[a.index for a in w]],np.array([(a.texture.x,a.texture.y) for a in w]),b.material.texture))
    A=np.concatenate([t[0] for t in R]); o=np.argsort(np.ptp(A,0)); M=np.zeros((3,3)); M[o[2],1]=M[o[1],0]=M[o[0],2]=1 # najdluzszy bok w gore, najkrotszy w glab
    if np.linalg.det(M)<0: M[o[0],2]=-1
    R=[(p@M,u,t) for p,u,t in R]; A=np.concatenate([t[0] for t in R]); e=np.ptp(A,0)
    mi=A.min(0); c=(A.min(0)+A.max(0))/2; sy=h/e[1]; sx=95/e[0]; o=[]
    for p,u,t in R: q=(p-[c[0],mi[1],c[2]])*[sx,sy,sx]; q[:,2]-=(h-q[:,1])*pochyl; o.append((q,u,t))
    a,b=math.cos(deg(yaw)),math.sin(deg(yaw)); M=np.array([[a,0,b],[0,1,0],[-b,0,a]]); return [(q@M.T+[x,y,z],u,t) for q,u,t in o]
def nowe(f,k): # odmiany chat (B, C) i wieze straznicze, wszystko z modeli gry
    if k=='WIE':
        if f==0: return odkr(g('OW_LOOKOUT',.66,0,0),1000)+sum([g('OW_PALISSADE',x=x,z=z,yaw=a,fit=330) for x,z,a in((-150,-265,8),(-265,120,95),(165,262,185),(265,-110,275))],[])+g('OC_LOB_FLAG_SMALL',.95,-60,-215,0,430)+drabina(105,-190,850)
        if f==1: return put(C('n_krata',ex='BROWNSTONE|SAND'),s=.29,yaw=0)+odkr(g('OW_LOOKOUT',.56,-15,20,0,185),1040)+drabina(-15,-165,660,0,255) # lita podstawa z bali Nowego Obozu
        if f==2:
            w=g('OW_LOOKOUT',.62); h=max(t[0][:,1].max() for t in w); w=[t for t in w if t[0][:,1].min()<h*.72]; h=h*.62/.8
            return w+drabina(0,-172,800)+sum([g('PC_LOB_FIREBOWL',1.,a*235,-235) for a in(-1,1)],[])
        return g('ORC_TOWER_V01',.72)+drabina(0,-262,590,pochyl=.14)+sum([g('ORC_SKULLSONSTAFF',2.,a*250,-290,a*20) for a in(-1,1)],[])
    B=k=='DOMB'
    if f==0: return g('MIN_LOB_SOLDIERSHUT',fit=640,yaw=70,z=60)+g('OC_BARREL_V1',1.2,-270,-270)+g('OC_BARREL_V1',1.2,-170,-310)+g('OC_SAECKE_01',1.3,230,-280) if B else g('OW_LONEHUT',fit=560,yaw=-75,x=-50,z=90)+g('OW_TUNNELCOVER',.75,190,-190,20)+g('OC_FIREWOOD_V1',fit=250,x=-230,z=-290)
    if f==1: return put(C('n_maly'),fit=740,yaw=deg(15)) if B else g('OW_PLANKHUTII',fit=700,yaw=110)+g('OC_SAECKE_02',1.3,-60,-60)
    if f==2: return put(C('b_d2'),fit=640,yaw=deg(-60)) if B else put(C('b_dom'),fit=470,yaw=deg(-30),x=-140,z=120)+put(C('b_d2'),fit=420,yaw=deg(50),x=170,z=-130)+g('PC_LOB_FIREBOWL',.9,-220,-250)
    return put(ork(*O2),fit=700) if B else put(ork(*O1),fit=560,yaw=deg(140),z=80)+g('ORC_SKULLSONSTAFF',2.,-270,-250)+g('ORC_FIREPLACE_V1',1.1,170,-270)
def koszary0(): # mniejsze koszary: dom z czerwonym dachem i plac cwiczen
    d=put(C('s_dom2',-520),fit=690,yaw=deg(180),x=110,z=170)
    return d+g('OC_LOB_BOWTRAIN',1.05,-430,330,125)+g('OC_LOB_BOWTRAIN',1.05,-450,90,115)+g('OC_WEAPON_SHELF_NEW_V1',1.1,-330,-350,180)+g('OC_WEAPON_SHELF_NEW_V2',1.1,-190,-380,190)+g('OC_LOB_FLAG_SMALL',.75,-60,-205,0,70)+g('OC_LOB_FLAG_SMALL',.75,290,-205,0,70)+g('OW_PALISSADE',fit=300,x=-520,z=-120,yaw=90)+g('OC_BARREL_V1',1.1,480,-250)+g('OC_BARREL_V2',1.1,420,-330)
def jaskinia(): # skalny kopiec z ciemnym wylotem na (-x,-z)
    q=2**.5/2; R=[]
    def k(n,l,b,y,fit,yaw): R.extend(put(G(n),fit=fit,x=-l*q+b*q,z=-l*q-b*q,y=y,yaw=deg(yaw)))
    A,B,D='MIN_LOB_STONE_V2_30','MIN_LOB_STONE_V3_40','MIN_LOB_STONE_V1_30'
    k(A,190,-330,-60,470,20); k(A,190,330,-60,480,200); k(A,120,0,265,760,-45); k(B.replace('V3_40','V2_30'),-230,-250,-80,760,70); k(A,-230,260,-80,760,250); k(A,-330,0,-60,820,130); k(A,-150,0,300,700,10); k(D,330,-430,-20,190,40); k(D,360,410,-30,160,10)
    m=[]; 
    for y0,y1,l in((0,330,30),):
        p=[np.array([-l*q+b*q,y,-l*q-b*q],float) for b,y in((-260,y0),(260,y0),(260,y1),(-260,y1))]; m=[(np.array([p[a] for a in t]),np.zeros((3,2)),'RTS_CIEN.TGA') for t in((0,1,2),(0,2,3),(0,2,1),(0,3,2))]
    return R+m+g('ORC_SKELETON_V1',1.2,-330,-250,30,2)
def kopiec(): # superbron: kopa rudy Magow Wody, krysztaly na szczycie i krag ognisk
    R=[(p*np.array([1,1.35,1]),u,t) for p,u,t in put(G('NC_OREHEAP'),fit=1000,y=-15)]
    for x,z,y,s,a in((0,0,330,1.5,0),(-150,-190,200,1.25,1.9),(190,-90,215,1.2,3.6),(60,220,190,1.3,5),(-260,120,110,1.1,2.4),(270,190,70,1.,.7)): R+=[(p*np.array([1,1.9,1])-np.array([0,y*.9,0]),u,t) for p,u,t in put(G('MIN_ORE_BIG_V1'),s=s,x=x,z=z,y=y,yaw=a)]
    for i in range(6): a=i*60+30; R+=g('PC_LOB_FIREBOWL',1.15,520*math.cos(deg(a)),520*math.sin(deg(a)),a)
    for i in range(12): a=i*30+15; R+=g('MIN_LOB_STONE_V2_30',1,510*math.cos(deg(a)),510*math.sin(deg(a)),a*3,-20,110+(i*37)%50)
    return R
def korony(tr): # liscie dwustronne
    return tr+[(p[[0,2,1]],np.asarray(u)[[0,2,1]],t) for p,u,t in tr if 'LISC' in t]
def zapisz(tr,name,czesc=0):
    if '_LES' in name: tr=korony(tr)
    if name[:-1]=='RTS_HQ' and not czesc: # skompilowany model >1 MB wywala silnik: cztery czesci, w grze zawsze razem
        tr=sorted(tr,key=lambda t:t[2]); k=len(tr)//4+1; return sum(zapisz(tr[i*k:(i+1)*k],name+c,1) for i,c in enumerate(('','B','C','D')))
    m=gen.M(); 
    for p,u,t in tr: m.tri(t.rsplit('.',1)[0].upper(),tuple(map(tuple,p.tolist())),tuple(map(tuple,np.asarray(u).tolist())))
    return m.write(name)
if __name__=='__main__':
    gen.bld(3,'MAG').write('RTS_MAG3') # tylko do arkusza ikon
    # orientacja scian: dach (normalna w gore) musi miec ten sam zwrot co w generatorze (cross.y<0)
    for n,tr in(('swiat',C('b_dom')),('mrm',G('OW_LONEHUT')),('ork',ork(*O1))):
        hi=np.concatenate([t[0] for t in tr])[:,1]; y=np.percentile(hi,80); print(n,'zwrot',round(sum(np.cross(p[1]-p[0],p[2]-p[0])[1] for p,u,t in tr if p[:,1].mean()>y)))
    im=Image.new('RGB',(9*380,4*380)); d=ImageDraw.Draw(im)
    for f in range(4):
        for i,k in enumerate(('DOMB','DOMC','WIE','HQ','DOM','KOP','KOS','MAG','LES')):
            if f==3 and k in('KOS','MAG'): continue
            tr=bud(f,k); q=np.concatenate([t[0] for t in tr]); w=(q.max(0)-q.min(0)).astype(int); n=zapisz(tr,'RTS_%s%d'%(k,f))
            im.paste(render(tr,380,pit=.95),(i*380,f*380)); d.text((i*380+4,f*380+4),'%s%d %s %d'%(k,f,w,n),fill=(255,255,0))
    q=lambda n,s,x,z,yaw=0,y=0: put(G(n),s=s,x=x,z=z,yaw=yaw,y=y)
    ruda=q('OM_OREHEAP_SMALL_01',1.5,0,0,0,-60)+q('MIN_ORE_BIG_V1',2.3,0,0,0,30)+q('MIN_ORE_BIG_V1',1.5,-230,-170,1.9,0)+q('MIN_ORE_BIG_V1',1.6,230,130,3.6,10)+q('MIN_ORE_BIG_V1',1.2,190,-230,5,0)
    ruda=[(p*np.array([1,1.7,1]),u,t) for p,u,t in ruda]; print('RTS_ORE',zapisz(ruda,'RTS_ORE'))
    # liscie z gry, rozjasnione do widoku z gory (tekstura powstaje lokalnie z plikow gry)
    def ztexm(im,name):
        M=[]; w,h=im.size
        while min(im.size)>=8: a=np.asarray(im).astype(np.uint16)>>4; M.append((a[...,3]<<12|a[...,0]<<8|a[...,1]<<4|a[...,2]).astype('<u2').tobytes()); im=im.resize((im.size[0]//2,im.size[1]//2),Image.BOX)
        import struct; open(gen.O+name+'-C.TEX','wb').write(b'ZTEX'+struct.pack('<7I',0,6,w,h,len(M),w,h)+bytes((60,90,40,255))+b''.join(M[::-1]))
    for k,wz in(('01',(1.2,1.4,.95)),('02',(1.45,1.85,1.05)),('03',(1.35,1.6,1.))):
        a=tex('MOWOTREETOP%s.TGA'%k).astype(float).copy(); a[...,:3]=np.clip(a[...,:3]*np.array(wz),0,255); ztexm(Image.fromarray(a.astype(np.uint8)),'RTS_LISC'+k)
    # drzewa z gry: korony dwustronne, zeby z gory nie bylo dziur
    for i,(n,h) in enumerate((('OW_LOB_TREE_V5',880),('OW_LOB_TREE_V2',820),('OW_LOB_TREE_V3',860),('OW_LOB_TREE_V8',840),('OW_LOB_TREE_V4',860),('OW_LOB_TREE_V6',900),('OW_LOB_TREE_V9',700),('OW_LOB_TREE_V10',780),
        ('OW_LOB_TREE_V11',800),('OW_FOREST_TREE_V2',930),('OW_FOREST_TREE_V3',960),('OW_LOB_TREE_V12',720))):
        tr=G(n); q=np.concatenate([t[0] for t in tr]); tr=put(tr,s=h/np.ptp(q[:,1])); R=[]
        for p,u,t in tr:
            R.append((p,u,t))
            if any(x in t for x in('TOP','ROOT','PCODWA')): a=np.cross(p[1]-p[0],p[2]-p[0]); a=a/(np.linalg.norm(a)+1e-6)*2.5; R.append((p[[0,2,1]]+a,np.asarray(u)[[0,2,1]],t))
        R=[(p,u,t.replace('MOWOTREETOP','RTS_LISC')) for p,u,t in R]
        print('RTS_TREE%d'%i,zapisz(R,'RTS_TREE%d'%i))
    # palisady osad: dwa plaszcze z gry na odcinek; orkowa ma zaostrzone pale i czaszki
    pal=lambda x,yaw,h:[(p*np.array([1,h,1]),u,t) for p,u,t in put(G('OW_PALISSADE'),fit=320,x=x,yaw=yaw)]
    print('RTS_PAL0',zapisz(pal(-145,.12,1)+pal(145,-.1,1.06),'RTS_PAL0'))
    print('RTS_PAL1',zapisz(put(G('OW_TROLLPALISSADE'),fit=600,y=-55)+put(G('ORC_SKULLSONSTAFF'),s=1.7,x=285,z=20,y=70),'RTS_PAL1'))
    print('RTS_SUP0',zapisz(kopiec(),'RTS_SUP0'))
    j=jaskinia(); print('RTS_JASK',zapisz(j,'RTS_JASK')); im.paste(render(j,380,yaw=-.785,pit=.6),(6*380,3*380))
    im.save('out/bud.png')
