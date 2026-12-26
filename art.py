# Atlas czcionki (polskie znaki) i wlasnych ikon -> ZTEX; naglowek z metryka znakow
import struct,math
from PIL import Image,ImageDraw,ImageFont
O='E:/Claude/gothic-rts/out/'
def ztex(im,name):
    im=im.convert('RGBA'); w,h=im.size; mips=[]
    for k in range(1):
        r,g,b,a=[c.tobytes() for c in im.split()]; q=bytearray(w*h*2)
        for i in range(w*h): v=(a[i]>>4)<<12|(r[i]>>4)<<8|(g[i]>>4)<<4|b[i]>>4; q[2*i]=v&255; q[2*i+1]=v>>8
        mips.append(bytes(q))
    open(O+name+'-C.TEX','wb').write(b'ZTEX'+struct.pack('<7I',0,6,w,h,1,w,h)+bytes((128,128,128,255))+b''.join(mips))
def font():
    F=ImageFont.truetype('C:/Windows/Fonts/georgiab.ttf',26); im=Image.new('RGBA',(512,512),(255,255,255,0)); d=ImageDraw.Draw(im)
    S=''.join(map(chr,range(32,127)))+'ąćęłńóśźżĄĆĘŁŃÓŚŹŻ•×–'; x=y=2; L=[]
    for c in S:
        w=int(F.getlength(c)+.99)
        if x+w+4>510: x=2; y+=36
        d.text((x,y),c,font=F,fill=(255,255,255,255)); L.append((ord(c),x,y,w)); x+=w+4
    # przezroczystosc z krycia, kolor zawsze bialy
    a=im.split()[3]; im=Image.merge('RGBA',(Image.new('L',a.size,255),)*3+(a,)); ImageDraw.Draw(im).rectangle((500,500,511,511),fill=(255,255,255,255))
    ztex(im,'RTS_FONT')
    open('src/font.h','w').write('struct Gl{int c,x,y,w;};static const Gl GL[]={'+','.join('{%d,%d,%d,%d}'%g for g in L)+'};\n')
