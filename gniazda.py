# legowiska dzikich stworow, zlozone tylko z modeli i tekstur gry; plac 5x5 pol (1000 x 1000)
import math,sys
import numpy as np
from bud import G,put,g,jaskinia,zapisz
from czesci import render
from PIL import Image
def krag(n,k,r,fit,faza=0,y=0,obr=90,naprz=(0,)):
    R=[]
    for i in range(k):
        a=2*math.pi*(i+faza)/k; m=n if isinstance(n,str) else n[i%len(n)]
        R+=g(m,1,r*math.cos(a),r*math.sin(a),-math.degrees(a)+obr+naprz[i%len(naprz)],y,fit)
    return R
def jaja(k,r,s,x=0,z=0,y=0,m='CR_DI_OPENEGG'):
    R=[]
    for i in range(k):
        a=i*2.399; q=r*math.sqrt((i+.4)/k); R+=g(m,s*(.85+.3*((i*7)%5)/5),x+q*math.cos(a),z+q*math.sin(a),i*67,y)
    return R
KAM=['MIN_LOB_STONE_V2_30','MIN_LOB_STONE_V1_30']
def rozciag(tr,y): return [(p*np.array([1,y,1]),u,t) for p,u,t in tr]
def nora(s,kol=1):
    return [(p*s,u,t) for p,u,t in jaskinia()]
def gn(i):
    if i==1: # scierwojady: wieniec z galezi i jaja
        return krag(['NC_LOB_LOG1','NC_LOB_LOG2','PC_LOB_LOG1'],13,300,300,0,0,90,(18,-14,7))+krag(['NC_LOB_LOG2','PC_LOB_LOG2'],10,265,260,.4,45,90,(-16,20))+jaja(6,170,2.2,y=5)+g('ORC_SKELETON_V1',1.6,360,-330,40)
    if i==2: # kretoszczury: nora pod karcza
        return nora(.62)+g('OW_LOB_TREE_ROOT_V2',1,90,110,40,60,620)+krag(KAM,5,400,190,.2,-30)
    if i==3: # jaszczury: jaja miedzy glazami
        return krag(KAM,9,360,290,0,-50,90,(0,40,80))+jaja(9,230,2.4)+g('OW_LOB_DEADTREE_04',1,260,260,0,0,360)
    if i==4: # zebacze: glazy, kosci i jaja
        return nora(.7)+krag(KAM,6,430,250,.3,-40)+g('ORC_SKELETON_V1',2.,-330,-120,20)+g('ORC_SKELETON_V2',2.,-120,-380,100)+g('DT_SKELETON_V01_HEAD',2.2,-330,-330,30)+jaja(4,120,2.4,-150,-150)
    if i==5: # topielce: butwiejace pnie, grzyby i skrzek
        return g('OW_LOB_TREE_ROOT_V1',1,60,60,20,-40,900)+jaja(8,200,2.5,-260,-240)+g('OW_MUSHROOM_V2',1.1,330,-250,40)+g('NC_LOB_LOG1',1,-60,-420,15,0,380)
    if i==6: # cieniostwor: wielka jama pelna kosci
        return nora(1.18)+sum([g('ORC_SKELETON_V%d'%(k%4+1),2.,x,z,k*50) for k,(x,z) in enumerate(((-420,-250),(-250,-430),(-470,-450),(420,-330)))],[])+g('DT_SKELETON_V01',1.7,-120,-470,30)
    if i==7: # weze blotne: kopiec z jajami miedzy korzeniami
        return g('OW_LOB_TREE_ROOT_V1',1,0,0,120,-60,980)+jaja(14,330,3.3,-120,-120,10)+krag(['OW_LOB_TREE_ROOT_V2'],3,380,330,.5,-40)
    if i==8: # krwiopijcy: ul z kokonow na martwym drzewie
        R=g('OW_LOB_DEADTREE_06',.5,0,0,0,-20)
        for k in range(16):
            y=150+k*28; a=k*2.399; r=95*math.sin(math.pi*(k+1.5)/18)+20
            R+=g('CR_DI_OPENEGG',2.3,r*math.cos(a),r*math.sin(a),k*71,y)
        return R+jaja(5,300,1.8)+krag(KAM,4,330,170,.1,-40)
if __name__=='__main__':
    im=Image.new('RGB',(4*480,2*480))
    for i in range(1,9):
        tr=gn(i); q=np.concatenate([t[0] for t in tr]); print(i,(q.max(0)-q.min(0)).astype(int),q.min(0).astype(int),zapisz(tr,'RTS_GN%d'%i))
        im.paste(render(tr,480,yaw=-.785,pit=.75),((i-1)%4*480,(i-1)//4*480))
    im.save('out/a.png')
