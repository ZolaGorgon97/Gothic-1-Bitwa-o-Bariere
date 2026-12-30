# zrob_setup.py WERSJA PACZKA.zip WYNIK.exe [FOLDER z readme_xx.txt i licencje.txt]: jeden plik instalatora z paczka w srodku (kompilator C# z Windows)
import sys,os,subprocess,shutil,tempfile
from PIL import Image,ImageDraw,ImageFont
T=os.path.dirname(os.path.abspath(__file__))+'/'; R=T+'../../'; WER,PACZKA,WY=sys.argv[1:4]; CSC='C:/Windows/Microsoft.NET/Framework64/v4.0.30319/csc.exe'
D=tempfile.mkdtemp()+'\\'
def ikona(f): # sam znak literowy, bez grafik z gry
    S=256; im=Image.new('RGBA',(S,S),(0,0,0,0)); d=ImageDraw.Draw(im); d.rounded_rectangle((8,8,S-9,S-9),44,(58,16,12,255),(196,150,84,255),10); d.text((S/2,S/2+4),'B',font=ImageFont.truetype('C:/Windows/Fonts/palab.ttf',190),fill=(238,206,140,255),anchor='mm'); im.save(f,sizes=[(x,x) for x in(16,24,32,48,64,128,256)])
IK=D+'ikona.ico'
ikona(IK)
open(D+'Setup.cs','w',encoding='utf-8-sig').write(open(T+'Setup.cs',encoding='utf-8').read().replace('@WER@.0.0',(WER+'.0.0')if WER.count('.')==1 else WER+'.0').replace('@WER@',WER))
def zbuduj(wy,zas):
    z=['/resource:%s,%s'%(os.path.abspath(f),n) for f,n in zas]; a=[CSC,'/nologo','/target:winexe','/platform:anycpu','/optimize+','/codepage:65001','/win32icon:'+IK,'/win32manifest:'+os.path.normpath(T+'manifest.xml'),'/out:'+os.path.abspath(wy)]+['/r:System%s.dll'%x for x in('','.Core','.Drawing','.Windows.Forms','.IO.Compression')]+z+[D+'Setup.cs']
    r=subprocess.run(a,capture_output=True); s=(r.stdout+r.stderr).decode('cp852','replace')
    if r.returncode: print(s[:3000]); sys.exit(1)
# tlo i tytuly z menu moda (tlo_menu.py, tytul.py): te same obrazy, ktore paczka i tak zawiera
t=Image.open(R+'out/tlo_menu.png').convert('RGB'); w=round(t.height*960/600); t.crop(((t.width-w)//2,0,(t.width+w)//2,t.height)).resize((1440,900),Image.LANCZOS).save(D+'tlo.jpg',quality=86)
OB=[(D+'tlo.jpg','tlo.jpg')]
for i in range(5): t=Image.open(R+'out/tyt%d.png'%i).convert('RGBA'); t=t.crop(t.getchannel('A').point(lambda v:255*(v>12)).getbbox()); t.thumbnail((840,200),Image.LANCZOS); t.save(D+'tyt%d.png'%i,optimize=True); OB.append((D+'tyt%d.png'%i,'tyt%d.png'%i))
RM=[(R+a,'readme_%s.txt'%k) for k,a in(('pl','CZYTAJ_TO.txt'),('en','READ_ME.txt'),('de','READ_ME.de.txt'),('ru','READ_ME.ru.txt'),('uk','READ_ME.uk.txt'))]
if len(sys.argv)>4: RM=[(os.path.join(sys.argv[4],f),f) for f in os.listdir(sys.argv[4]) if f.endswith('.txt')]
Z=[(T+'teksty.txt','teksty.txt')]+OB; zbuduj(D+'program.exe',Z); zbuduj(WY,Z+[(PACZKA,'paczka.zip'),(D+'program.exe','program.exe')]+RM)
shutil.rmtree(D); print(WY,round(os.path.getsize(WY)/1e6,1),'MB')
