# Trzeci atlas ikon (RTS_ICO3, 8x8 po 128): jednostki, przywodcy, ulepszenia i wieza z wersji 3.8, z modeli gry
import math,numpy as np
from concurrent.futures import ProcessPoolExecutor
from PIL import Image
import wyglad,ikony,ikonpost
from ikonpost import licz,sklej,tlo,TLO,ekwipunek
def rzecz(t,kol,yaw,pit=.35,marg=.86,gain=2.1): im,al=licz(t,yaw,pit,0,1,gain=gain,marg=marg); return sklej(im,al,kol)
def zad(a):
    try:
        k=a[0]
        if k=='kat': import modele38 as m; r=[(p*[1,1,1],u,t) for p,u,t in m.katapulta(a[1])]; q=-.95; R=np.array([[1,0,0],[0,math.cos(q),-math.sin(q)],[0,math.sin(q),math.cos(q)]]); r+=[(p@R.T+[0,75,10],u,t) for p,u,t in m.ramie()]; return rzecz(r,TLO[a[1]],math.pi-.75,.42)
        if k=='xar': import modele38 as m; return rzecz(m.wiezaX(),(120,70,150),.785,.45,.97)
        if k=='ruda': from modele import mrm; import bud; return rzecz(bud.put(mrm('MIN_ORE_BIG_V1'),fit=100)+bud.put(mrm('MIN_LOB_STONE_V2_30'),fit=70,x=62,z=-40)+bud.put(mrm('MIN_LOB_STONE_V2_30'),fit=60,x=-60,z=-36),(80,140,255),.5,.5,.8)
        if k=='kuz': import ikonbud; return ikonbud.obraz('RTS_KUZ%d'%a[1]).convert('RGBa').resize((128,128),Image.LANCZOS).convert('RGBA')
        if k=='mur': import ikonbud; return ikonbud.obraz('RTS_MR%d'%a[1]).convert('RGBa').resize((128,128),Image.LANCZOS).convert('RGBA')
        if k=='ulep':
            from modele import mrm; import bud; q=a[1]; M=lambda n,**w: bud.put(mrm(n),**w)
            t,kol,yaw,pit=[lambda:(M('ITMW_2H_SWORD_01'),(150,120,70),.5,.3),lambda:(M('OC_WEAPON_WALLARMOR'),(120,125,140),math.pi,.1),lambda:(M('ITMI_NUGGET_01',fit=60)+M('ITMI_NUGGET_01',fit=52,x=46,z=-20,yaw=1.2)+M('ITMI_NUGGET_01',fit=46,x=-44,z=-24,yaw=2.4)+M('ITMI_NUGGET_01',fit=44,x=4,z=-2,y=30,yaw=3.3),TLO[0],.4,.5),
                lambda:(M('ITMW_2H_SWORD_01'),TLO[1],.5,.3),lambda:(M('ITMI_PLANTS_SWAMPHERB_01'),TLO[2],.5,.25),lambda:(M('ITMW_2H_ORCAXE_04'),TLO[3],.5,.3),lambda:(M('MIN_LOB_STONE_V2_30'),TLO[3],.6,.4)][q]()
            if q in(0,3,5): # bron po skosie, na cala ikone
                im=sklej(np.zeros((640,640,3)),np.zeros((640,640)),kol).convert('RGBA'); b=ikony.bron('ITMW_2H_ORCAXE_04' if q==5 else 'ITMW_2H_SWORD_01',116).convert('RGBA'); im.alpha_composite(b,((128-b.width)//2,(128-b.height)//2))
            else: im=rzecz(t,kol,yaw,pit)
            if q==3: r=ikony.rysuj(mrm('ITAR_RUNE_20'),64,0,1.35,gain=2.6); im=im.convert('RGBA'); im.alpha_composite(r.convert('RGBA'),(60,58))
            return im
        if k=='roz': import ikonroz; return ikonroz.ikona(a[1:]).convert('RGBA')
        d,b,typ,f=a[1:]; t=ikony.postac(d)
        if typ=='cale': im,al=licz(t,math.pi+.55,.1,.30,1,szer=1.0,gain=2.0)
        elif typ=='bok': im,al=licz(t,-math.pi/2-.55,.12,0,1,gain=2.0,marg=.92)
        elif typ=='para':
            t2=ikony.postac(a[2]); t=[(p+[34,0,0],u,x) for p,u,x in t]+[(p+[-34,0,18],u,x) for p,u,x in t2]; im,al=licz(t,math.pi-.1,.03,.60,1,szer=1.1,gain=1.7); return sklej(im,al,TLO[f])
        else: im,al=licz(t,math.pi-.38,.03,.55,1,szer=1.0,gain=1.7)
        return sklej(im,al,TLO[f],ekwipunek(b) if b else None)
    except Exception: import traceback; return str(a)[:60]+traceback.format_exc()[-600:]
def main():
    from swiat import zapisz1
    W=wyglad.wczytaj(); r=dict(W['PC_HERO']); r['pancerz']='Hum_MAGIE_ARMOR.asc'
    U='ITMW_2H_SWORD_SLEEPER_01'
    L=[('kat',0),('kat',1),('kat',2),('p',W['TROLL'],None,'cale',3),('p',W['TPL_1402_GORNATOTH'],'ITMW_2H_SWORD_LIGHT_01','',2),('p',W['GUR_1200_YBERION'],None,'',2),('p',W['SLEEPER'],None,'cale',3),('p',W['KDW_600_SATURAS'],W['SLD_700_LEE'],'para',1),('p',W['SLD_700_LEE'],'ITMW_2H_SWORD_01','',1),
       ('p',r,None,'',1),('p',W['PC_HERO'],U,'',1),('p',W['EBR_102_ARTO'],'ITMW_2H_SWORD_01','',0),('ruda',),('p',W['TPL_1439_GORNADRAK'],None,'',2),('xar',),('p',W['KDW_600_SATURAS'],None,'',1),('p',W['GREENGOBBOCLUB'],None,'cale',3),('p',W['UNDEADORCWARRIOR'],None,'',3),('p',W['MINECRAWLER'],None,'cale',3),('p',W['MINECRAWLERWARRIOR'],None,'cale',3),('p',W['RAZOR'],None,'bok',3)]
    import ikonroz; L+=[('roz',)+q for q in ikonroz.LISTA]
    assert len(L)==49,len(L)
    L+=[('kuz',f) for f in range(4)]+[('ulep',k) for k in range(7)]+[('mur',f) for f in range(4)] # 241-244 kuznie, 245-251 ulepszenia kuzni, 252-255 mury
    with ProcessPoolExecutor(6) as ex: R=list(ex.map(zad,L))
    at=Image.new('RGBA',(1024,1024),(0,0,0,0)); s=Image.new('RGB',(8*200,800),(20,18,16))
    for i,x in enumerate(R):
        if isinstance(x,str): print(i,x); continue
        at.paste(x,(i%8*128,i//8*128)); q=x.resize((196,196)); s.paste(q,(i%8*200,i//8*200),q)
    zapisz1(at,'RTS_ICO3','DXT3'); s.save(ikony.O+'a.png'); print(len(R),'ikon')
if __name__=='__main__': main()
