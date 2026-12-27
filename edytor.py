# Buduje mapy narysowane w edytorze w grze (mapy/*.json), instaluje moda i wlacza gre z powrotem. Uruchamia go gra.
import os,re,subprocess,sys,time
R=os.path.dirname(os.path.abspath(__file__))
ZIG=[re.search(r'/e/(\S*zig\.exe)',open(os.path.join(R,'build.sh'),encoding='utf-8').read())[1]]; ZIG='E:/'+ZIG[0]
KOMP=[ZIG,'c++','-target','x86-windows-gnu','-O2','-fno-sanitize=all','-shared','-s','-Wno-everything','-o','build/GothicRTS.dll','src/plugin.cpp']+['-l'+x for x in('user32','gdi32','winmm','comdlg32','ole32','shell32','advapi32','ws2_32')]
def gra(): return b'gothicmod' in subprocess.run(['tasklist'],capture_output=True).stdout.lower()
T0=time.time(); LOG=open(os.path.join(R,'build/budowa.log'),'w',encoding='utf-8')
def lg(t): LOG.write('%5.1f %s\n'%(time.time()-T0,t)); LOG.flush()
def start(k): return subprocess.Popen(k,cwd=R,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,encoding='utf-8',errors='replace',env={**os.environ,'PYTHONIOENCODING':'utf-8'})
def koniec(p,n):
    o=p.communicate()[0]; lg('%s: kod %d'%(n,p.returncode))
    if p.returncode: lg(o); raise RuntimeError(((o or '').strip().splitlines() or ['nieznany błąd'])[-1].replace('BLAD: ',''))
def buduj():
    py=sys.executable; dll=os.path.join(R,'build/GothicRTS.dll')
    for i in range(60):
        if not gra(): break
        if not i: print('  Czekam na zamknięcie gry...',flush=True)
        time.sleep(.5)
    else: raise RuntimeError('Gra nadal działa. Zamknij ją i zbuduj mapę jeszcze raz.')
    def krok(i,n,*k): print('  %d z 4  %s'%(i,n),flush=True); [koniec(start([py]+list(x)),x[0]) for x in k]
    krok(1,'Układ mapy',('mapa.py',)); krok(2,'Woda i mosty',('swiat.py','woda','most'))
    if os.path.exists(dll): os.remove(dll)
    koniec(start([py,'simhash.py']),'simhash.py'); zig=start(KOMP) # kompilacja idzie obok liczenia ziemi
    try: krok(3,'Ziemia i miniatura',('swiat.py','tex','wlasne','bar','swiat'),('ikonbud.py','mapy'))
    finally: o=zig.communicate()[0]; lg('kompilacja: kod %d'%zig.returncode)
    if zig.returncode or not os.path.exists(dll): lg(o); raise RuntimeError('Nie udało się skompilować moda.')
    krok(4,'Pakowanie i instalacja',('pack.py',),('install.py',))
def wlacz(): # wprost, bez pliku bat: inaczej skrypt konczy sie, zanim Windows zdazy uruchomic gre
    S='D:/Steam/steamapps/common/Gothic/system/'; p=subprocess.Popen([S+'GothicMod.exe','-game:GothicRTS.ini','-ini:GothicRTS_ust.ini'],cwd=S,creationflags=0x208,close_fds=True); lg('gra: pid %d'%p.pid); time.sleep(2)
if __name__=='__main__':
    print('\n  Buduję Twoją mapę. Nie zamykaj tego okna, gra włączy się sama.\n',flush=True)
    try: buduj(); print('\n  Gotowe po %d s.'%(time.time()-T0),flush=True)
    except Exception as e: lg('BLAD %s'%e); print('\n  Nie udało się: %s\n'%e); 'bezgry' in sys.argv and sys.exit(1); input('  Naciśnij Enter, żeby wrócić do gry.')
    if 'bezgry' not in sys.argv and not gra(): wlacz()
