# nagrania i teksty postaci z gry uzytkownika
import zenkit,glob,re,collections,wyglad
from zenkit.daedalus.base import DaedalusInstanceType as DT
G='D:/Steam/steamapps/common/Gothic/'
import zenkit._native as _n
def _dek(self): v=_n.c_char_p.from_buffer(self).value; return v.decode('cp1250','replace') if v is not None else None
for _k in list(vars(_n).values()):
    if isinstance(_k,type) and issubclass(_k,_n.c_char_p) and 'value' in vars(_k): _k.value=property(lambda self:(_n.c_char_p.value.__get__(self) or b'').decode('cp1250','replace'))
def pliki():
    R={}
    def walk(n):
        for c in n.children:
            if c.is_dir(): walk(c)
            elif c.name.upper().endswith('.WAV'): R[c.name.upper()[:-4]]=1
    for f in glob.glob(G+'Data/*.vdf')+glob.glob(G+'Data/*.VDF'):
        if 'speech' in f.lower(): v=zenkit.Vfs(); v.mount_disk(f); walk(v.root)
    return R
def teksty():
    f=[x for x in glob.glob(G+'_work/DATA/scripts/content/CUTSCENE/*',recursive=True) if x.upper().endswith(('OU.BIN','OU.CSL'))]
    c=zenkit.CutsceneLibrary.load(f[0]); return {b.name.upper():(b.message.name.upper(),b.message.text) for b in c.blocks}
if __name__=='__main__':
    W=pliki(); print(len(W),collections.Counter(x.split('_')[0] for x in W).most_common(12))
    T=teksty(); print(len(T),list(T.items())[:3])
    v=zenkit.DaedalusVm.load(wyglad.D); v.register_external_default(lambda s:None)
    for n in dict.fromkeys([x[0] for x in wyglad.L]+['STT_336_CAVALORN','ORG_855_WOLF','NOV_1330_BAALPARVEZ']):
        a=v.alloc_instance(v.get_symbol_by_name(n),DT.NPC); v.global_self=a
        try: v.init_instance_direct(a)
        except Exception as e: pass
        print(n,'glos',a.voice,'id',a.id,end=' | ')
    print(); s=collections.defaultdict(list)
    for x in W:
        m=re.match(r'SVM_(\d+)_(.+)',x)
        if m: s[m[2]].append(int(m[1]))
    print({k:sorted(q) for k,q in s.items()})
