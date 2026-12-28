# odczytuje ze skryptow gry uzytkownika wyglad postaci (cialo, glowa, pancerz)
import zenkit,re
from zenkit.daedalus.base import DaedalusInstance as DI, DaedalusInstanceType as DT
D='D:/Steam/steamapps/common/Gothic/_work/DATA/scripts/_compiled/GOTHIC.DAT'
import glob
S=''.join(open(f,encoding='utf-8').read() for f in ['E:/Claude/gothic-rts/src/plugin.cpp']+sorted(glob.glob('E:/Claude/gothic-rts/src/gra/*.h')))
S=re.sub(r'\s*([{},;=])\s*',r'\1',S) # tabele jednostek sa w src/gra, zapis ze spacjami
i=S.index('static const ND NI'); _f=lambda a:re.findall(r'\{"(\w+)",\d,(?:"(\w+)"|0)\}',S[a:S.index('};',a)]); L=_f(i)[:36]+_f(S.index('ND NH[')) # 4x9 jednostek, potem bohaterowie
JED=[L[k*9:k*9+9] for k in range(4)]; BOH=L[36:44]
DZIKIE='WOLF SCAVENGER MOLERAT WARAN SNAPPER LURKER SHADOWBEAST'.split(); NIEUM=['SKELETON','ZOMBIE']; NOWE='TROLL SLEEPER GUR_1200_YBERION KDW_600_SATURAS SLD_700_LEE TPL_1402_GORNATOTH TPL_1439_GORNADRAK GREENGOBBOCLUB UNDEADORCWARRIOR MINECRAWLER MINECRAWLERWARRIOR RAZOR'.split(); WODNE=['SWAMPSHARK','BLOODFLY']
def wczytaj():
    v=zenkit.DaedalusVm.load(D); cur={}
    v.register_external_default(lambda s:None)
    def body(n,bm,bt,sk,hm,ht,tt,arm): cur.update(body=bm,btex=bt,skin=sk,head=hm,htex=ht,arm=arm)
    v.register_external('MDL_SETVISUALBODY',body,DI,str,int,int,str,int,int,int)
    v.register_external('MDL_SETVISUAL',lambda n,m:cur.update(mds=m),DI,str)
    v.register_external('EQUIPITEM',lambda n,it:cur.setdefault('it',[]).append(it),DI,int)
    R={}
    for n in dict.fromkeys([x[0] for x in L]+DZIKIE+NIEUM+WODNE+NOWE):
        cur.clear(); s=v.get_symbol_by_name(n)
        try: a=v.alloc_instance(s,DT.NPC)
        except Exception as e: print('pomijam',n); R[n]={}; continue
        v.global_self=a
        try: v.init_instance_direct(a)
        except Exception as e: print(n,repr(e))
        R[n]=dict(cur)
        if cur.get('arm',-1)>0:
            y=v.get_symbol_by_index(cur['arm']); it=v.init_instance(y,DT.ITEM); R[n]['pancerz']=it.visual_change; R[n]['przedmiot']=it.visual
    return R
if __name__=='__main__':
    for k,x in wczytaj().items(): print(k,x)
