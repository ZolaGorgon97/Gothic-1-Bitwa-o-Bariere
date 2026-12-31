# Doklada mod do gry (tylko nowe pliki). "python install.py usun" cofa instalacje.
import shutil,os,sys,re,glob
G='D:/Steam/steamapps/common/Gothic/'; R='E:/Claude/gothic-rts/'; S=G+'system/'
N=[S+'GothicRTS.flt',S+'GothicRTS.ini',S+'GothicRTS_ust.ini',S+'GothicRTS.cfg',S+'GothicRTS.log',G+'Data/GothicRTS.mod',G+'Bitwa o Bariere.bat',S+'GothicRTS.bmp',S+'GothicRTS.shot',S+'GothicRTS_opcje.ini',G+'Usun Bitwa o Bariere.bat',S+'GothicRTS.ico',S+'GothicRTS.exe']
for f in('Uruchom Gothic RTS.bat','Usun Gothic RTS.bat'): # nazwy sprzed wersji 1.5
    if os.path.exists(G+f): os.remove(G+f)
for f in glob.glob(G+'_work/DATA/MESHES/_compiled/RTS_*')+glob.glob(G+'_work/DATA/MESHES/RTS_*'): os.remove(f)
if 'usun' in sys.argv:
    for f in N:
        if os.path.exists(f): os.remove(f); print('usunieto',f)
    e=G+'Edytor map RTS/' # mapy gracza zostaja
    for d in('python','skrypty','dane','praca'): shutil.rmtree(e+d,ignore_errors=True)
    for f in('wlasne.py','budowa.log'):
        if os.path.exists(e+f): os.remove(e+f)
    for d in(e+'mapy',e):
        if os.path.isdir(d) and not os.listdir(d): os.rmdir(d)
    m=G+'Muzyka RTS/'
    if os.path.exists(m+'Jak dodac muzyke.txt'): os.remove(m+'Jak dodac muzyke.txt')
    if os.path.isdir(m) and not os.listdir(m): os.rmdir(m)
    sys.exit()
shutil.copy(R+'build/GothicRTS.dll',N[0]); shutil.copy(R+'out/GothicRTS.mod',N[5]); shutil.copy(R+'out/GothicRTS.ico',S+'GothicRTS.ico')
import start_exe
try: _j=int(re.search(r'(?m)^jezyk=(\d)',open(S+'GothicRTS_opcje.ini').read())[1])
except Exception: _j=0
start_exe.zrob(_j if _j<5 else 0) # wlasna kopia programu z obrazkiem startowym moda
t=open(S+'GothicGame.ini',encoding='latin1').read()
t=re.sub(r'(?m)^Title=.*','Title=Bitwa o Bariere',t); t=re.sub(r'(?m)^Version=.*','Version=5.5',t); t=re.sub(r'(?m)^Authors=.*','Authors=ZolaGorgon97',t); t=re.sub(r'(?m)^Description=.*','Description=Tryb strategiczny',t)
t=re.sub(r'(?mi)^vdf=.*','vdf=GothicRTS.mod',t); t=re.sub(r'(?m)^world=.*','world=RTSWORLD.3DS',t); open(N[1],'w',encoding='latin1').write(t)
T=len(sys.argv)>1 # tryb testowy
if 1:
    t=open(R+'backup/GOTHIC.INI',encoding='latin1').read(); w,h=(1280,720) if 'okno' in sys.argv else (1920,1080)
    for k,v in {'playLogoVideos':0,'musicEnabled':1,'musicVolume':0,'zFogDisabled':1,'zVidResFullscreenX':w,'zVidResFullscreenY':h,'zStartupWindowed':1}.items(): t=re.sub(r'(?m)^%s=.*'%k,'%s=%s'%(k,v),t)
    open(N[2],'w',encoding='latin1').write(t)
if not T:
    if os.path.exists(S+'GothicRTS_opcje_test.ini'): os.remove(S+'GothicRTS_opcje_test.ini')
    if os.path.exists(N[3]): os.remove(N[3])
else: open(N[3],'w').write('[TEST]\nauto=%d\nwidz=%d\nmapa=%s\nfrakcja=%s\ntempo=%s\nwalka=%s\ntryb=%s\nzen=1\n'%('auto' in sys.argv,'widz' in sys.argv,*[next((a.split('=')[1] for a in sys.argv if a.startswith(k)),d) for k,d in(('mapa=','0'),('frakcja=','0'),('tempo=','1'),('walka=','0'),('tryb=','0'))]))
open(G+'Bitwa o Bariere.bat','w',newline='\r\n').write('@echo off\ncd /d "%~dp0system"\nstart "" GothicRTS.exe -game:GothicRTS.ini -ini:GothicRTS_ust.ini\n')
open(G+'Usun Bitwa o Bariere.bat','w',newline='\r\n').write('@echo off\ncd /d "%~dp0"\nfor %%d in (python skrypty dane praca) do rd /s /q "Edytor map RTS\\%%d" 2>nul\ndel /q "Edytor map RTS\\wlasne.py" "Edytor map RTS\\budowa.log" 2>nul\nrd "Edytor map RTS\\mapy" "Edytor map RTS" 2>nul\ndel /q "Muzyka RTS\\Jak dodac muzyke.txt" 2>nul\nrd "Muzyka RTS" 2>nul\ndel /q "_work\\DATA\\MESHES\\_compiled\\RTS_*" 2>nul\ndel /q system\\GothicRTS.flt system\\GothicRTS.exe system\\GothicRTS.ini system\\GothicRTS_ust.ini system\\GothicRTS.log system\\GothicRTS_opcje.ini Data\\GothicRTS.mod system\\GothicRTS.ico "Bitwa o Bariere.bat" 2>nul\nrd /s /q system\\GothicRTS_yt 2>nul\ndel /q "%USERPROFILE%\\Desktop\\Bitwa o Barier?.lnk" 2>nul\necho Bitwa o Bariere: mod usuniety / removed / entfernt.\npause\ndel /q "%~f0"\n')
for f in (N[7],N[8]):
    if not T and os.path.exists(f): os.remove(f)
if not T: # edytor map: ten sam folder, ktory dostaje gracz z instalatora
    import subprocess; E=G+'Edytor map RTS/'; os.makedirs(E+'mapy',exist_ok=True); shutil.rmtree(E+'skrypty',ignore_errors=True); os.makedirs(E+'skrypty'); os.makedirs(E+'dane',exist_ok=True)
    for f in('mapa','swiat','teren','gen'): shutil.copy(R+f+'.py',E+'skrypty/')
    shutil.copy(R+'czesci_ed.py',E+'skrypty/czesci.py'); shutil.copy(R+'wlasne.py',E); shutil.copy(R+'out/RTSWORLD.3DS',E+'dane/')
    if not os.path.isdir(E+'python'): shutil.copytree(R+'instalator/paczka/program/python',E+'python')
    if glob.glob(E+'mapy/mapa*.json'): print('mapy gracza: kod',subprocess.run([E+'python/python.exe','-E','-s',E+'wlasne.py','bezgry']).returncode)
if not os.path.isdir(G+'Muzyka RTS'): os.mkdir(G+'Muzyka RTS')
shutil.copy(R+'Jak dodac muzyke.txt',G+'Muzyka RTS/Jak dodac muzyke.txt')
print('zainstalowano','test' if T else 'wydanie')
