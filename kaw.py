from czesci import *; from PIL import ImageDraw
V=P[T]; mn,mx=V.min(1),V.max(1)
def cut(x0,x1,z0,z1,y0=-9999,y1=9999,ex=None,m=60):
    ok=(mn[:,0]>x0-m)&(mx[:,0]<x1+m)&(mn[:,2]>z0-m)&(mx[:,2]<z1+m)&(mn[:,1]>y0)&(mx[:,1]<y1)&~GM[TM]
    if ex: r=re.compile(ex); bad=np.array([bool(r.search(m[1])) for m in MT]); ok&=~bad[TM]
    return np.where(ok)[0]
K={'s_gomez':(-3700,-400,-3900,-600),'s_kos':(100,1850,-3650,-1350),'s_wieza':(-5700,-4200,-4050,-2500),'s_dom2':(-1650,750,800,3000),'s_mag':(1500,3950,-150,2000),'s_wiez2':(-5900,-4100,-500,1300),
'n_kar':(-54950,-51800,11200,14250),'n_L':(-50700,-48800,15700,17750),'n_dom':(-49750,-47350,12350,14650),'n_krata':(-48150,-46450,10850,13250),'n_maly':(-54500,-52600,17000,18350),
'b_plat':(50650,53000,-15050,-12350),'b_guru':(53900,56450,-9850,-7150),'b_k1':(46700,48450,-13650,-11850),'b_k2':(48200,50600,-12150,-10350),'b_skora':(55150,58700,-14100,-10600),'b_dom':(54850,55850,-11900,-11000),'b_d2':(45400,46500,-10900,-10100),'b_dlugi':(46100,47450,-15000,-13800),'b_k3':(48650,50600,-14750,-12350)}
if __name__=='__main__':
    im=Image.new('RGB',(5*380,4*380)); d=ImageDraw.Draw(im)
    for i,(n,b) in enumerate(K.items()):
        ix=cut(*b); 
        if not len(ix): print(n,'pusto'); continue
        q=P[T[ix]].reshape(-1,3); print(n,len(ix),q.min(0).astype(int),q.max(0).astype(int),np.percentile(q[:,1],(10,50,90)).astype(int),sorted({MT[a][1][:-4] for a in TM[ix]})[:14])
        im.paste(render(tri(ix),380),(i%5*380,i//5*380)); d.text((i%5*380+4,i//5*380+4),n,fill=(255,255,0))
    im.save('out/kaw.png')
