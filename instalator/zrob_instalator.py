# zrob_instalator.py: robi plik exe z instalatorem, ktory sklada moda u gracza. W srodku nie ma plikow gry. Kod bierze z kopii na GitHub (bez wlasnych map).
import os,re,shutil,subprocess,sys,tempfile,zipfile,zenkit
R='E:/Claude/gothic-rts/'; H=(sys.argv[2].replace('\\','/').rstrip('/') if len(sys.argv)>2 else 'E:/Claude/gothic-rts-github')+'/'; T=R+'instalator/'; WER='5.6'; CZ=sys.argv[1].replace('\\','/').rstrip('/')+'/' # folder czystej budowy: DLL i naglowki
B=T+'paczka/'; P=B+'program/'
if os.path.isdir(B): shutil.rmtree(B)
os.makedirs(P+'skrypty'); os.makedirs(P+'gotowe')
for m in'wyt orkobj beben art mapa swiat bud teren zbiorka osady baner ikony ikonbud ikonpost czcionka pack czesci gen kaw komnata modele obozy wyglad zamek modele38 kuznia mury ruiny zycie nosz chomik gniazda poziomy ikony38 ikonkop sniacy scena przewodnik znaki_obozow ikonroz ui_frakcje kursory kajdany znaki_kampanii czesci_ed wlasne'.split():
    s=open(H+m+'.py',encoding='utf-8').read()
    open(P+'skrypty/'+m+'.py','w',encoding='utf-8').write(s)
shutil.copy(H+'src/chomik.npz',P+'skrypty/'); shutil.copy(T+'voby.py',P+'skrypty/'); shutil.copy(T+'obrazy.py',P+'skrypty/'); from PIL import Image
for f in('tlo_menu','tlo_ladowanie'): Image.open(CZ+'out/%s.png'%f).convert('RGB').resize((2048,1024),Image.LANCZOS).save(P+'skrypty/%s.jpg'%f,quality=93,subsampling=0) # gotowe obrazy sceny, zeby gracz ich nie liczyl
for i in range(5): shutil.copy(CZ+'out/tyt%d.png'%i,P+'skrypty/'); shutil.copy(CZ+'out/start%d.jpg'%i,P+'skrypty/')
import glob; open(P+'skrypty/plugin.cpp','w',encoding='utf-8').write(''.join(open(f,encoding='utf-8').read() for f in [H+'src/plugin.cpp']+sorted(glob.glob(H+'src/gra/*.h')))) # skrypty czytaja z kodu tabele jednostek i kolory
open(P+'skladaj.py','w',encoding='utf-8').write(open(T+'skladaj.py',encoding='utf-8').read().replace('@WERSJA@',WER))
shutil.copy(T+'napisy.py',P); shutil.copy(CZ+'build/GothicRTS.dll',P+'gotowe/')
for f in('teren.h','woda.h','mosty.h','font.h'): shutil.copy(CZ+'src/'+f,P+'gotowe/')
shutil.copy(T+'ikona.py',P+'skrypty/'); shutil.copy(R+'Jak dodac muzyke.txt',P+'gotowe/')
v=zenkit.Vfs(); v.mount_disk(CZ+'out/GothicRTS.mod'); L=[]
def go(n):
    for c in n.children: go(c) if c.is_dir() else L.append(c.name.upper())
go(v.root); L=sorted(x for x in set(L)|{'RTS_CIEN-C.TEX'} if not(x.endswith('.MRM') and x[:-3]+'3DS' in L)); open(P+'gotowe/spis.txt','w').write('\n'.join(sorted(L)))
i=open(H+'install.py',encoding='utf-8').read(); u=re.search(r"open\(G\+'Usun Bitwa o Bariere\.bat','w',newline='\\r\\n'\)\.write\((.*)\)\n",i)[1]; u=eval(u); assert '_compiled' in u
open(P+'gotowe/Usun Bitwa o Bariere.bat','w',newline='\r\n').write(u)
# Python z tego komputera, tylko potrzebne czesci
S=sys.base_prefix.replace('\\','/')+'/'; D=P+'python/'; os.makedirs(D+'Lib/site-packages'); os.makedirs(D+'DLLs')
for f in('python.exe','python3.dll','python312.dll','vcruntime140.dll','vcruntime140_1.dll','LICENSE.txt'): shutil.copy(S+f,D)
for f in os.listdir(S+'DLLs'):
    if not re.match(r'(_test|_tkinter|tcl|tk|_msi|_ssl|libssl|sqlite|_sqlite|py)',f): shutil.copy(S+'DLLs/'+f,D+'DLLs/')
