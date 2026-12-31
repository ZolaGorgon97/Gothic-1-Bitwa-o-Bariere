# skladaj.py GRA CEL: sklada moda z plikow Gothica gracza. CEL/pliki ma potem ten sam uklad co gotowa paczka. Gry nie zmienia.
from napisy import t as NAP
import sys,os,re,shutil,subprocess,time,ctypes,struct
TU=os.path.dirname(os.path.abspath(__file__)); GRA,CEL=(os.path.abspath(p) for p in sys.argv[1:3]); W=os.path.join(CEL,'praca'); PL=os.path.join(CEL,'pliki'); T0=time.time()
sys.stdout.reconfigure(encoding='utf-8',errors='replace')
def koniec(t): print('\n'+t,flush=True); sys.exit(1)
def krotka(p): # biblioteka do archiwow gry nie zna liter spoza jezyka systemu, wiec w razie potrzeby krotka nazwa 8.3
    if p.isascii(): return p
    b=ctypes.create_unicode_buffer(1024); n=ctypes.windll.kernel32.GetShortPathNameW(p,b,1024); return b.value if n else p
for f in('Data/worlds.VDF','Data/meshes.VDF','Data/anims.VDF','Data/Textures.vdf','_work/DATA/scripts/_compiled/GOTHIC.DAT','system/GothicGame.ini'):
    if not os.path.exists(os.path.join(GRA,f)): koniec(NAP('W folderze gry brakuje pliku %s.\nW Steamie wybierz: Gothic > Właściwości > Zainstalowane pliki > Sprawdź spójność plików gry.')%f)
if not os.path.exists(os.path.join(GRA,'system/GOTHIC.INI')): koniec(NAP('Uruchom najpierw raz zwykłego Gothica i zamknij go, a potem spróbuj jeszcze raz.'))
for f in('palab.ttf','georgiab.ttf'):
    if not os.path.exists('C:/Windows/Fonts/'+f): koniec(NAP('W Windowsie brakuje czcionki %s.')%f)
os.makedirs(W+'/build/k',exist_ok=True); os.makedirs(W+'/out',exist_ok=True); os.makedirs(W+'/src',exist_ok=True)
if shutil.disk_usage(CEL).free<1.5e9: koniec(NAP('Za mało miejsca na dysku z plikami tymczasowymi. Potrzeba 1,5 GB.'))
class MS(ctypes.Structure): _fields_=[('n',ctypes.c_ulong),('o',ctypes.c_ulong)]+[(c,ctypes.c_ulonglong) for c in'abcdefg']
ms=MS(); ms.n=ctypes.sizeof(MS); ctypes.windll.kernel32.GlobalMemoryStatusEx(ctypes.byref(ms)); N=max(1,min(7,(os.cpu_count() or 2)-1,max(2,int((ms.b-1e9)/.55e9)) if ms.b>.9e9 else 1)) # jeden proces to ok. 0,35 GB, a 1 GB zostaje dla reszty komputera
q=lambda p:p.replace('\\','/').replace("'","\\'"); g,w=q(krotka(GRA)),q(W)
if not g.isascii(): # dysk bez krotkich nazw: kopia potrzebnych archiwow, sciezka wzgledna
    g='gra'; os.makedirs(W+'/gra/Data'); os.makedirs(W+'/gra/_work/DATA/scripts/_compiled'); shutil.copy(GRA+'/_work/DATA/scripts/_compiled/GOTHIC.DAT',W+'/gra/_work/DATA/scripts/_compiled/')
    for f in os.listdir(GRA+'/Data'):
        if f.lower().endswith('.vdf') and 'speech' not in f.lower() and 'sound' not in f.lower(): shutil.copy(GRA+'/Data/'+f,W+'/gra/Data/')
