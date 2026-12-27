# Sniacy w grze tylko stoi. Tu z jego wlasnej pozy (SLEEPER-S_FISTRUN) powstaje chod i cios: nogi, ramiona i kolysanie tulowia
import struct,math,sys,numpy as np,zenkit
O='E:/Claude/gothic-rts/out/'; GRA='D:/Steam/steamapps/common/Gothic/Data/anims.VDF'
v=zenkit.Vfs(); v.mount_disk(GRA)
def czytaj(n):
    d=v.find(n).data; i=0; K=[]
    while i<len(d):
        t,l=struct.unpack_from('<HI',d,i); K.append([t,d[i+6:i+6+l]]); i+=6+l
    return K
K=czytaj('SLEEPER-S_FISTRUN.MAN'); h=K[1][1]; a=h.index(b'\n')+1; WAR,KLA,WEZ,FPS,FPZ,PMI,PSK=struct.unpack_from('<3I4f',h,a); BB=h[a+28:a+52]
D=K[3][1]; SUM=D[:4+4*WEZ]; S=np.frombuffer(D[4+4*WEZ:],'<u2').reshape(KLA,WEZ,6)
MDH=zenkit.ModelHierarchy.load(v.find('SLEEPER.MDH').data); IM=[n.name.replace('BIP01 ','') for n in MDH.nodes]; RO=[n.parent for n in MDH.nodes]
SKR=2.1/65535 # skala obrotow w pliku (sprawdzana nizej z czytnikiem)
def q_od(r): x=(r.astype(float)-32767)*SKR; return np.concatenate([[math.sqrt(max(0,1-(x*x).sum()))],x])
def mq(q): w,x,y,z=q; return np.array([[1-2*(y*y+z*z),2*(x*y-z*w),2*(x*z+y*w)],[2*(x*y+z*w),1-2*(x*x+z*z),2*(y*z-x*w)],[2*(x*z-y*w),2*(y*z+x*w),1-2*(x*x+y*y)]]).T # silnik trzyma odwrotny obrot
def qm(m):
    m=m.T
    w=math.sqrt(max(0,1+m[0,0]+m[1,1]+m[2,2]))/2
    if w>1e-4: return np.array([w,(m[2,1]-m[1,2])/(4*w),(m[0,2]-m[2,0])/(4*w),(m[1,0]-m[0,1])/(4*w)])
    i=int(np.argmax(np.diag(m))); j,k=(i+1)%3,(i+2)%3; s=math.sqrt(max(1e-12,1+m[i,i]-m[j,j]-m[k,k]))*2; q=np.zeros(4); q[i+1]=s/4; q[j+1]=(m[j,i]+m[i,j])/s; q[k+1]=(m[k,i]+m[i,k])/s; q[0]=(m[k,j]-m[j,k])/s; return q
def spak(q): q=q if q[0]>=0 else -q; return np.clip(np.round(q[1:]/SKR+32767),0,65535)
def poza(R,T): # polozenia w ukladzie modelu
    Wr,Wt=[None]*WEZ,[None]*WEZ
    for i in range(WEZ):
        p=RO[i]
        if p<0: Wr[i],Wt[i]=R[i],T[i]
        else: Wr[i],Wt[i]=Wr[p]@R[i],Wt[p]+Wr[p]@T[i]
    return Wr,Wt
def baza(k): return [mq(q_od(S[k,i,:3])) for i in range(WEZ)],[S[k,i,3:].astype(float)*PSK+PMI for i in range(WEZ)]
def os_(o,g): c,s=math.cos(g),math.sin(g); return {'x':np.array([[1,0,0],[0,c,-s],[0,s,c]]),'y':np.array([[c,0,s],[0,1,0],[-s,0,c]]),'z':np.array([[c,-s,0],[s,c,0],[0,0,1]])}[o]
if __name__=='__main__' and len(sys.argv)>1:
    an=zenkit.ModelAnimation.load(v.find('SLEEPER-S_FISTRUN.MAN').data); s=an.samples[7]; print('czytnik',s.rotation,s.position); print('moje',q_od(S[0,7,:3]),S[0,7,3:]*PSK+PMI)
    R,T=baza(0); W=poza(R,T)[1]
    for i in range(WEZ): print(IM[i],np.round(W[i]).astype(int))
