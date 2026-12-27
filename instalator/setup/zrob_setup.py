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
RM=[(R+a,'readme_%s.txt'%k) for k,a in(('pl','CZYTAJ_TO.txt'),('en','READ_ME.txt'),('de','READ_ME.de.txt'),('ru','READ_ME.ru.txt'),('uk','READ_ME.uk.txt'))]
if len(sys.argv)>4: RM=[(os.path.join(sys.argv[4],f),f) for f in os.listdir(sys.argv[4]) if f.endswith('.txt')]
zbuduj(D+'usun.exe',[(T+'teksty.txt','teksty.txt')]); zbuduj(WY,[(T+'teksty.txt','teksty.txt'),(PACZKA,'paczka.zip'),(D+'usun.exe','usun.exe')]+RM)
shutil.copy(D+'usun.exe',os.path.dirname(os.path.abspath(WY))+'/Aktualizuj-Bitwa-o-Bariere.exe') # aktualizator do osobnego pobrania
shutil.rmtree(D); print(WY,round(os.path.getsize(WY)/1e6,1),'MB')
