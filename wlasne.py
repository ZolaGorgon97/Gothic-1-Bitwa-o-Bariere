# wlasne.py: buduje mapy gracza z edytora i dokłada je do zainstalowanego moda. Lezy w folderze gry "Edytor map RTS", gra go uruchamia.
# Uklad folderu: mapy/*.json, python/, skrypty/, dane/RTSWORLD.3DS (swiat bez map gracza), praca/ (pliki tymczasowe, mozna skasowac)
import ctypes,os,re,shutil,struct,subprocess,sys,time
TU=os.path.dirname(os.path.abspath(__file__)); GRA=os.path.dirname(TU); W=os.path.join(TU,'praca'); arg=dict(a.split('=',1) for a in sys.argv[1:] if '=' in a)
MOD=arg.get('MOD',os.path.join(GRA,'Data','GothicRTS.mod')); MAPY=arg.get('MAPY',os.path.join(TU,'mapy')); GRA=arg.get('GRA',GRA); CICHO='bezgry' in sys.argv; T0=time.time(); GOT=9
sys.stdout.reconfigure(encoding='utf-8',errors='replace')
JEZ=int(arg.get('JEZ','0') or 0)
N={'Buduję Twoje mapy. Nie zamykaj tego okna, gra włączy się sama.':('Building your maps. Do not close this window, the game will start by itself.','Deine Karten werden gebaut. Schließe dieses Fenster nicht, das Spiel startet von selbst.','Собираю ваши карты. Не закрывайте это окно, игра запустится сама.','Збираю ваші карти. Не закривайте це вікно, гра запуститься сама.'),
'Czekam na zamknięcie gry...':('Waiting for the game to close...','Warte, bis das Spiel beendet ist...','Жду закрытия игры...','Чекаю на закриття гри...'),
'Gra nadal działa. Zamknij ją i zbuduj mapę jeszcze raz.':('The game is still running. Close it and build the map again.','Das Spiel läuft noch. Beende es und baue die Karte noch einmal.','Игра всё ещё работает. Закройте её и соберите карту ещё раз.','Гра досі працює. Закрийте її та зберіть карту ще раз.'),
'Układ mapy':('Map layout','Kartenaufbau','Устройство карты','Будова карти'),'Ziemia, woda i miniatury':('Ground, water and thumbnails','Boden, Wasser und Vorschaubilder','Земля, вода и миниатюры','Земля, вода та мініатюри'),
'Dokładanie do moda':('Adding to the mod','Einfügen in den Mod','Добавление в мод','Додавання до мода'),'Gotowe po %d s.':('Done in %d s.','Fertig nach %d s.','Готово за %d с.','Готово за %d с.'),
'Nie udało się: %s':('Failed: %s','Fehlgeschlagen: %s','Не удалось: %s','Не вдалося: %s'),'Naciśnij Enter, żeby wrócić do gry.':('Press Enter to return to the game.','Drücke Enter, um zum Spiel zurückzukehren.','Нажмите Enter, чтобы вернуться в игру.','Натисніть Enter, щоб повернутися до гри.'),
'Zainstaluj mod jeszcze raz: brakuje plików edytora.':('Install the mod again: editor files are missing.','Installiere den Mod noch einmal: Dateien des Editors fehlen.','Установите мод ещё раз: не хватает файлов редактора.','Встановіть мод ще раз: бракує файлів редактора.'),
'Na mapie %s baza albo ruda jest odcięta górami lub wodą.':('On the map %s a base or ore is cut off by mountains or water.','Auf der Karte %s ist eine Basis oder Erz durch Berge oder Wasser abgeschnitten.','На карте %s база или руда отрезана горами или водой.','На карті %s база або руда відрізана горами чи водою.')}
def t(s): return N[s][JEZ-1] if 0<JEZ<5 and s in N else s
LOG=open(os.path.join(TU,'budowa.log'),'w',encoding='utf-8')
def lg(x): LOG.write('%5.1f %s\n'%(time.time()-T0,x)); LOG.flush()
def pisz(x): print('  '+x,flush=True); lg(x)
def krotka(p): # biblioteka do archiwow gry nie zna liter spoza jezyka systemu
    if p.isascii(): return p
    b=ctypes.create_unicode_buffer(1024); n=ctypes.windll.kernel32.GetShortPathNameW(p,b,1024); return b.value if n else p
