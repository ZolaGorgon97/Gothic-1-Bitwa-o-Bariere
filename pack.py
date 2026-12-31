# Sklada GothicRTS.mod (VDF) z plikow out/ i kopiuje do gry
import struct,glob,os,shutil,sys
O='E:/Claude/gothic-rts/out/'; D,L=0x80000000,0x40000000
def rd(p): return open(p,'rb').read()
base=lambda p:os.path.basename(p).upper()
tex=[(base(p),rd(p)) for p in sorted(glob.glob(O+'*.TEX'))]
mrm=[(base(p),rd(p)) for p in sorted(glob.glob(O+'*.MRM')) if not os.path.exists(p[:-3]+'3DS') or os.path.getmtime(p)>os.path.getmtime(p[:-3]+'3DS')] # skompilowany model starszy od zrodla jest nieaktualny
src=[(base(p),rd(p)) for p in sorted(glob.glob(O+'RTS_*.3DS'))]
ani=[(base(p),rd(p)) for p in sorted(glob.glob(O+'SLEEPER-*.MAN')+glob.glob(O+'*_RTSN-*.MAN')+glob.glob(O+'*_RTSN.MDH'))]; mds=[(base(p),rd(p)) for p in sorted(glob.glob(O+'SLEEPER.MDS')+glob.glob(O+'*_RTSN.MDS'))]
tree=[('_WORK',[('DATA',([('ANIMS',mds+[('_COMPILED',ani)])] if ani else [])+[('MESHES',([('_COMPILED',mrm)] if mrm else [])+src+[('RTSWORLD.3DS',rd(O+'RTSWORLD.3DS'))]),('TEXTURES',[('_COMPILED',tex)])])])]
rows=[]; q=[(tree,None)]
while q:
    lst,par=q.pop(0)
    if par is not None: rows[par][1]=len(rows)
    for i,(n,c) in enumerate(lst):
        rows.append([n,0,c,i==len(lst)-1])
        if isinstance(c,list): q.append((c,len(rows)-1))
data=b''; cat=b''; off=296+80*len(rows); nf=0
for n,ch,c,last in rows:
    f=L if last else 0
    if isinstance(c,list): e=(ch,0,D|f,0)
    else: e=(off+len(data),len(c),f,32); data+=c; nf+=1
    cat+=n.ljust(64).encode()+struct.pack('<4I',*e)
out=b'Gothic RTS'.ljust(256,b'\x1a')+b'PSVDSC_V2.00\r\n\r\n'+struct.pack('<6I',len(rows),nf,0x5D9A0000,len(data),296,80)+cat+data
open(O+'GothicRTS.mod','wb').write(out); print('GothicRTS.mod',len(out),nf,'plikow')
