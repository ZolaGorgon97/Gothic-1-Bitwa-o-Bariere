# dys.py ADRES:ILE ... - podglad kodu maszynowego GothicMod.exe (adresy szesnastkowo)
import capstone,struct,sys
f=open('D:/Steam/steamapps/common/Gothic/system/GothicMod.exe','rb').read(); pe=struct.unpack_from('<I',f,60)[0]; n=struct.unpack_from('<H',f,pe+6)[0]; o=pe+24+struct.unpack_from('<H',f,pe+20)[0]
S=[struct.unpack_from('<8sIIII',f,o+40*i) for i in range(n)]
def off(v):
    for s in S:
        if 0x400000+s[2]<=v<0x400000+s[2]+max(s[1],s[3]): return s[4]+v-0x400000-s[2]
def tx(v):
    q=off(v)
    if q is None or q>=len(f): return ''
    b=f[q:q+40].split(b'\0')[0]; return b.decode('latin1') if len(b)>3 and all(31<c<127 for c in b) else ''
m=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for a in sys.argv[1:]:
    v,k=a.split(':'); v=int(v,16); print('==',a)
    for i in list(m.disasm(f[off(v):off(v)+int(k)*8],v))[:int(k)]:
        if i.mnemonic=='nop': continue
        t=''
        for w in i.op_str.replace('[',' ').replace(']',' ').replace(',',' ').split():
            if w.startswith('0x') and len(w)>=8: t+=tx(int(w,16))
        print('%x %s %s %s'%(i.address,i.mnemonic,i.op_str,('; '+t) if t else ''))
