# jezyki.txt -> src/jezyki.h; sprawdza format liczb i to, czy kazdy napis z kodu ma tlumaczenie
import re,sys
T=[]; zle=0
for nr,l in enumerate(open('jezyki.txt',encoding='utf-8'),1):
    l=l.rstrip('\n')
    if not l.strip() or l.startswith('#'): continue
    p=[re.sub(r'^~|~$',' ',x.strip()) for x in l.split(' | ')]
    if len(p)!=5 or not all(p): print('wiersz %d: %d kolumn'%(nr,len(p))); zle=1; continue
    f=[re.findall(r'%[-+.0-9]*[a-z]|%%',x) for x in p]
    if any(q!=f[0] for q in f): print('wiersz %d: inne znaki formatu %s'%(nr,f)); zle=1
    if p[0] in [t[0] for t in T]: print('powtorka',p[0]); zle=1
    T.append(p)
K={t[0] for t in T}; L=set()
import glob
for q in ['src/plugin.cpp','src/edytor.h','src/sim.h','src/teren.h','src/lobby.h']+glob.glob('src/gra/*.h'):
    s=open(q,encoding='utf-8').read(); s=re.sub(r'(?m)//[^"\n]*$','',s); L|=set(m[1] for m in re.finditer(r'"((?:[^"\\\n]|\\.)*)"',s))
for t in K-L: print('nie ma w kodzie:',t)
for t in sorted(L-K):
    if re.search('[ąćęłńóśźżĄĆĘŁŃÓŚŹŻ]',t) and len(t)<200: print('bez tlumaczenia:',t)
for m in re.finditer(r'\{"([^"]+)", "\w+", (?:VK_|\')',open('src/gra/skroty.h',encoding='utf-8').read()): # nazwy skrotow takze bez polskich liter
    if m[1] not in K: print('skrot bez tlumaczenia:',m[1]); zle=1
ZN=set(''.join(x for t in T for x in t)); G=set(map(int,re.findall(r'\{(\d+),\d+,\d+,\d+\}',open('src/font.h').read())))
if ZN-set(map(chr,G)): print('brak w czcionce:',''.join(sorted(ZN-set(map(chr,G)))))
e=lambda s:'"'+s.replace('\\','\\\\').replace('"','\\"')+'"'
open('src/jezyki.h','w',encoding='utf-8').write('// wygenerowane przez jezyki.py z jezyki.txt\nstatic const char*const JZ[][5]={\n'+',\n'.join('{'+','.join(e(x) for x in t)+'}' for t in T)+'};\n')
print(len(T),'napisow'); sys.exit(zle)
