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
    with ProcessPoolExecutor(6) as ex: R=list(ex.map(zad,L))
    at=Image.new('RGBA',(1024,1024),(0,0,0,0)); s=Image.new('RGB',(8*200,600),(20,18,16))
    for i,x in enumerate(R):
        if isinstance(x,str): print(i,x); continue
        at.paste(x,(i%8*128,i//8*128)); q=x.resize((196,196)); s.paste(q,(i%8*200,i//8*200),q)
    zapisz1(at,'RTS_ICO3','DXT3'); s.save(ikony.O+'a.png'); print(len(R),'ikon')
if __name__=='__main__': main()
