# Uklada kod C++: jedna instrukcja w linii, wciecia, odstepy, zawijanie. Nie zmienia zadnego slowa kodu:
# po ulozeniu lista slow (bez odstepow i komentarzy) musi byc ta sama. Uzycie: formatuj.py plik...
import re, sys

SZER = 118
WZOR = re.compile(r'''(?P<kom>//[^\n]*|/\*.*?\*/)|(?P<nap>(?:u8|L)?"(?:\\.|[^"\\\n])*"|(?:u8|L)?'(?:\\.|[^'\\\n])+')|(?P<pre>^[ \t]*\#(?:\\\n|[^\n])*)
|(?P<licz>\.?\d(?:[eE][+-]|['\w.])*)|(?P<id>[A-Za-z_]\w*)|(?P<op><<=|>>=|\.\.\.|->\*|::|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|.)|(?P<nl>\n)''', re.S | re.M | re.X)
OTW, ZAM = {'(': ')', '[': ']', '{': '}'}, {')', ']', '}'}
OBA = {'=', '+=', '-=', '*=', '/=', '%=', '&=', '|=', '^=', '<<=', '>>=', '==', '!=', '<=', '>=', '&&', '||', '?'}
STER = {'if', 'for', 'while', 'switch'}


class S:  # slowo kodu
    __slots__ = ('t', 'r', 'sp', 'nl', 'para')

    def __init__(s, t, r, sp, nl):
        s.t, s.r, s.sp, s.nl, s.para = t, r, sp, nl, None


def slowa(kod):
    L, i, sp, nl = [], 0, False, 1
    while i < len(kod):
        m = WZOR.match(kod, i); r = m.lastgroup; t = m[0]; i = m.end()
        if r == 'nl': sp = True; nl += 1; continue
        if r == 'op' and t.isspace(): sp = True; continue
        L.append(S(t.rstrip() if r in ('kom', 'pre') else t, r, sp, nl)); sp = False; nl = 0
    st = []
    for k, s in enumerate(L):
        if s.r != 'op': continue
        if s.t in OTW: st.append(k)
        elif s.t in ZAM: j = st.pop(); assert OTW[L[j].t] == s.t, (L[j].t, s.t, k); L[j].para = k; s.para = j
    assert not st
    return L


def istota(kod): return [s.t for s in slowa(kod) if s.r != 'kom']


