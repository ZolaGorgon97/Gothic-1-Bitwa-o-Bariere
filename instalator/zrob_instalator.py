# zrob_instalator.py: robi zip z instalatorem, ktory sklada moda u gracza. W zipie nie ma plikow gry. Kod bierze z kopii na GitHub (bez wlasnych map).
import os,re,shutil,sys,zipfile,zenkit
R='E:/Claude/gothic-rts/'; H=(sys.argv[2].replace('\\','/').rstrip('/') if len(sys.argv)>2 else 'E:/Claude/gothic-rts-github')+'/'; T=R+'instalator/'; WER='3.7.1'; CZ=sys.argv[1].replace('\\','/').rstrip('/')+'/' # folder czystej budowy: DLL i naglowki
B=T+'paczka/'; P=B+'program/'
if os.path.isdir(B): shutil.rmtree(B)
os.makedirs(P+'skrypty'); os.makedirs(P+'gotowe')
for m in'wyt orkobj beben art mapa swiat bud teren zbiorka baner ikony ikonbud ikonpost czcionka tytul pack czesci gen kaw komnata modele obozy wyglad zamek'.split():
    s=open(H+m+'.py',encoding='utf-8').read()
    open(P+'skrypty/'+m+'.py','w',encoding='utf-8').write(s)
shutil.copy(T+'voby.py',P+'skrypty/'); shutil.copy(H+'src/plugin.cpp',P+'skrypty/')
open(P+'skladaj.py','w',encoding='utf-8').write(open(T+'skladaj.py',encoding='utf-8').read().replace('@WERSJA@',WER))
shutil.copy(T+'napisy.py',P); shutil.copy(CZ+'build/GothicRTS.dll',P+'gotowe/')
for f in('teren.h','woda.h','mosty.h','font.h'): shutil.copy(CZ+'src/'+f,P+'gotowe/')
shutil.copy(T+'ikona.py',P+'skrypty/'); shutil.copy(R+'Jak dodac muzyke.txt',P+'gotowe/')
v=zenkit.Vfs(); v.mount_disk(CZ+'out/GothicRTS.mod'); L=[]
def go(n):
    for c in n.children: go(c) if c.is_dir() else L.append(c.name.upper())
go(v.root); L=sorted(set(L)|{'RTS_CIEN-C.TEX'}); open(P+'gotowe/spis.txt','w').write('\n'.join(sorted(L)))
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
shutil.copy(R+'Instaluj lub usun mod.bat',B)
shutil.copy('E:/Claude/tools/union/gothic-api/LICENSE',P+'gotowe/LICENCJA_union.txt'); shutil.copy(H+'LICENSE',P+'gotowe/LICENCJA_moda.txt')
t=open(R+'CZYTAJ_TO.txt',encoding='utf-8').read(); assert t.count('URUCHOMIENIE\n')==1; open(B+'CZYTAJ TO.txt','w',encoding='utf-8-sig',newline='\r\n').write(t.replace('URUCHOMIENIE\n',open(T+'dodatek.txt',encoding='utf-8').read()+'URUCHOMIENIE\n'))
print('folder gotowy',round(sum(os.path.getsize(os.path.join(a,f)) for a,_,c in os.walk(B) for f in c)/1e6),'MB')
ZF='E:/Claude/gothic-rts/out/Bitwa o Bariere %s - instalator.zip'%WER
with zipfile.ZipFile(ZF,'w',zipfile.ZIP_DEFLATED) as z:
    for a,_,c in os.walk(B):
        for f in c: q=os.path.join(a,f); z.write(q,os.path.relpath(q,B))
z=zipfile.ZipFile(ZF); print(ZF,round(os.path.getsize(ZF)/1e6),'MB, plikow',len(z.namelist()),'gry w srodku:',[n for n in z.namelist() if re.search(r'(?i)\.(vdf|mod|tex|mrm|3ds|zen|dat|wav|mds)$',n)])