for f in os.listdir(TU+'/skrypty'):
    s=open(TU+'/skrypty/'+f,encoding='utf-8').read() if f.endswith('.py') else None
    if s is None: shutil.copy(TU+'/skrypty/'+f,W+'/src/'+f); continue
    s=s.replace('D:/Steam/steamapps/common/Gothic',g).replace('E:/Claude/gothic-rts',w)
    s=re.sub(r'(Pool|Executor)\((\d+)\)',lambda m:'%s(%d)'%(m[1],min(int(m[2]),N)),s).replace('Pool(min(4,','Pool(min(%d,'%min(4,N))
    open(W+'/'+f,'w',encoding='utf-8').write(s)
# krok: (skrypt, od czego zalezy, opis)
K=[ # od tych, na ktore najdluzej czeka reszta
   ('mapa', '', 'układ map'),('wyt', '', 'mapa Gothica'),('art', '', 'kursory i znaki'),('baner', 'wyt art', 'banery'),
   ('orkobj', '', 'miasto orków'),('voby', '', 'obiekty świata'),('beben', '', 'bębny'),('bud', 'wyt orkobj voby beben', 'budynki'),
   ('teren', 'wyt', 'ziemia obozów'),('swiat', 'mapa wyt teren', 'świat, woda i Bariera (najdłuższy krok)'),('zbiorka', 'bud teren baner', 'posterunki'),('osady', 'bud teren baner', 'flagi osad'),('ikony', 'bud art zbiorka', 'ikony'),
   ('ikonbud', 'ikony swiat', 'ikony budynków i map'),('ikonpost', 'ikonbud', 'portrety'),
   ('modele38', 'bud teren', 'katapulty i wieża'),('kuznia', 'bud teren', 'kuźnie'),('mury', 'bud', 'mury twierdz'),('ruiny', 'bud modele38 kuznia mury', 'zniszczone budynki'),('zycie', 'bud kuznia', 'mieszkańcy obozów'),('nosz', 'bud', 'noszenie skrzyń'),('chomik', 'teren', 'bestia'),('ikony38', 'ikonpost modele38 kuznia mury baner', 'nowe ikony'),('ikonkop', 'ikony38', 'ikony ulepszeń'),('obrazy', 'wyt', 'tło menu'),('sniacy', '', 'chodzący Śniący'),
   ('przewodnik', 'teren', 'przewodnicy stad'),('ui_frakcje', 'teren', 'interfejsy frakcji'),('kursory', 'teren', 'kursory frakcji'),('kajdany', 'teren', 'kajdany trolli'),('znaki_kampanii', 'teren', 'znaki kampanii'),('gniazda', 'bud teren', 'legowiska stworów'),
   ('poziomy', 'bud teren', 'znaki poziomów'),('czcionka', 'art', 'czcionka'),('pack', 'zycie nosz chomik kursory kajdany ikonpost ikony38 ikonkop modele38 swiat obrazy zbiorka osady baner sniacy przewodnik ui_frakcje znaki_kampanii gniazda poziomy czcionka ruiny', 'archiwum moda')]
CIEZKIE={'mapa','swiat','ikony','ikonbud','ikonpost','ikony38','kursory'} # same dziela sie na N procesow
def wolno(n): # przy malej pamieci jeden ciezki krok naraz i obok niego najwyzej jeden lekki
    c=len(CIEZKIE&set(IDA)); return len(IDA)<max(1,min(5,N)) and (ms.b>7e9 or not c or n not in CIEZKIE and len(IDA)<(2 if N>1 else 1))
env={k:v for k,v in os.environ.items() if not k.startswith('PYTHON')}; env.update(PYTHONIOENCODING='utf-8',OPENBLAS_NUM_THREADS='1'); ZR=set(); IDA={}; LOG=open(CEL+'/skladanie.log','w',encoding='utf-8')
print(NAP('Składam moda z plików Twojego Gothica. Potrwa to kilka minut, nie zamykaj okna.'),flush=True)
def stop():
    for p,_ in IDA.values(): subprocess.run(['taskkill','/PID',str(p.pid),'/T','/F'],capture_output=True)