def gra(): return b'gothicmod' in subprocess.run(['tasklist'],capture_output=True,creationflags=0x08000000).stdout.lower()
WL=re.compile(r'(?i)^(RTS_M(9|1\d)_|RTS_WODA(9|1\d)-|RTS_WOD(9|1\d)_|RTS_MOST(9|1\d)_|RTS_BAR(9|1\d)[ABC]\.|RTS_ICW-|RTS_MAPY\.DAT)') # pliki map gracza
# ---- archiwum moda ----
D,L=0x80000000,0x40000000
def czytaj(p): # drzewo: lista (nazwa, lista albo (przesuniecie, dlugosc))
    f=open(p,'rb'); h=f.read(296); n,_,_,_,kat,_=struct.unpack_from('<6I',h,272); f.seek(kat); b=f.read(80*n)
    def lista(i):
        o=[]
        while True:
            nz=b[80*i:80*i+64].decode('latin1').strip(); a,d,ty,_=struct.unpack_from('<4I',b,80*i+64); o.append((nz,lista(a) if ty&D else (a,d)))
            if ty&L: return o
            i+=1
    return f,lista(0)
def zapisz(p,f,drzewo): # nowe pliki sa jako bajty, stare jako miejsce w starym archiwum
    rows=[]; q=[(drzewo,None)]
    while q:
        l,par=q.pop(0)
        if par is not None: rows[par][1]=len(rows)
        for i,(n,c) in enumerate(l):
            rows.append([n,0,c,i==len(l)-1])
            if isinstance(c,list): q.append((c,len(rows)-1))
    kat=b''; off=296+80*len(rows); r=[]; nf=0
    for n,ch,c,ost in rows:
        fl=L if ost else 0
        if isinstance(c,list): e=(ch,0,D|fl,0)
        else: d=len(c) if isinstance(c,bytes) else c[1]; e=(off,d,fl,32); off+=d; nf+=1; r.append(c)
        kat+=n.ljust(64).encode('latin1')+struct.pack('<4I',*e)
    tmp=p+'.nowy'
    with open(tmp,'wb') as g:
        g.write(b'Gothic RTS'.ljust(256,b'\x1a')+b'PSVDSC_V2.00\r\n\r\n'+struct.pack('<6I',len(rows),nf,0x5D9A0000,off-296-80*len(rows),296,80)+kat)
        for c in r:
            if isinstance(c,bytes): g.write(c)
            else: f.seek(c[0]); g.write(f.read(c[1]))
    f.close()
    for i in range(20):
        try: os.replace(tmp,p); return
        except PermissionError:
            if i==19: raise
            time.sleep(.5)
# ---- siatka 3DS: do swiata moda dochodza obiekty map gracza ----
def bloki(b,i,k):
    while i<k: n,d=struct.unpack_from('<HI',b,i); yield n,b[i:i+d]; i+=d
def swiat(baza,nowe):
    def czesci(b):
        for n,x in bloki(b,6,len(b)):
            if n==0x3D3D: return [(m,y) for m,y in bloki(x,6,len(x))]
    A,B=czesci(baza),czesci(nowe); nz=lambda y:y[12:y.index(b'\0',12)]; sa={nz(y) for n,y in A if n==0xAFFF}; ch=lambda i,d:struct.pack('<HI',i,len(d)+6)+d
    def ob(y,k): j=y.index(b'\0',6); return ch(0x4000,b'W%d\0'%k+y[j+1:])
    wy=[y for n,y in A if n!=0x4000 and n!=0x100]; wy+=[y for n,y in B if n==0xAFFF and nz(y) not in sa]; wy+=[y for n,y in A if n==0x100]+[y for n,y in A if n==0x4000]+[ob(y,k) for k,(n,y) in enumerate(B) if n==0x4000]
    return ch(0x4D4D,ch(2,struct.pack('<I',3))+ch(0x3D3D,b''.join(wy)))
