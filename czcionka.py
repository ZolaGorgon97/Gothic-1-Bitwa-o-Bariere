# Atlas czcionki z wlasnej czcionki Gothica gracza (2x wygladzona) + kilka znakow z Georgii; metryka -> src/font.h
import struct,numpy as np,zenkit,glob
from PIL import Image,ImageDraw,ImageFont,ImageFilter
D='D:/Steam/steamapps/common/Gothic/Data/'; O='E:/Claude/gothic-rts/out/'; N={}; V=[]
def w(e):
    for c in e.children:
        n=c.name.upper()
        if '.' not in n: w(c)
        elif n.startswith('FONT_OLD_20_WHITE_HI'): N[n]=c
for q in sorted(glob.glob(D+'*.[vV][dD][fF]')):
    if 'speech' in q.lower() or 'sound' in q.lower(): continue
    v=zenkit.Vfs(); v.mount_disk(q); w(v.root); V.append(v)
f=zenkit.Font.load(N['FONT_OLD_20_WHITE_HI.FNT'].data); t=zenkit.Texture.load(N['FONT_OLD_20_WHITE_HI-C.TEX'].data); a=np.array(Image.frombytes('RGBA',(t.width,t.height),bytes(t.mipmap_rgba(0)))).astype(float)
jas=np.clip((a[...,:3].max(-1)-40)/200,0,1)*a[...,3]; src=Image.fromarray(jas.astype(np.uint8))
CY=''.join(map(chr,range(0x410,0x450)))+'ЁёЄєІіЇїҐґ'; GC=ImageFont.truetype('C:/Windows/Fonts/palab.ttf',54) # cyrylicy czcionka Gothica nie ma
Z=''.join(map(chr,range(32,127)))+'ąćęłńóśźżĄĆĘŁŃÓŚŹŻ•×–äöüßÄÖÜ'+CY; at=Image.new('L',(1024,1024)); G=ImageFont.truetype('C:/Windows/Fonts/georgiab.ttf',50); x=y=2; L=[]
for c in Z:
    try: g=f.glyphs[('O' if c=='0' else c).encode('cp1250')[0]] if c not in '•×–'+CY else None
    except Exception: g=None
    if g is not None and g.width>0:
        b=(round(g.top_left.x*t.width),round(g.top_left.y*t.height),round(g.bottom_right.x*t.width),round(g.bottom_right.y*t.height)); q=src.crop(b); W=max(1,g.width-(2 if c=='0' else 0))
        q=q.resize((W*2,72),Image.LANCZOS).filter(ImageFilter.GaussianBlur(.8)); q=q.point(lambda v:max(0,min(255,int((v-88)*3.1))))
    else:
        H=GC if c in CY else G; W=int(H.getlength(c)/2+(0 if c in CY else 1.5)); q=Image.new('L',(W*2,72)); ImageDraw.Draw(q).text((0,54 if c in CY else 6),c,font=H,fill=255,anchor='ls' if c in CY else 'la')
    if c==' ': W=9
    if x+W+4>494: x=2; y+=40
    at.paste(q,(x*2,y*2)); L.append((ord(c),x,y,W+1)); x+=W+5
print('wiersze do',y+36); ImageDraw.Draw(at).rectangle((984,984,1023,1023),fill=255); M=[]; im=at
while im.width>=128:
    v=(np.asarray(im).astype(int)+8)//17; M.append(((v<<12)|0xFFF).astype('<u2').tobytes()); im=im.resize((im.width//2,)*2,Image.BOX)
open(O+'RTS_FONT-C.TEX','wb').write(b'ZTEX'+struct.pack('<7I',0,6,1024,1024,len(M),1024,1024)+bytes((128,128,128,255))+b''.join(M[::-1]))
open('src/font.h','w').write('struct Gl{int c,x,y,w;};static const Gl GL[]={'+','.join('{%d,%d,%d,%d}'%g for g in L)+'};\n')
# podglad w rozmiarach z gry (1080p)
P={g[0]:g for g in L}; im=Image.new('L',(1200,330)); Y=4
for sz in (17,20,24,29,44,60):
    X=6; k=sz/32
    for c in 'Wieża Magów Größe Übel  Башня магов Огня: Щёкґ Їжак 63/100 +50%':
        _,gx,gy,W=P.get(ord(c),L[0]); q=at.crop((gx*2,gy*2,gx*2+W*2,gy*2+72)).resize((max(1,round(W*k)),round(36*k)),Image.BOX if 0 else Image.LANCZOS); im.paste(q,(round(X),Y)); X+=W*k
    Y+=int(36*k)+8
im.save(O+'b.png')