# ---------- nowe animacje ----------
def obroc(R,T,zm): # zm: {kosc:(os swiata, kat)...}; obrot wokol stawu w osiach swiata
    R=[r.copy() for r in R]
    for n,L in zm:
        i=IM.index(n)
        W=poza(R,T)[0]; p=RO[i]; Wp=W[p] if p>=0 else np.eye(3); M=np.eye(3)
        for o,g in L: M=os_(o,math.radians(g))@M
        R[i]=Wp.T@M@Wp@R[i]
    return R
def klatka(R,T): return np.concatenate([np.concatenate([spak(qm(R[i])),np.clip(np.round((T[i]-PMI)/PSK),0,65535)]) for i in range(WEZ)]).astype('<u2')
def gladko(x): x=max(0.,min(1.,x)); return x*x*(3-2*x)
def chod(k,n):
    R,T=baza(0); f=k/n; zm=[]
    zm+=[('SPINE1',[('y',3*math.sin(2*math.pi*f)),('z',2*math.cos(2*math.pi*f))])]
    for st,zn,ph in(('L',-1,0.),('R',1,.5)):
        q=(f+ph)%1 # 0..0.5 noga stoi i cofa sie, 0.5..1 noga w powietrzu idzie do przodu
        yaw=14*(1-4*q) if q<.5 else 14*(-1+2*gladko((q-.5)*2)); w=math.sin(math.pi*(q-.5)*2) if q>.5 else 0
        # lewa noga (x<0) do przodu: obrot wokol pionu o kat dodatni, prawa odwrotnie
        zm+=[(st+' THIGH',[('y',-zn*yaw),('z',zn*15*w)]),(st+' HORSELINK',[('z',-zn*12*w)])]
        a=9*math.sin(2*math.pi*(f+ph)); zm+=[(st+' UPPERARM',[('x',a)]),('UPPERFRONTARM'+st,[('x',-a*.8)])]
    # glowa: przy kazdym kroku kiwa sie i rozglada na boki, szczeki lekko klapia
    sw,ki=math.sin(2*math.pi*f+.6),math.cos(4*math.pi*f)
    zm+=[('TAIL1',[('y',7*math.sin(2*math.pi*f+1))]),('NECK',[('x',5*ki)]),('NECK1',[('y',7*sw),('x',4*ki)]),('NECK2',[('y',6*sw)]),('HEAD',[('y',5*sw),('x',-7*ki)]),('JAWS',[('x',5+5*ki)])]
    T=[t.copy() for t in T]; T[0][1]+=9*math.cos(4*math.pi*f); return klatka(obroc(R,T,zm),T)
def fazy(f,a,b,c): # zamach narasta do a, przechodzi w uderzenie do b, trzyma do c, wraca do konca
    g=gladko(f/a) if f<a else 1-gladko((f-a)/(b-a)) if f<b else 0; u=0 if f<a else gladko((f-a)/(b-a)) if f<b else 1 if f<c else 1-gladko((f-c)/(1-c)); return g,u
def glowa(k,n): # odchyla szyje do tylu z otwarta paszcza i uderza glowa z gory jak waz
    R,T=baza(0); f=k/n; g,u=fazy(f,.3,.43,.55); dr=math.sin(f*70)*2.5*g
    zm=[('SPINE1',[('x',-9*g+13*u)]),('SPINE3',[('x',-10*g+14*u)]),('NECK',[('x',-22*g+17*u)]),('NECK1',[('x',-20*g+15*u),('y',dr)]),('NECK2',[('x',-10*g+12*u)]),('HEAD',[('x',30*g-14*u),('y',-dr)]),('JAWS',[('x',34*g+(30*(1-(f-.36)/.07) if .36<f<.43 else 0))])]
    for st in 'LR': zm+=[('UPPERFRONTARM'+st,[('x',-22*g+30*u)]),(st+' UPPERARM',[('x',-16*g+20*u)])]
    T=[t.copy() for t in T]; T[0][1]+=26*g-40*u; T[0][2]+=-30*g+75*u; return klatka(obroc(R,T,zm),T)