def buduj():
    if not os.path.exists(TU+'/dane/RTSWORLD.3DS') or not os.path.exists(MOD): raise RuntimeError(t('Zainstaluj mod jeszcze raz: brakuje plików edytora.'))
    if not CICHO:
        for i in range(60):
            if not gra(): break
            if not i: pisz(t('Czekam na zamknięcie gry...'))
            time.sleep(.5)
        else: raise RuntimeError(t('Gra nadal działa. Zamknij ją i zbuduj mapę jeszcze raz.'))
    for d in('build','out','src'): os.makedirs(W+'/'+d,exist_ok=True)
    q=lambda p:p.replace('\\','/').replace("'","\\'"); g=krotka(GRA)
    if not g.isascii():
        g='gra'; os.makedirs(W+'/gra/Data',exist_ok=True)
        if not os.path.exists(W+'/gra/Data/Textures.vdf'): shutil.copy(GRA+'/Data/Textures.vdf',W+'/gra/Data/')
    class MS(ctypes.Structure): _fields_=[('n',ctypes.c_ulong),('o',ctypes.c_ulong)]+[(c,ctypes.c_ulonglong) for c in'abcdefg']
    ms=MS(); ms.n=ctypes.sizeof(MS); ctypes.windll.kernel32.GlobalMemoryStatusEx(ctypes.byref(ms)); ile=max(1,min(7,(os.cpu_count() or 2)-1,int(ms.b/7e8)))
    for f in os.listdir(TU+'/skrypty'): # sciezki wpisywane za kazdym razem, wiec gre mozna przeniesc
        s=open(TU+'/skrypty/'+f,encoding='utf-8').read().replace('D:/Steam/steamapps/common/Gothic',q(g)).replace('E:/Claude/gothic-rts',q(W)); s=re.sub(r'(Pool|Executor)\((\d+)\)',lambda m:'%s(%d)'%(m[1],min(int(m[2]),ile)),s); p=W+'/'+f
        if not os.path.exists(p) or open(p,encoding='utf-8').read()!=s: open(p,'w',encoding='utf-8').write(s)
    env={k:v for k,v in os.environ.items() if not k.startswith('PYTHON')}; env.update(PYTHONIOENCODING='utf-8',OPENBLAS_NUM_THREADS='1',MAPY_GRACZA=os.path.abspath(MAPY).replace('\\','/'))
    def krok(i,n,*k):
        print('  %d/3  %s'%(i,t(n)),flush=True); r=subprocess.run([sys.executable,'-E','-s']+list(k),cwd=W,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,text=True,encoding='utf-8',errors='replace'); lg('%s: kod %d'%(k[0],r.returncode))
        if r.returncode:
            lg(r.stdout); o=(r.stdout.strip().splitlines() or ['?'])[-1]; m=re.match(r'BLAD: na mapie (".*") baza',o); raise RuntimeError(t('Na mapie %s baza albo ruda jest odcięta górami lub wodą.')%m[1] if m else o[:300])
    if os.path.exists(W+'/out/RTS_MAPY.DAT'): os.remove(W+'/out/RTS_MAPY.DAT')
    krok(1,'Układ mapy','mapa.py','wlasne'); krok(2,'Ziemia, woda i miniatury','swiat.py','wlasne')
    print('  3/3  '+t('Dokładanie do moda'),flush=True); f,dr=czytaj(MOD); sa=os.path.exists(W+'/out/RTS_MAPY.DAT'); rd=lambda n:open(W+'/out/'+n,'rb').read(); nowe=[n for n in os.listdir(W+'/out') if WL.match(n)] if sa else []
    s=open(TU+'/dane/RTSWORLD.3DS','rb').read(); s=swiat(s,rd('RTSWORLW.3DS')) if sa else s
    def przejdz(l,sc):
        o=[]
        for n,c in l:
            if isinstance(c,list): o.append((n,przejdz(c,sc+[n.upper()])))
            elif n.upper()=='RTSWORLD.3DS': o.append((n,s))
            elif not WL.match(n): o.append((n,c))
        if sc[-2:]==['TEXTURES','_COMPILED']: o+=[(n.upper(),rd(n)) for n in sorted(nowe) if n.upper().endswith('.TEX')]
        if sc[-1:]==['MESHES']: o+=[(n.upper(),rd(n)) for n in sorted(nowe) if not n.upper().endswith('.TEX')]
        return o
    zapisz(MOD,f,przejdz(dr,[])); lg('map gracza: %d plikow'%len(nowe))
def wlacz(): # wprost, bez pliku bat: inaczej skrypt konczy sie, zanim Windows zdazy uruchomic gre
    S=os.path.join(GRA,'system'); p=subprocess.Popen([S+('\\GothicRTS.exe' if os.path.exists(S+'\\GothicRTS.exe') else '\\GothicMod.exe'),'-game:GothicRTS.ini','-ini:GothicRTS_ust.ini'],cwd=S,creationflags=0x208,close_fds=True); lg('gra: pid %d'%p.pid); time.sleep(2)
if __name__=='__main__':
    ctypes.windll.kernel32.SetConsoleTitleW('Bitwa o Bariere')
    print('\n  '+t('Buduję Twoje mapy. Nie zamykaj tego okna, gra włączy się sama.')+'\n',flush=True); zle=0
    try: buduj(); print('\n  '+t('Gotowe po %d s.')%(time.time()-T0),flush=True); lg('gotowe')
    except Exception as e:
        zle=1; lg('BLAD %r'%e); print('\n  '+t('Nie udało się: %s')%e+'\n',flush=True)
        if not CICHO: input('  '+t('Naciśnij Enter, żeby wrócić do gry.'))
    if not CICHO and not gra(): wlacz()
    sys.exit(zle)
