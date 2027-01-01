# Grafika "co doszlo od 5.0": prawdziwe zrzuty z gry, rama i kamien z menu moda, napisy czcionka Gothica
from PIL import Image,ImageDraw,ImageFont
import numpy as np,sys; sys.path.insert(0,'./trailer'); import gfont
D='../gothic-rts-github/docs/img/'; LA=Image.Resampling.LANCZOS
KAM=Image.open(D+'kamien.webp').convert('RGB'); RAM=Image.open(D+'rama.webp').convert('RGBA'); K=36
F=lambda n,s:ImageFont.truetype('C:/Windows/Fonts/'+n,s)
ZD={'5.0':('moddb/5 obrazkow/4-demon.jpg',(330,90,1230,586)),'5.1':('moddb/5 obrazkow/2-mury.jpg',(420,90,1400,588)),'5.2':('out/t_gs0.png',(150,60,780,380)),
 '5.3':('out/start%d.jpg',(0,0,500,200)),'5.4':('out/t_k1.png',(150,110,880,481)),'5.5':('out/t_m00.png',(330,150,950,492)),'5.6':('out/t_a01.png',(440,0,1095,453)),'5.6b':('out/t_z02.png',(330,45,830,391))}
T={'pl':('Co nowego od wersji 5.0',{
 '5.0':('Stal i Krew',['Walka wręcz jak w Gothicu','Kuźnia: lepsza broń i pancerze','Nowe moce, demon i osady','Patrol i kolejka rozkazów']),
 '5.1':('Mury obronne',['Bramy, baszty i strzelcy na murach','Trolle ciskają głazami','Ulepszane kopalnie','Gra trwa, aż stracisz każdą bazę']),
 '5.2':('Mądrzejszy komputer',['Komputer dobiera kontry','Wyraźne kontry jednostek','Leczenie poza walką','Straż przy koszarach i wieżach']),
 '5.3':('Wolne przejścia',['Jednostki nie klinują się w bazie','Jaśniejsze opisy jednostek','Równiejsze frakcje','Nowy obrazek startowy']),
 '5.4':('Mocniejsza obrona',['Mury same się naprawiają','Brama tam, gdzie chcesz','Nowe kursory frakcji','Leśnicy rąbią toporami']),
 '5.5':('Życie w obozach',['Kowale, ławki, fajka i bębny','Ognisty jaszczur pilnuje rudy','Budynki płoną i się walą','Oddziały do 5 razy większe']),
 '5.6':('Broń, chód i bestia',['Broń schowana, aż pojawi się wróg','Dobywanie i chód z Gothica 1','Kod zola przywołuje bestię','Kody nie działają w grze sieciowej'])}),
'en':("What's new since 5.0",{
 '5.0':('Steel and Blood',['Melee combat as in Gothic','Smithy: better weapons and armour','New powers, demon and settlements','Patrols and queued orders']),
 '5.1':('Defensive walls',['Gates, towers and archers on walls','Trolls hurl boulders','Mine upgrades','Play on until every base is lost']),
 '5.2':('Smarter computer',['The computer counters your army','Clearer unit counters','Healing outside combat','Guards at barracks and towers']),
 '5.3':('Free passages',['Units no longer get stuck in bases','Clearer unit descriptions','More even factions','New start picture']),
 '5.4':('Stronger defence',['Walls repair themselves','A gate where you want it','New faction cursors','Foresters chop with axes']),
 '5.5':('Life in the camps',['Smiths, benches, pipes and drums','A fire lizard guards the ore','Buildings burn and collapse','Squads up to 5 times larger']),
 '5.6':('Weapons, walk, beast',['Weapons sheathed until battle','Original draw and walk from Gothic 1','Code zola summons a beast','Codes do not work in multiplayer'])})}
def kam(w,h,j=1.):
    o=Image.new('RGB',(w,h)); [o.paste(KAM,(x,y)) for x in range(0,w,KAM.width) for y in range(0,h,KAM.height)]; return o.point(lambda v:int(v*j))
def nap(t,h,g=((255,236,184),(201,154,88))):
    m=gfont.maska(t,h); f=(np.arange(m.height)/m.height)[:,None,None]; a=np.zeros((m.height,m.width,3)); a[:]=np.array(g[0])*(1-f)+np.array(g[1])*f
    return Image.fromarray(np.dstack([a,np.asarray(m.convert('L'))]).astype(np.uint8),'RGBA')
