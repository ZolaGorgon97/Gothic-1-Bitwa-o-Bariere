# Niesienie skrzyni oburacz. Gothic nie ma takiego chodu, wiec skladamy go z dwoch jego wlasnych animacji:
# nogi i tulow z chodu a rece z pozy, w ktorej postac trzyma obie dlonie przed soba.
import struct,re,numpy as np,zenkit
O='E:/Claude/gothic-rts/out/'; GRA='D:/Steam/steamapps/common/Gothic/Data/anims.VDF'
v=zenkit.Vfs(); v.mount_disk(GRA)
def czytaj(n):
    d=bytes(v.find(n+'.MAN').data); i=0; K=[]
    while i<len(d): t,l=struct.unpack_from('<HI',d,i); K.append([t,d[i+6:i+6+l]]); i+=6+l
    return K
def probki(K):
    h=next(c for t,c in K if t==0xa020); a=h.index(b'\n')+1; _,kl,wz=struct.unpack_from('<3I',h,a); d=next(c for t,c in K if t==0xa090)
    return kl,wz,np.frombuffer(d[4:4+4*wz],'<u4'),np.frombuffer(d[4+4*wz:],'<u2').reshape(kl,wz,6).copy(),d[:4+4*wz]
linia=lambda rig,n:'\t\t\tani\t\t\t("s_WalkWL"\t\t\t\t1\t"s_WalkWL"\t\t0.1\t0.1\tM.\t"%s_Niesie.asc"\tF\t0\t%d)'%(rig[:3].capitalize(),n-1)
def zrob(rig,baza,poza,kl):
    H=[n.name for n in zenkit.ModelHierarchy.load(v.find(rig+'.MDH').data).nodes]; K=czytaj(rig+'-'+baza); n,w,ix,S,gl=probki(K); _,_,jx,Z,_=probki(czytaj(rig+'-'+poza)); jx=list(jx); il=0
    for k,i in enumerate(ix):
        if re.search('CLAVICLE|UPPERARM|FOREARM|HAND$|FINGER',H[i]) and i in jx and not H[i].startswith('ZS_'): S[:,k,:3]=Z[kl,jx.index(i),:3]; il+=1
    out=b''
    for t,c in K:
        if t==0xa090: c=gl+S.astype('<u2').tobytes()
        if t==0xa020: c=c.replace(baza.encode(),b'S_WALKWL')
        if t==0xa010: c=c[:16]+b'\\_WORK\\DATA\\ANIMS\\%s_NIESIE.ASC\n'%rig[:3].encode()+linia(rig,n).upper().encode()+b'\n' # silnik porownuje te linie ze skryptem
        out+=struct.pack('<HI',t,len(c))+c
    nm=rig+'_RTSN-S_WALKWL.MAN'; open(O+nm,'wb').write(out); a=zenkit.ModelAnimation.load(out); print(nm,a.name,a.frame_count,'klatek, kosci rak',il)
    return a
def mds(rig,mesh,n):
    open(O+rig+'_RTSN.MDS','w',newline='\r\n').write('Model ("%s")\n{\n\n\tMeshAndTree ("%s" DONT_USE_MESH)\n\n\taniEnum\n\t{\n%s\n\t}\n}\n'%('HuS' if rig=='HUMANS' else 'Orc',mesh,linia(rig,n)))
def szkielet(rig): open(O+rig+'_RTSN.MDH','wb').write(bytes(v.find(rig+'.MDH').data)) # bez niego silnik szuka zrodlowego .ASC i sie wywala
def dlonie(rig,a): # gdzie trzymac skrzynie: srodek miedzy dlonmi wzgledem bioder, w skali modelu
    H=zenkit.ModelHierarchy.load(v.find(rig+'.MDH').data).nodes; nm=[x.name for x in H]; R=[]
    def Q(q): w,x,y,z=q.z,q.w,q.x,q.y; return np.array([[1-2*(y*y+z*z),2*(x*y-z*w),2*(x*z+y*w)],[2*(x*y+z*w),1-2*(x*x+z*z),2*(y*z-x*w)],[2*(x*z-y*w),2*(y*z+x*w),1-2*(x*x+y*y)]]).T
    for f in range(a.frame_count):
        L=[]
        for x in H: T=np.array([[getattr(c,k) for k in'xyzw'] for c in x.transform.columns]).T; L.append(T)
        for k,i in enumerate(a.node_indices): s=a.samples[f*a.node_count+k]; L[i]=np.eye(4); L[i][:3,:3]=Q(s.rotation); L[i][:3,3]=(s.position.x,s.position.y,s.position.z)
        W=[]
        for i,x in enumerate(H): W.append(L[i] if x.parent<0 or x.parent>=len(H) else W[x.parent]@L[i])
        b=W[0][:3,3]; R.append([W[nm.index('BIP01 '+k)][:3,3]-b for k in('L HAND','R HAND','L TOE0','R TOE0')])
    R=np.array(R); print(rig,'dlon L',R[:,0].mean(0).round(),'P',R[:,1].mean(0).round(),'ruch',R[:,0].std(0).round(1),'najnizej',R[:,2:,1].min().round())
def skrzynie(): # skrzynia z ruda i skrzynia z drewnem z modeli gry; srodek na srodku, uchwyt na wysokosci dloni
    import bud; from bud import put,G
    sk=lambda:put(G('DT_CRATE_V1'),s=1)
    for n,t in(('RTS_SKR0',sk()+put([(p*[1,1,.52],u,m) for p,u,m in G('OM_OREHEAP_SMALL_01')],fit=78,y=48)),('RTS_SKR1',sk()+put(G('NC_LOB_LOG1'),fit=96,z=-9,y=50)+put(G('NC_LOB_LOG1'),fit=92,z=9,y=50)+put(G('NC_LOB_LOG1'),fit=88,y=64))): print(n,bud.zapisz(t,n))
if __name__=='__main__':
    for rig,b,p,k,m in(('HUMANS','S_WALKL','T_WATCHFIGHTRANDOM4',10,'Hum_Body_Naked0.ASC'),('ORC','S_WALKL','T_DIALOGGESTURE_02',3,'Orc_Body.asc')):
        a=zrob(rig,b,p,k); mds(rig,m,a.frame_count); szkielet(rig); dlonie(rig,a)
    skrzynie()