class U:
    def __init__(u, L): u.L, u.w = L, []

    def lin(u, w, t): u.w.append(('    ' * w + t).rstrip() if t else '')

    def lambda_(u, k):  # czy klamra k zaczyna cialo lambdy
        j = k - 1
        while j >= 0 and u.L[j].r in ('id',) or j >= 0 and u.L[j].t in ('->', '*', '&', '::'): j -= 1
        if j >= 0 and u.L[j].t == ')': j = u.L[j].para - 1
        elif j != k - 1: return False
        return j >= 0 and u.L[j].t == ']' and (u.L[u.L[j].para - 1].t in ('=', '(', ',', 'return', '{', ';', '?', ':') if u.L[j].para else True)

    def plasko(u, a, b):  # tekst slow a..b-1 w jednej linii, z odstepami
        o, py, terc = '', [], -1  # terc: ostatni dwukropek nalezacy do ?:
        for k in range(a, b):
            s, p = u.L[k], u.L[k - 1] if k > a else None
            od = False
            if p:
                od = s.sp and (s.r in ('id', 'licz', 'nap') and p.r in ('id', 'licz', 'nap'))
                if p.r in ('id', 'licz') and s.r in ('id', 'licz', 'nap'): od = True
                if p.t in (',', ';'): od = s.t not in ZAM
                if s.t in OBA and p.t not in ('[', 'operator') and not (s.t == '&&' and p.t in ('auto', '(')): od = True
                if p.t in OBA and u.L[k - 2].t not in ('[', 'operator') and k - 2 >= a and s.t not in (')', ']'): od = True
                if p.t in STER and s.t == '(' or p.t == 'return' and s.t != ';' or p.t in ('else', 'case', 'do'): od = True
                if s.t == '{' and p.t in (')', 'const', 'else', 'do', 'mutable') or s.t == 'const' and p.t == ')': od = True
                if p.r == 'kom' or s.r == 'kom': od = True
                if s.t == ':' and s.r == 'op' or p.t == ':' and p.r == 'op': od = od or terc == k - 1 or bool(py and py[-1] == '?') or u.zakres(k if s.t == ':' else k - 1)
                if (p.t + s.t)[:3] in ('+++', '---', '&&&') or p.t in '+-&' and s.t == p.t or (p.t, s.t) in (('/', '*'), ('/', '/'), ('>', '>'), ('>', '='), ('<', '<'), ('<', ':')) and s.sp: od = True
            if s.t == '?': py.append('?')
            elif s.t in OTW and s.r == 'op': py.append(s.t)
            elif s.t in ZAM and s.r == 'op':
                while py and py.pop() not in OTW: pass
            elif s.t == ':' and s.r == 'op' and py and py[-1] == '?': py.pop(); terc = k
            o += (' ' if od else '') + s.t
        return o

    def zakres(u, k):  # dwukropek petli po zbiorze
        j, g = k - 1, 0
        while j >= 0:
            t = u.L[j].t
            if t in ZAM: j = u.L[j].para - 1; continue
            if t == '(': return j > 0 and u.L[j - 1].t == 'for'
            if t in ('{', ';', '?', '['): return False
            j -= 1
        return False

    def dzieli(u, a, b):  # // w srodku: nie da sie zlozyc w jedna linie
        return any(u.L[k].t.startswith('//') for k in range(a, b))

    def wyraz(u, a, b, w, pocz=''):  # instrukcja albo wyrazenie a..b-1; dlugie lambdy rozbite na linie
        t = pocz + u.plasko(a, b)
        if len(t) + 4 * w <= SZER and not u.dzieli(a, b) and not u.duze(a, b): u.lin(w, t); return
        k, od, L = a, a, pocz
        while k < b:
            s = u.L[k]
            if s.t == '{' and s.r == 'op' and u.lambda_(k) and (u.duze(k, s.para + 1) or len(u.plasko(k, s.para + 1)) > 70 or u.dzieli(k, s.para)):
                u.zawin(L + u.plasko(od, k) + ' {', w, od > a); u.blok(k + 1, s.para, w + 1); L = ''; od = k = s.para; k += 1; continue
            if s.t.startswith('//'):
                if k > od: u.zawin(L + u.plasko(od, k) + '  ' + s.t, w, od > a, a, k)
                else: u.lin(w, L + s.t)
                L = '    '; k += 1; od = k; continue
            k += 1
        if od < b: u.zawin(L + u.plasko(od, b), w, od > a)

    def duze(u, a, b):  # wiecej niz dwie instrukcje w ktorejs lambdzie
        k = a
        while k < b:
            s = u.L[k]
            if s.t == '{' and s.r == 'op' and u.lambda_(k):
                n = sum(1 for j in range(k, s.para) if u.L[j].t == ';' and u.L[j].r == 'op')
                if n > 2: return True
            k += 1
        return False

    def zawin(u, t, w, dalej=False, *_):  # zawijanie po przecinkach i operatorach, najplycej jak sie da
        pierwsza = True
        while len(t) + 4 * w > SZER:
            lim = SZER - 4 * w; g, i, naj = 0, 0, None
            K = [m for m in WZOR.finditer(t)]
            for m in K:
                x = m[0]
                if m.lastgroup == 'kom' and x.startswith('//'): break
                if m.lastgroup != 'op': continue
                if x in OTW: g += 1
                kon = None
                if x in (',', ';'): kon = m.end(); waga = g
                elif x in ('&&', '||', '?', ':', '<<') and t[m.start() - 1:m.start()] == ' ': kon = m.start(); waga = g + .3
                elif x in '+-' and m.start() and (t[m.start() - 1].isalnum() or t[m.start() - 1] in ')]'): kon = m.start(); waga = g + .6
                elif x == '=' and t[m.end():m.end() + 1] == ' ': kon = m.end(); waga = g + .5
                elif x in ('(', '{'): kon = m.end(); waga = g + 1.5
                if x in ZAM: g -= 1
                if kon and 12 < kon <= lim:
                    c = waga * 14 + (lim - kon) * .35
                    if naj is None or c <= naj[0]: naj = (c, kon)
            if naj is None: break
            u.lin(w, t[:naj[1]].rstrip()); r = t[naj[1]:].lstrip()
            if not r: return
            t = ('    ' if pierwsza else '') + r if False else r
            if pierwsza: w += 1; pierwsza = False
        u.lin(w, t)

    def koniec(u, k, b):  # indeks za srednikiem konczacym zwykla instrukcje
        while k < b:
            s = u.L[k]
            if s.r == 'op' and s.t in OTW: k = s.para + 1; continue
            if s.t == ';' and s.r == 'op': return k + 1
            k += 1
        return b

    def cialo(u, k, b):  # klamra ciala funkcji, struktury, przestrzeni nazw; None gdy to zwykla instrukcja
        j, typ = k, False
        if u.L[k].t == 'template':  # pomin <...>
            g, j = 1, k + 2
            while g: g += {'<': 1, '>': -1}.get(u.L[j].t, 0); j += 1
        while j < b:
            s = u.L[j]
            if s.r == 'id' and s.t in ('struct', 'class', 'union', 'namespace', 'enum') and u.L[j - 1].t not in ('<', ','): typ = s.t
            if s.r == 'op':
                if s.t == ';': return None
                if s.t == '=' and u.L[j - 1].t != 'operator': return None
                if s.t == '{':
                    if typ: return j, typ
                    p = u.L[j - 1]
                    if p.t in (')', 'const', 'override', 'noexcept', '"C"'): return j, 'fun'
                    return None
                if s.t in OTW: j = s.para + 1; continue
            j += 1
        return None

    def instr(u, k, b, w, pocz=''):  # jedna instrukcja od k; zwraca indeks za nia
        L = u.L; s = L[k]
        if s.r == 'kom':
            t = s.t
            while t.startswith('//') and len(t) + 4 * w > SZER:  # dlugi komentarz w kilku liniach
                i = t.rfind(' ', 4, SZER - 4 * w); u.lin(w, t[:i]); t = '// ' + t[i + 1:]
            u.lin(w, pocz + t); return k + 1
        if s.r == 'pre': u.w.append(s.t.lstrip()); return k + 1
        if s.t == '{' and s.r == 'op': return u.klamry(k, w, pocz.rstrip())
        if s.t in STER and s.r == 'id' and L[k + 1].t == '(':
            z = L[k + 1].para
            if s.t == 'while' and L[z + 1].t == ';': u.wyraz(k, z + 2, w, pocz); return z + 2
            return u.pod(k, z + 1, b, w, pocz)
        if s.t == 'else': return u.pod(k, k + 1, b, w, pocz)
        if s.t == 'do' and s.r == 'id':
            n = u.pod(k, k + 1, b, w, pocz); e = u.koniec(n, b); u.wyraz(n, e, w); return e
        if s.t in ('case', 'default') and s.r == 'id':
            j = k
            while L[j].t != ':' or L[j].r != 'op': j += 1
            u.lin(w - 1 if w else 0, pocz + u.plasko(k, j + 1).replace(' :', ':')); return j + 1
        c = u.cialo(k, b)
        if c:
            j, typ = c; z = L[j].para
            e = z + 1 if typ in ('fun', 'namespace') else u.koniec(z, b)
            t = pocz + u.plasko(k, e)
            if typ == 'enum': u.wyraz(k, e, w, pocz); return e
            if len(t) + 4 * w <= SZER and not u.dzieli(k, e) and sum(1 for q in range(j, z) if L[q].t == ';') <= (1 if typ == 'fun' else 4) and not any(L[q].r == 'pre' for q in range(j, z)): u.lin(w, t); return e
            u.zawin(pocz + u.plasko(k, j) + ' {', w); u.blok(j + 1, z, w + (typ != 'namespace')); u.wyraz(z, e, w); return e
        e = u.koniec(k, b); u.wyraz(k, e, w, pocz); return e

    def klamry(u, k, w, pocz=''):
        z = u.L[k].para
        if z == k + 1: u.lin(w, (pocz + ' {}').strip()); return z + 1
        u.zawin((pocz + ' {').strip(), w); u.blok(k + 1, z, w + 1); u.lin(w, '}'); return z + 1

    def prosta(u, n, b):  # koniec prostej podinstrukcji albo None
        s = u.L[n]
        if s.r in ('kom', 'pre') or s.t == '{' or s.r == 'id' and s.t in (STER | {'else', 'do', 'case', 'default'}): return None
        return u.koniec(n, b)

    def pod(u, k, n, b, w, pocz):  # naglowek k..n-1 i podinstrukcja od n; potem ewentualne else
        L = u.L; gl = pocz + u.plasko(k, n); e = u.prosta(n, b)
        if L[k].t == 'else' and L[n].t == 'if':
            return u.instr(n, b, w, pocz + 'else ')
        if L[n].t == '{': e = u.klamry(n, w, gl)
        elif e and len(gl) + 1 + len(u.plasko(n, e)) + 4 * w <= SZER and not u.dzieli(k, e) and not u.duze(k, e): u.lin(w, gl + ' ' + u.plasko(n, e))
        else: u.zawin(gl, w); e = u.instr(n, b, w + 1)
        if L[k].t == 'if' and e < b and L[e].t == 'else':
            if u.w[-1] == '    ' * w + '}': u.w.pop(); return u.instr(e, b, w, '} ')
            return u.instr(e, b, w)
        return e

    def blok(u, k, b, w):
        ost = None  # od ktorej linii zaczyna sie poprzednia instrukcja
        while k < b:
            s = u.L[k]
            if s.r == 'kom' and s.nl == 0 and u.w and u.w[-1].strip() and not u.w[-1].endswith('{') and len(u.w[-1]) + len(s.t) + 2 <= SZER and '//' not in u.w[-1]: u.w[-1] += '  ' + s.t; k += 1; continue
            if s.r == 'kom' and s.nl == 0 and ost is not None and u.w[ost:] and '\n' not in s.t: u.w.insert(ost, '    ' * w + s.t); k += 1; ost = None; continue
            p = len(u.w); n = u.instr(k, b, w); ost = p if s.r not in ('kom', 'pre') else None
            if w == 0 and s.r not in ('kom', 'pre') and len(u.w) - p > 3: u.w.append('')
            elif w == 0 and s.nl > 1 and p and u.w[p - 1] and s.r != 'pre': u.w.insert(p, '')
            k = n


def uloz(kod):
    u = U(slowa(kod.replace('\r\n', '\n'))); u.blok(0, len(u.L), 0); t = '\n'.join(u.w).rstrip() + '\n'
    t = re.sub(r'\n{3,}', '\n\n', t)
    a, b = istota(kod.replace('\r\n', '\n')), istota(t)
    if a != b:
        i = next((i for i, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b))); raise SystemExit('ROZNICA %d: %s | %s' % (i, a[i - 8:i + 8], b[i - 8:i + 8]))
    return t


if __name__ == '__main__':
    for p in sys.argv[1:]:
        t = uloz(open(p, encoding='utf-8', newline='').read()); open(p, 'w', encoding='utf-8', newline='\n').write(t)
        L = t.split('\n'); print(p, len(L), 'linii, najdluzsza', max(map(len, L)), 'dluzszych niz 118:', sum(len(x) > 118 for x in L))