try:
    while len(ZR)<len(K):
        for n,d,o in K:
            if n not in ZR and n not in IDA and set(d.split())<=ZR and wolno(n):
                f=open(CEL+'/%s.log'%n,'w',encoding='utf-8'); IDA[n]=(subprocess.Popen([sys.executable,'-E','-s',n+'.py'],cwd=W,stdout=f,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,env=env),time.time())
        if not IDA: koniec(NAP('Złożony mod jest niepełny, brakuje: %s')%', '.join(n for n,d,o in K if n not in ZR)) # nic nie pracuje i nic nie moze ruszyc
        time.sleep(.1)
        for n,(p,t) in list(IDA.items()):
            if p.poll() is None: continue
            del IDA[n]; s=open(CEL+'/%s.log'%n,encoding='utf-8',errors='replace').read(); LOG.write('== %s kod %d %.1f s\n%s\n'%(n,p.returncode,time.time()-t,s)); LOG.flush()
            if p.returncode: stop(); koniec(NAP('Nie udało się: %s.\n%s')%(NAP(dict((a,c) for a,b,c in K)[n]),s.strip().splitlines()[-1][:300] if s.strip() else NAP('brak opisu błędu')))
            ZR.add(n); print('  %2d/%d  %s'%(len(ZR),len(K),NAP(dict((a,c) for a,b,c in K)[n])),flush=True)
except KeyboardInterrupt: stop(); koniec(NAP('Przerwane.'))
# wtyczka jest skompilowana dla tych samych map: dane musza sie zgadzac
ROZ=[f for f in('teren.h','woda.h','mosty.h','font.h') if open(W+'/src/'+f,encoding='utf-8').read()!=open(TU+'/gotowe/'+f,encoding='utf-8').read()]
if ROZ: LOG.write('inne dane niz we wtyczce: %s\n'%ROZ)
if {'font.h'}&set(ROZ): print(NAP('Uwaga: Twój Gothic ma inną czcionkę, napisy mogą wyglądać gorzej.'))
b=open(W+'/out/GothicRTS.mod','rb').read(); n=struct.unpack_from('<I',b,272)[0]; J=set(b[296+80*i:360+80*i].decode('latin1').strip() for i in range(n)); br=[x for x in open(TU+'/gotowe/spis.txt').read().split() if x not in J]
if br: koniec(NAP('Złożony mod jest niepełny, brakuje: %s')%', '.join(br[:8]))
for d in('Data','system','Muzyka RTS'): os.makedirs(PL+'/'+d,exist_ok=True)
shutil.move(W+'/out/GothicRTS.mod',PL+'/Data/GothicRTS.mod'); shutil.copy(TU+'/gotowe/GothicRTS.dll',PL+'/system/GothicRTS.flt'); subprocess.run([sys.executable,'-E','-s','ikona.py',PL+'/system/GothicRTS.ico'],cwd=W,env=env,check=True); shutil.copy(TU+'/gotowe/Jak dodac muzyke.txt',PL+'/Muzyka RTS/Jak dodac muzyke.txt')
# edytor map: Python, skrypty i swiat bez map gracza. Mapy, ktore gracz juz narysowal, od razu dochodza do nowej wersji moda.
E=PL+'/Edytor map RTS'; os.makedirs(E+'/skrypty'); os.makedirs(E+'/dane'); shutil.copytree(TU+'/python',E+'/python',ignore=shutil.ignore_patterns('__pycache__'))
for f in('mapa.py','swiat.py','teren.py','gen.py'): shutil.copy(TU+'/skrypty/'+f,E+'/skrypty/')
shutil.copy(TU+'/skrypty/czesci_ed.py',E+'/skrypty/czesci.py'); shutil.copy(TU+'/skrypty/wlasne.py',E); shutil.copy(W+'/out/RTSWORLD.3DS',E+'/dane/'); MG=os.path.join(GRA,'Edytor map RTS','mapy')
if os.path.isdir(MG) and any(re.match(r'mapa\d\.json$',f) for f in os.listdir(MG)):
    r=subprocess.run([sys.executable,'-E','-s',E+'/wlasne.py','bezgry','MOD='+PL+'/Data/GothicRTS.mod','GRA='+GRA,'MAPY='+MG,'JEZ='+os.environ.get('BOB_JEZ','0')],env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL); LOG.write('mapy gracza: kod %d\n%s\n'%(r.returncode,r.stdout.decode('utf-8','replace'))); shutil.rmtree(E+'/praca',ignore_errors=True)
    if os.path.exists(E+'/budowa.log'): os.remove(E+'/budowa.log')
