# dla kazdego typu jednostki szuka w grze uzytkownika postaci w tym samym pancerzu, lecz z inna twarza -> src/odmiany.h
import wyglad,zenkit,re
from wyglad import DI,DT
v=zenkit.DaedalusVm.load(wyglad.D)
TY=v.get_symbol_by_name('GRD_233_BLOODWYN').type
zly=lambda s:s.type==TY and not s.is_const or s.type==TY
N=[s.name for s in v.symbols if zly(s) and re.fullmatch(r'(GRD|STT|EBR|ORG|SLD|NOV|TPL|GUR|KDF|KDW|VLK|SFB)_\d+_[A-Z]+',s.name)]
N=[n for n in N if not re.search(r'EXIT|CHECKPOINT|TRADE|TEACH|GREET|WELCOME|BUY|VELAYA|SYRA|SERAPHIA|CHANI|NATALIA|XARDAS',n)]
wyglad.L=wyglad.L+[(n,None) for n in N]
R=wyglad.wczytaj(); o=['// plik z odmiany.py: postacie z gry w tym samym stroju, rozne twarze','static const char*OM[4][HERO0][17]={']; T='WORK INF ARCH BEAST GUARD LORD MAGE GOLEM DEMON'.split()
for f in range(4):
    r=[]
    for t in range(9):
        b=wyglad.JED[f][t][0]; w=R.get(b,{}); L=[]
        if t in(0,1,2,4,5,6) and f<3:
            k=lambda x:(x.get('pancerz'),x.get('body')); wid={(w.get('head'),w.get('htex'))}; L=[b]
            for n in N:
                x=R.get(n,{})
                if n!=b and x.get('head') and k(x)==k(w) and (x['head'],x['htex']) not in wid: wid.add((x['head'],x['htex'])); L.append(n)
        elif f==3 and t in(1,2,4): L=[b]
        L=L[:16]; print(f,T[t],len(L),w.get('pancerz'),len(set(R[n].get('head') for n in L)) if L else ''); r.append('{'+','.join('"%s"'%n for n in L)+'}' if L else '{}')
    o.append(' {'+','.join(r)+'},')
open('src/odmiany.h','w').write('\n'.join(o)+'};\n')