G,W,B,R,S,D=(222,184,92),(235,228,210),(110,70,36),(200,50,30),(150,152,160),(40,34,30)
def icons():
    A=Image.new('RGBA',(512,512),(0,0,0,0)); s=4
    def ic(n,bg,f):
        im=Image.new('RGBA',(64*s,64*s)); d=ImageDraw.Draw(im)
        for y in range(64*s): t=y/(64*s); d.line((0,y,64*s,y),fill=tuple(int(c*(1.15-.6*t)) for c in bg)+(255,))
        P=lambda c,*p:d.polygon([(x*s,y*s) for x,y in p],fill=c); E=lambda c,x,y,r,q=None:d.ellipse(((x-r)*s,(y-(q or r))*s,(x+r)*s,(y+(q or r))*s),fill=c); L=lambda c,w,*p:d.line([(x*s,y*s) for x,y in p],fill=c,width=int(w*s),joint='curve')
        f(P,E,L); d.rectangle((0,0,64*s-1,64*s-1),outline=(20,14,8,255),width=2*s)
        A.paste(im.resize((64,64),Image.LANCZOS),(n%8*64,n//8*64))
    bb,uu,mm,hh=(96,74,50),(66,82,62),(62,56,98),(112,48,40)
    def hq(P,E,L): P(S,(12,54),(12,24),(52,24),(52,54)); [P(S,(x,24),(x,16),(x+7,16),(x+7,24)) for x in(12,23,34,45)]; P(D,(26,54),(26,40),(32,34),(38,40),(38,54)); L(B,2,(32,16),(32,5)); P(R,(32,5),(46,9),(32,13))
    def dom(P,E,L): P(W,(16,52),(16,32),(48,32),(48,52)); P(R,(9,34),(32,12),(55,34)); P(B,(27,52),(27,39),(37,39),(37,52))
    def kop(P,E,L): P(S,(6,54),(18,22),(34,12),(50,24),(58,54)); P(D,(22,54),(22,36),(42,36),(42,54)); L(B,3,(20,54),(20,34),(44,34),(44,54)); P((90,150,230),(28,54),(32,42),(37,54))
    def sword(P,E,L,x=0): L(S,5,(16+x,48),(46+x,16)); P(W,(43+x,13),(51+x,10),(49+x,19)); L(G,4,(14+x,40),(25+x,50)); L(B,5,(12+x,53),(18+x,47))
    def kos(P,E,L): sword(P,E,L); L(S,5,(48,48),(18,16)); P(W,(21,13),(13,10),(15,19)); L(G,4,(50,40),(39,50)); L(B,5,(52,53),(46,47))
    def mag(P,E,L): P(S,(23,54),(25,24),(39,24),(41,54)); P((80,70,170),(19,26),(32,6),(45,26)); E(G,32,33,4); L(W,1.5,(12,14),(12,22)); L(W,1.5,(8,18),(16,18)); L(W,1.5,(52,30),(52,38)); L(W,1.5,(48,34),(56,34))
    def pick(P,E,L): L(B,5,(20,54),(38,18)); L(S,6,(16,26),(28,15),(42,15),(54,28))
    def bow(P,E,L): L(B,4,(20,10),(38,18),(44,32),(38,46),(20,54)); L(W,1.2,(20,10),(20,54)); L(W,2,(10,32),(50,32)); P(S,(50,27),(58,32),(50,37))
    def paw(P,E,L): E(W,32,42,12,10); [E(W,x,y,5,7) for x,y in((15,30),(26,20),(38,20),(49,30))]
    def shield(P,E,L): P(S,(12,12),(52,12),(50,36),(32,56),(14,36)); P(R,(18,18),(32,18),(32,48),(20,34)); P(W,(32,18),(46,18),(44,34),(32,48))
    def crown(P,E,L): P(G,(10,48),(8,20),(21,33),(32,14),(43,33),(56,20),(54,48)); [E(R,x,42,3) for x in(20,32,44)]
    def flame(P,E,L): P(R,(32,6),(48,30),(46,48),(32,57),(18,48),(16,32),(25,34)); P((245,160,40),(33,24),(41,40),(38,50),(32,54),(25,48),(24,40)); 
    def drop(P,E,L): P((80,150,235),(32,8),(47,34),(17,34)); E((80,150,235),32,40,16); E((190,220,255),26,42,4,7)
    def golem(P,E,L): P(S,(18,30),(26,18),(40,18),(47,30),(44,54),(20,54)); P((110,112,122),(25,18),(27,8),(38,8),(40,18)); L(S,8,(16,28),(9,46)); L(S,8,(48,28),(55,46)); E(R,30,13,1.6); E(R,36,13,1.6)
    def demon(P,E,L): P((150,30,40),(18,24),(46,24),(40,48),(32,56),(24,48)); P(W,(18,26),(8,8),(27,22)); P(W,(46,26),(56,8),(37,22)); P(G,(23,34),(30,37),(24,39)); P(G,(41,34),(34,37),(40,39))
    def star(P,E,L): P(G,*[(32+(26 if i%2==0 else 11)*math.sin(i*math.pi/5),33-(26 if i%2==0 else 11)*math.cos(i*math.pi/5)) for i in range(10)])
    def orec(P,E,L): P((90,150,230),(32,6),(44,24),(38,56),(24,56),(18,26)); P((160,205,255),(32,6),(32,56),(24,56),(18,26)); P((60,110,200),(44,30),(54,40),(50,56),(38,56))
    def wood(P,E,L): [ (L(B,11,(12,y),(50,y)),E(G,51,y,5.5)) for y in(44,)]; L(B,11,(16,30),(48,30)); E(G,49,30,5.5); L(B,11,(20,17),(44,17)); E(G,45,17,5.5)
    def ppl(P,E,L): E(W,32,20,9); P(W,(14,54),(18,36),(32,31),(46,36),(50,54))
    for n,(c,f) in enumerate([(bb,hq),(bb,dom),(bb,kop),(bb,kos),(bb,mag),(uu,pick),(uu,sword),(uu,bow),(uu,paw),(uu,shield),(uu,crown),(mm,flame),(mm,drop),(mm,golem),(mm,demon),(hh,star),(bb,orec),(bb,wood),(bb,ppl)]): ic(n,c,f)
    c=Image.new('RGBA',(256,256),(0,0,0,0)); d=ImageDraw.Draw(c); Q=[(6,6),(6,196),(52,154),(84,230),(120,214),(88,142),(150,142)]
    d.polygon(Q,fill=(245,214,130,255)); d.line(Q+Q[:2],fill=(20,14,8,255),width=14,joint='curve'); A.paste(c.resize((64,64),Image.LANCZOS),(3*64,2*64))
    ztex(A,'RTS_ICON'); A.save(O+'ikony.png')
font(); icons()

for i,c in enumerate(((225,45,35),(60,120,245),(60,200,75),(245,200,50),(28,23,18),(225,215,190))):
    im=Image.new('RGBA',(32,32),c+(255,)); d=ImageDraw.Draw(im)
    for y in range(0,32,8): d.line((0,y,32,y),fill=tuple(int(v*.88) for v in c)+(255,))
    ztex(im,'RTS_K%d'%i)

import random
q=random.Random(5); im=Image.new('RGBA',(128,128),(46,78,30,255)); d=ImageDraw.Draw(im)
for i in range(1500):
    x,y=q.randrange(128),q.randrange(128); t=q.random(); c=(int(40+60*t),int(70+80*t),int(24+34*t),255); l=q.randrange(5,13); e=q.uniform(-4,4)
    for ox in(-128,0,128):
        for oy in(-128,0): d.line((x+ox,y+oy,x+ox+e,y+oy+l),fill=c,width=1)
ztex(im,'RTS_LEAF')
ztex(Image.new('RGBA',(64,64),(8,8,0,255)),'RTS_CIEN') # ciemny wylot jaskini
