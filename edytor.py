# Edytor map: lokalna strona w przegladarce (edytor.html) + zapis do mapy/*.json i budowanie moda
import json,os,re,subprocess,sys,threading,webbrowser
from http.server import BaseHTTPRequestHandler,ThreadingHTTPServer
R=os.path.dirname(os.path.abspath(__file__)); M=os.path.join(R,'mapy'); PORT=8765; HOSTY={'127.0.0.1:%d'%PORT,'localhost:%d'%PORT}; LIMIT=3
os.makedirs(M,exist_ok=True); stan=dict(trwa=False,krok='',log=[],ok=None)
def plik(n):
    b=re.sub(r'[^0-9A-Za-zĄĆĘŁŃÓŚŹŻąćęłńóśźż _-]','',n).strip()[:40]
    if not b: raise ValueError('Podaj nazwę mapy.')
    return os.path.join(M,b+'.json')
def sprawdz(j):
    S=int(j['S']); G=S//200
    if S not in(20000,24000,30000,36000): raise ValueError('Zły rozmiar mapy.')
    if not re.fullmatch('[0-3]{%d}'%(G*G),j['teren']): raise ValueError('Uszkodzony teren mapy.')
    P=lambda L,n:[[min(S-1.,max(0.,float(v[0]))),min(S-1.,max(0.,float(v[1])))]+[min(3000.,max(200.,float(q))) for q in v[2:n]] for v in L]
    b=P(j['bazy'],2)
    if not 2<=len(b)<=4: raise ValueError('Mapa musi mieć od 2 do 4 baz.')
    n=re.sub(r'["\\\x00-\x1f]','',str(j['nazwa'])).strip()[:20]
    return dict(nazwa=n,styl=min(3,max(0,int(j['styl']))),S=S,teren=j['teren'],bazy=b,ruda=P(j['ruda'],2)[:20],flagi=P(j['flagi'],2)[:12],drzewa=P(j['drzewa'],3)[:80],drogi=[P(d,2)[:60] for d in j['drogi'] if len(d)>1][:30],auto=bool(j['auto']))
ZIG=[re.search(r'/e/(\S*zig\.exe)',open(os.path.join(R,'build.sh'),encoding='utf-8').read())[1]]; ZIG='E:/'+ZIG[0]
KOMP=[ZIG,'c++','-target','x86-windows-gnu','-O2','-fno-sanitize=all','-shared','-s','-Wno-everything','-o','build/GothicRTS.dll','src/plugin.cpp']+['-l'+x for x in('user32','gdi32','winmm','comdlg32','ole32')]
def gra(): return b'gothicmod' in subprocess.run(['tasklist'],capture_output=True,creationflags=0x08000000).stdout.lower()
def buduj():
    try:
        py=sys.executable.replace('pythonw','python')
        for n,k in (('Układ mapy',[py,'mapa.py']),('Ziemia, woda i mosty',[py,'swiat.py','tex','wlasne','woda','most','bar','swiat']),('Miniatura do menu',[py,'ikonbud.py','mapy']),('Wtyczka',KOMP),('Pakowanie',[py,'pack.py']),('Instalacja',[py,'install.py'])):
            stan['krok']=n; stan['log'].append(n+'...')
            if n=='Instalacja' and gra(): raise RuntimeError('Zamknij grę i kliknij „Zbuduj” jeszcze raz.')
            if n=='Wtyczka' and os.path.exists(os.path.join(R,'build/GothicRTS.dll')): os.remove(os.path.join(R,'build/GothicRTS.dll'))
            q=subprocess.run(k,cwd=R,capture_output=True,text=True,encoding='utf-8',errors='replace',creationflags=0x08000000,env={**os.environ,'PYTHONIOENCODING':'utf-8'}); o=(q.stdout+q.stderr).strip()
            if q.returncode or (n=='Wtyczka' and not os.path.exists(os.path.join(R,'build/GothicRTS.dll'))): raise RuntimeError(n+': '+(o.splitlines() or ['nieznany błąd'])[-1].replace('BLAD: ',''))
        stan['ok']=True; stan['log'].append('Gotowe. Mapa jest w menu „Nowa gra”.')
    except Exception as e: stan['ok']=False; stan['log'].append('Błąd. '+str(e))
    stan['trwa']=False
class H(BaseHTTPRequestHandler):
    def log_message(s,*a): pass
    def odp(s,o,k=200,t='application/json'):
        b=o if isinstance(o,bytes) else json.dumps(o,ensure_ascii=False).encode(); s.send_response(k); s.send_header('Content-Type',t+'; charset=utf-8'); s.send_header('Content-Length',str(len(b))); s.send_header('Cache-Control','no-store'); s.end_headers(); s.wfile.write(b)
    def do_GET(s):
        if s.headers.get('Host') not in HOSTY: return s.odp({},403)
        if s.path=='/': return s.odp(open(os.path.join(R,'edytor.html'),'rb').read(),t='text/html')
        if s.path=='/mapy': return s.odp([json.load(open(os.path.join(M,f),encoding='utf-8')) for f in sorted(os.listdir(M)) if f.endswith('.json')])
        if s.path=='/stan': return s.odp(stan)
        s.odp({},404)
    def do_POST(s):
        if s.headers.get('Host') not in HOSTY or s.headers.get('Origin','').split('//')[-1] not in HOSTY: return s.odp({},403)
        try:
            j=json.loads(s.rfile.read(min(4000000,int(s.headers.get('Content-Length',0)))) or '{}')
            if s.path=='/zapisz':
                m=sprawdz(j); p=plik(m['nazwa'])
                if not os.path.exists(p) and len([f for f in os.listdir(M) if f.endswith('.json')])>=LIMIT: raise ValueError('W grze mieszczą się 3 własne mapy. Usuń jedną, żeby zapisać nową.')
                json.dump(m,open(p,'w',encoding='utf-8'),ensure_ascii=False); return s.odp({'ok':1})
            if s.path=='/usun': os.makedirs(os.path.join(M,'usuniete'),exist_ok=True); p=plik(j['nazwa']); os.replace(p,os.path.join(M,'usuniete',os.path.basename(p))); return s.odp({'ok':1})
            if s.path=='/buduj':
                if stan['trwa']: raise ValueError('Budowanie już trwa.')
                if gra(): raise ValueError('Najpierw zamknij grę.')
                stan.update(trwa=True,krok='',log=[],ok=None); threading.Thread(target=buduj,daemon=True).start(); return s.odp({'ok':1})
            s.odp({},404)
        except Exception as e: s.odp({'blad':str(e)},400)
if __name__=='__main__':
    try: srv=ThreadingHTTPServer(('127.0.0.1',PORT),H)
    except OSError: webbrowser.open('http://127.0.0.1:%d/'%PORT); sys.exit()
    if 'cicho' not in sys.argv: webbrowser.open('http://127.0.0.1:%d/'%PORT)
    print('Edytor map dziala. Zamknij to okno, zeby go wylaczyc.'); srv.serve_forever()