def czar(k,n): # przejmowanie wojska: unosi odnoza, odrzuca glowe w gore i kolysze nia
    R,T=baza(0); f=k/n; g=gladko(f/.2)*(1-gladko((f-.75)/.25)); w=g*math.sin(2*math.pi*f*3); d=g*math.sin(2*math.pi*f*9)*2
    zm=[('SPINE1',[('x',-10*g)]),('SPINE3',[('x',-9*g),('y',4*w)]),('NECK',[('x',-20*g),('y',7*w)]),('NECK1',[('x',-14*g),('y',8*w)]),('HEAD',[('x',14*g),('z',12*w),('y',d)]),('JAWS',[('x',(22+8*math.cos(2*math.pi*f*4))*g)])]
    for st,m in(('L',1),('R',-1)): zm+=[('UPPERFRONTARM'+st,[('x',-26*g+6*w*m),('z',m*14*g)]),(st+' UPPERARM',[('x',-46*g+d),('z',-m*12*g)])]
    T=[t.copy() for t in T]; T[0][1]+=34*g; return klatka(obroc(R,T,zm),T)
MDS=v.find('SLEEPER.MDS').data
NOWE=((b'S_FISTRUNL',b'SLE_WALK_M01.ASC',chod,32,b'\t\t\tani\t\t\t("s_FistRunL"\t\t\t\t1\t"s_FistRunL"\t\t\t0.1\t0.1\tM.\t"Sle_Walk_M01.asc"\tF\t0\t32)\r\n'),(b'S_FISTATTACK',b'SLE_ATTACK_M01.ASC',glowa,30,b'\t\t\tani\t\t\t("s_FistAttack"\t\t\t\t1\t"s_FistRun"\t\t\t0.1\t0.1\tM.\t"Sle_Attack_M01.asc"\tF\t0\t30)\r\n'),
 (b'T_SLECAST',b'SLE_CAST_M01.ASC',czar,45,b'\t\t\tani\t\t\t("t_SleCast"\t\t\t\t\t1\t"s_FistRun"\t\t\t0.1\t0.1\tM.\t"Sle_Cast_M01.asc"\tF\t0\t45)\r\n'))
def plik(n,asc,f,kl,lin):
    k=kl+1; d=np.concatenate([f(i,kl) for i in range(k)]).tobytes(); nx=b'S_FISTRUNL' if n==b'S_FISTRUNL' else b'S_FISTRUN'
    H=h[:2]+n+b'\n'+struct.pack('<3I4f',1,k,WEZ,25.,25.,PMI,PSK)+BB+nx+b'\n'; z=K[2][1][:16]+b'\\_WORK\\DATA\\ANIMS\\'+asc+b'\n'+lin.strip(b'\r\n').upper()+b'\n'
    return b''.join(struct.pack('<HI',t,len(b))+b for t,b in((0xa000,b''),(0xa020,H),(0xa010,z),(0xa090,SUM+d)))
def zrob():
    m=MDS; i=m.index(b'\t\t\tani\t\t\t("t_FistRunTurnL"')
    for n,asc,f,kl,lin in NOWE: open(O+'SLEEPER-'+n.decode()+'.MAN','wb').write(plik(n,asc,f,kl,lin)); m=m[:i]+lin+m[i:]
    open(O+'SLEEPER.MDS','wb').write(m)
if __name__=='__main__' and len(sys.argv)<2:
    zrob()
    for n,*_ in NOWE: a=zenkit.ModelAnimation.load(open(O+'SLEEPER-%s.MAN'%n.decode(),'rb').read()); print(a.name,a.next,a.frame_count,a.node_count,len(a.samples))
    # kontrola: stopy przy ziemi, gdy noga stoi
    for k in(0,8,16,24): 
        s=np.frombuffer(chod(k,32).tobytes(),'<u2').reshape(WEZ,6); W=poza([mq(q_od(s[i,:3])) for i in range(WEZ)],[s[i,3:]*PSK+PMI for i in range(WEZ)])[1]; print(k,'L',W[IM.index('L TOE0')].round(),'R',W[IM.index('R TOE0')].round())