def rama(o,x,y,w,h,k=18):
    L=RAM.width; s=LA; pl=lambda b,r:RAM.crop(b).resize(r,s)
    g,d,l,p=(pl(b,r) for b,r in(((K,0,L-K,K),((L-2*K)*k//K,k)),((K,L-K,L-K,L),((L-2*K)*k//K,k)),((0,K,K,L-K),(k,(L-2*K)*k//K)),((L-K,K,L,L-K),(k,(L-2*K)*k//K))))
    q=Image.new('RGBA',(w,h))
    for i in range(0,w,g.width): q.paste(g,(i,0)); q.paste(d,(i,h-k))
    for i in range(0,h,l.height): q.paste(l,(0,i)); q.paste(p,(w-k,i))
    for b,(a,c) in(((0,0,K,K),(0,0)),((L-K,0,L,K),(w-k,0)),((0,L-K,K,L),(0,h-k)),((L-K,L-K,L,L),(w-k,h-k))): q.paste(pl(b,(k,k)),(a,c))
    o.paste(q,(x,y),q)
def zdj(n,w,h,j):
    p,b=ZD[n]
    if n=='5.3': # caly obrazek startowy, bez przycinania
        m=Image.open(p%dict(pl=0,en=1)[j]).convert('RGB'); m=m.resize((w,round(m.height*w/m.width)),LA); o=Image.new('RGB',(w,h),(26,5,4)); o.paste(m,(0,(h-m.height)//2)); return o
    m=Image.open(p).convert('RGB').crop(b); r=max(w/m.width,h/m.height); m=m.resize((round(m.width*r),round(m.height*r)),LA); a,c=(m.width-w)//2,(m.height-h)//2
    return m.crop((a,c,a+w,c+h)).point(lambda v:min(255,int(v*1.12)))
def rob(j):
    W,MX,GX,CW,HD,CH=1920,30,16,453,236,500; H=HD+2*CH+GX+30; o=kam(W,H,.8); d=ImageDraw.Draw(o); ty,V=T[j]
    l=Image.open(D+f'tytul-{j}.webp').convert('RGBA'); l=l.resize((round(l.width*190/l.height),190),LA); o.paste(l,(MX+14,22),l)
    n=nap(ty,84); x=MX+14+l.width; o.paste(n,(x+(W-MX-x-n.width)//2,74),n)
    FF=[F('palab.ttf',n) for n in(24,23,22,21)]; fz=(232,214,178)
    for i,(v,(t,P)) in enumerate(V.items()):
        sz=CW*2+GX if v=='5.6' else CW; x=MX+i%4*(CW+GX); y=HD+i//4*(CH+GX); c=kam(sz,CH,1.15); o.paste(c,(x,y)); k=18; zh=304 if v=='5.6' else 230
        if v=='5.6': w1=(sz-2*k-4)//2; o.paste(zdj('5.6',w1,zh,j),(x+k,y+k)); o.paste(zdj('5.6b',sz-2*k-4-w1,zh,j),(x+k+w1+4,y+k))
        else: o.paste(zdj(v,sz-2*k,zh,j),(x+k,y+k))
        d.line((x+k,y+k+zh,x+sz-k,y+k+zh),fill=(150,112,60),width=3)
        a=nap(v,52,((255,150,110),(190,40,30))); o.paste(a,(x+k+14,y+k+zh+12),a); b=nap(t,36); mx=sz-2*k-a.width-44
        if b.width>mx: b=b.resize((mx,round(b.height*mx/b.width)),LA)
        o.paste(b,(x+k+14+a.width+16,y+k+zh+12+(a.height-b.height)//2),b)
        for q,s in enumerate(P):
            sz2=sz; yy=y+k+zh+78+q*37; cx=x+k+22
            if v=='5.6': yy=y+k+zh+78+q%2*37; cx+=q//2*(sz//2-4); sz2=sz//2
            f=next(g for g in FF if d.textlength(s,font=g)<=sz2-2*k-50 or g is FF[-1]); d.polygon([(cx,yy+9),(cx+6,yy+16),(cx,yy+23),(cx-6,yy+16)],fill=(200,70,45)); w=d.textlength(s,font=f)
            if w>sz2-2*k-50: print('ZA DLUGIE',j,v,s,w)
            d.text((cx+17,yy),s,font=f,fill=fz)
        rama(o,x,y,sz,CH)
    o.save(f'grafika/zmiany-5.0-5.6-{j}.png'); o.save(f'grafika/zmiany-5.0-5.6-{j}.jpg',quality=91); print(o.size)
if __name__=='__main__':
    import os; os.makedirs('grafika',exist_ok=True); [rob(j) for j in('pl','en')]