def ust(t,sek,k,v): # zmienia wpis w ini albo go dodaje
    t,i=re.subn(r'(?mi)^%s=[^\r\n]*'%re.escape(k),lambda m:'%s=%s'%(k,v),t)
    if i: return t
    t,i=re.subn(r'(?mi)^\[%s\][^\r\n]*'%re.escape(sek),lambda m:m[0]+'\n%s=%s'%(k,v),t,count=1); return t if i else t+'\n[%s]\n%s=%s\n'%(sek,k,v)
def czyt(f): return open(os.path.join(GRA,'system',f),encoding='latin1').read()
t=czyt('GothicGame.ini')
for s,k,v in(('INFO','Title','Bitwa o Bariere'),('INFO','Version','@WERSJA@'),('INFO','Authors','ZolaGorgon97'),('INFO','Description','Tryb strategiczny'),('FILES','vdf','GothicRTS.mod'),('SETTINGS','world','RTSWORLD.3DS')): t=ust(t,s,k,v)
open(PL+'/system/GothicRTS.ini','w',encoding='latin1').write(t); t=czyt('GOTHIC.INI')
for s,k,v in(('GAME','playLogoVideos',0),('SOUND','musicEnabled',1),('SOUND','musicVolume',0),('RENDERER_D3D','zFogDisabled',1),('VIDEO','zVidResFullscreenX',1920),('VIDEO','zVidResFullscreenY',1080),('VIDEO','zStartupWindowed',1)): t=ust(t,s,k,v)
open(PL+'/system/GothicRTS_ust.ini','w',encoding='latin1').write(t)
# wlasna kopia programu gry z obrazkiem startowym moda (zasob 169, 500x200, 24 bity); oryginal zostaje bez zmian
from PIL import Image
b=bytearray(open(os.path.join(GRA,'system','GothicMod.exe'),'rb').read()); gl=bytes.fromhex('28000000f4010000c80000000100180000000000')
if b.count(gl)==1:
    m=Image.open(TU+'/skrypty/start%d.jpg'%(int(os.environ.get('BOB_JEZ','0')) if os.environ.get('BOB_JEZ','0') in list('01234') else 0)).convert('RGB'); a=b.index(gl)+40; b[a:a+300000]=m.transpose(Image.FLIP_TOP_BOTTOM).tobytes('raw','BGR')
else: LOG.write('obrazek startowy: nie ma czego podmienic\n')
open(PL+'/system/GothicRTS.exe','wb').write(b)
open(PL+'/Bitwa o Bariere.bat','w',newline='\r\n').write('@echo off\ncd /d "%~dp0system"\nstart "" GothicRTS.exe -game:GothicRTS.ini -ini:GothicRTS_ust.ini\n')
shutil.copy(TU+'/gotowe/Usun Bitwa o Bariere.bat',PL+'/Usun Bitwa o Bariere.bat')
m=round(time.time()-T0); LOG.write('razem %d s, pracownikow %d\n'%(m,N)); print(NAP('Mod złożony w %d min %d s.')%(m//60,m%60),flush=True)