nie=shutil.ignore_patterns('__pycache__','test','tests','idlelib','tkinter','turtledemo','ensurepip','site-packages','lib2to3','*.pyi','*.lib','*.pdb'); shutil.copytree(S+'Lib',D+'Lib',ignore=nie,dirs_exist_ok=True)
V=os.path.dirname(os.path.dirname(zenkit.__file__)).replace('\\','/')+'/'
for f in os.listdir(V):
    if re.match(r'(numpy|pillow|PIL|zenkit)',f): shutil.copytree(V+f,D+'Lib/site-packages/'+f,ignore=shutil.ignore_patterns('__pycache__','tests','*.pyi','*.lib','*.pdb'))
shutil.copy('E:/Claude/tools/union/gothic-api/LICENSE',P+'gotowe/LICENCJA_union.txt'); shutil.copy(H+'LICENSE',P+'gotowe/LICENCJA_moda.txt')
# instrukcje do okna instalatora: jak w paczce, ale z opisem skladania i bez uwagi o plikach gry
RM=tempfile.mkdtemp()+'\\'
for k,f,n,u,w in(('pl','CZYTAJ_TO.txt','URUCHOMIENIE\n','\nUWAGA\n','Mod złożony na Twoim komputerze (Data\\GothicRTS.mod) zawiera elementy z Twojej gry:\njest do własnego użytku, nie publikuj go w internecie.\n'),
    ('en','READ_ME.txt','STARTING THE GAME\n','\nNOTE\n','The mod built on your computer (Data\\GothicRTS.mod) contains parts of your game:\nit is for your own use, do not publish it on the internet.\n'),('de','READ_ME.de.txt','SPIEL STARTEN\n',0,0),('ru','READ_ME.ru.txt','ЗАПУСК ИГРЫ\n',0,0),('uk','READ_ME.uk.txt','ЗАПУСК ГРИ\n',0,0)):
    t=open(R+f,encoding='utf-8').read(); assert t.count(n)==1
    if u: assert t.count(u)==1; t=t[:t.index(u)]+u+w
    open(RM+'readme_%s.txt'%k,'w',encoding='utf-8',newline='\r\n').write(t.replace(n,open(T+('dodatek.txt' if k=='pl' else 'dodatek_%s.txt'%k),encoding='utf-8').read()+n))
# licencje wszystkiego, co jest w srodku
with open(RM+'licencje.txt','w',encoding='utf-8',newline='\r\n') as o:
    for n,f in [('Bitwa o Bariere',H+'LICENSE'),('gothic-api, union-api','E:/Claude/tools/union/gothic-api/LICENSE'),('Python',D+'LICENSE.txt')]+[(os.path.relpath(os.path.join(a,f),D+'Lib/site-packages').replace('\\','/'),os.path.join(a,f)) for a,_,c in os.walk(D+'Lib/site-packages') for f in c if re.match(r'(?i)(licen[sc]e|copying|notice)',f)]: o.write('='*20+' '+n+'\n\n'+open(f,encoding='utf-8',errors='replace').read()+'\n\n')
print('folder gotowy',round(sum(os.path.getsize(os.path.join(a,f)) for a,_,c in os.walk(B) for f in c)/1e6),'MB')
ZF=RM+'paczka.zip'
with zipfile.ZipFile(ZF,'w',zipfile.ZIP_DEFLATED,compresslevel=9) as z:
    for a,_,c in os.walk(B):
        for f in c: q=os.path.join(a,f); z.write(q,os.path.relpath(q,B))
z=zipfile.ZipFile(ZF); print('plikow',len(z.namelist()),'gry w srodku:',[n for n in z.namelist() if re.search(r'(?i)\.(vdf|mod|tex|mrm|3ds|zen|dat|wav|mds)$',n)]); z.close()
subprocess.run([sys.executable,T+'setup/zrob_setup.py',WER,ZF,R+'out/Bitwa-o-Bariere-%s-instalator.exe'%WER,RM],check=True); shutil.rmtree(RM)
