# Strona internetowa moda -> ../gothic-rts-github/docs (GitHub Pages). Opisy wersji bierze z wydan na GitHubie.
# Uruchamiac po kazdym nowym wydaniu: python strona.py
import html,json,os,re,shutil,subprocess,sys
import numpy as np
from PIL import Image,ImageFilter
import baner,strona_jezyki as SJ; sys.path.insert(0,'trailer'); import gfont
G='https://github.com/ZolaGorgon97/Gothic-1-Bitwa-o-Bariere'; URL='https://zolagorgon97.github.io/Gothic-1-Bitwa-o-Bariere/'
MD='https://www.moddb.com/mods/gothic-battle-for-the-barrier-bitwa-o-barier'; YT='https://www.youtube.com/@Zola_Gorgon'
R='../gothic-rts-github/'; D=R+'docs/'; Z=R+'zrzuty/'; T='trailer/'; O='moddb/obrazki/'
# film 5.1: po wrzuceniu na YouTube wpisac tu id filmu zamiast None
F51={'pl':None,'en':None}; F51MD=MD+'/videos/gothic-battle-for-the-barrier-trailer-51-until-the-walls-fall'
esc=html.escape

def obraz(src,nazwa,w=1600,q=82):
    m=Image.open(src).convert('RGB') if isinstance(src,str) else src
    if m.width>w: m=m.resize((w,round(m.height*w/m.width)),Image.LANCZOS)
    m.save(D+'img/'+nazwa+'.webp',quality=q,method=6); return m.size

# ---------- wersje ----------
def wiersz(t):
    t=esc(t,quote=False); t=re.sub(r'`([^`]+)`',r'<code>\1</code>',t); t=re.sub(r'\*\*(.+?)\*\*',r'<strong>\1</strong>',t)
    return re.sub(r'\[([^\]]+)\]\((https?://[^)\s]+)\)',r'<a href="\2">\1</a>',t)
def zmiany(body,j):
    if j in SJ.KOL: return re.sub(r'<(h4|li|p)>(.*?)</\1>',lambda m:f'<{m[1]}>{SJ.nota(m[2],j)}</{m[1]}>',zmiany(body,'en'))
    p=re.split(r'^## Polski\s*$',body.replace('\r',''),flags=re.M); b=p[0] if j=='en' else p[1]; out=[]; ul=False; pomin=False
    for l in b.split('\n'):
        l=l.strip(); h=re.match(r'#{1,4} (.+)',l); n=None
        if h:
            pomin=bool(re.match(r'Instal',h[1])); 
            if not pomin and not re.match(r"(What's new|New since|New in|Co nowego|Nowe w|Nowości od|Gothic:)",h[1]): n=h[1]
        elif pomin: continue
        elif re.fullmatch(r'\*\*[^*]+\*\*',l): n=l.strip('*')
        elif l.startswith('- '):
            if not ul: out.append('<ul>'); ul=True
            out.append('<li>'+wiersz(l[2:])+'</li>'); continue
        elif re.match(r'(All players|W grze sieciowej|The mod itself|Sam mod )',l): n='\0'+l
        if n:
            if ul: out.append('</ul>'); ul=False
            out.append('<p>'+wiersz(n[1:])+'</p>' if n[0]=='\0' else '<h4>'+esc(n)+'</h4>')
    if ul: out.append('</ul>')
    return ''.join(out)
NAZWY={'v5.6':('Aż runą mury','Until the Walls Fall'),'v5.5':('Aż runą mury','Until the Walls Fall'),'v5.4':('Aż runą mury','Until the Walls Fall'),'v5.3':('Aż runą mury','Until the Walls Fall'),'v5.2':('Aż runą mury','Until the Walls Fall'),'v5.1':('Aż runą mury','Until the Walls Fall'),'v5.0':('Stal i Krew','Steel and Blood'),'v4.0':('Wieża Xardasa',"Xardas' Tower")}
MIES='stycznia lutego marca kwietnia maja czerwca lipca sierpnia września października listopada grudnia'.split()
MON='January February March April May June July August September October November December'.split()
def data(s,j):
    r,m,d=map(int,s[:10].split('-'))
    if j in SJ.KOL: return f'{d}. {SJ.MIES[j][m-1]} {r}' if j=='de' else f'{d} {SJ.MIES[j][m-1]} {r}'
    return f'{d} {MIES[m-1]} {r}' if j=='pl' else f'{MON[m-1]} {d}, {r}'

# ---------- wyglad: kawalki zrzutu z menu moda ----------
def ozdoby():
    m=Image.open('moddb/5 obrazkow/5-menu-potyczki.jpg').convert('RGB'); K=36; L=256; X=Image.Resampling.LANCZOS
    r=Image.new('RGBA',(2*K+2*L,2*K+2*L)); c=lambda *b:m.crop(b)
    def dwa(q,poz): # odbicie: krawedz powtarza sie bez szwu
        o=Image.new('RGB',(2*L,K) if poz else (K,2*L)); o.paste(q,(0,0)); o.paste(q.transpose(Image.Transpose.FLIP_LEFT_RIGHT if poz else Image.Transpose.FLIP_TOP_BOTTOM),(L,0) if poz else (0,L)); return o
    r.paste(dwa(c(300,45,300+L,45+K),1),(K,0)); r.paste(dwa(c(300,1073-K,300+L,1073),1),(K,K+2*L)); r.paste(dwa(c(144,300,144+K,300+L),0),(0,K)); r.paste(dwa(c(1775-K,300,1775,300+L),0),(K+2*L,K))
    for x,y,a,b in((144,45,0,0),(1775-K,45,K+2*L,0),(144,1073-K,0,K+2*L),(1775-K,1073-K,K+2*L,K+2*L)): r.paste(c(x,y,x+K,y+K),(a,b))
    r.save(D+'img/rama.webp',quality=90,method=6)
    for n,b,kol in(('przycisk',(213,849,491,906),(252,262)),('przycisk2',(213,697,396,753),(307,310))): # okucia bez napisu
        a=np.asarray(c(*b)).astype(float); g=a[:,kol[0]-b[0]:kol[1]-b[0]].mean(1,keepdims=True); o=a.copy(); o[13:-13,33:-33]=g[13:-13]
        q=Image.fromarray(o.astype(np.uint8)); q.resize((q.width*2,q.height*2),X).save(D+'img/'+n+'.webp',quality=92,method=6)
    q=c(1420,880,1740,1040); q=q.filter(ImageFilter.GaussianBlur(.8)).point(lambda v:min(255,int(v*1.25+3))); o=Image.new('RGB',(640,320))
    for i in range(4): t=q.transpose(Image.Transpose.FLIP_LEFT_RIGHT) if i%2 else q; o.paste(t.transpose(Image.Transpose.FLIP_TOP_BOTTOM) if i>1 else t,(i%2*320,i//2*160))
    o.save(D+'img/kamien.webp',quality=88,method=6)
    q=Image.open(Z+'wieza.jpg').convert('RGB').crop((1428,803,1568,873)); q=q.resize((420,210),X); a=np.asarray(q).astype(float); l=a.max(2); al=np.clip((l-26)/26,0,1)*255
    q=Image.fromarray(np.dstack([(a*1.55).clip(0,255),al]).astype(np.uint8),'RGBA'); q.save(D+'img/czaszka.webp',quality=90,method=6)
    import kursory
    k=kursory.komplet(0); k[0].resize((40,40),X).save(D+'img/kur0.png'); k[2].resize((40,40),X).save(D+'img/kur1.png')
def tytuly(ROZ): # logo z menu gry i podtytul moda, jak w menu glownym
    import zenkit,glob
    v=zenkit.Vfs()
    for f in glob.glob('D:/Steam/steamapps/common/Gothic/Data/*.VDF'):
        if 'RTS' in f.upper(): continue
        try: v.mount_disk(f)
        except Exception: pass
    x=zenkit.Texture.load(v.find('MENU_GOTHIC-C.TEX').data); l=Image.frombytes('RGBA',(x.width,x.height),bytes(x.mipmap_rgba(0))); l=l.crop(l.getchannel('A').point(lambda a:255*(a>20)).getbbox()); l=l.resize((700,round(700*l.height/l.width)),Image.LANCZOS)
    for j,i in(('pl',0),('en',1),('de',2),('ru',3),('uk',4)):
        t=Image.open('out/tyt%d.png'%i); t=t.crop(t.getbbox()); o=Image.new('RGBA',(1024,l.height+t.height+6)); o.alpha_composite(l,(162,0)); o.alpha_composite(t,((1024-t.width)//2,l.height+6)); o.save(D+f'img/tytul-{j}.webp',quality=90,method=6); ROZ['tytul-'+j]=o.size
_nap={}; ZN=56
def N(t): # napis czcionka Gothica; tekst zostaje dla czytnikow i wyszukiwarek
    t=t.replace('’',"'").replace('–','-'); w=t.split()
    for x in w: _nap.setdefault(x,None)
    return f'<span class="n"><span class="u">{esc(t)}</span><span aria-hidden="true">'+' '.join(f'@@{x}@@' for x in w)+'</span></span>'
def wstaw(h,j): # wszystkie slowa strony w jednym obrazku
    W=1400; x=y=0; poz={}
    M={t:gfont.maska(t,ZN) for t in sorted(set(re.findall('@@(.+?)@@',h)))}
    for t,m in M.items():
        if x+m.width+4>W: x=0; y+=ZN+6
        poz[t]=(x,y,m.width); x+=m.width+4
    H=y+ZN+6; k=Image.new('L',(W,H))
    for t,m in M.items(): k.paste(m,poz[t][:2])
    g=np.zeros((H,W,3)); f=((np.arange(H)%(ZN+6))/ZN).clip(0,1)[:,None,None]; g[:]=np.array((255,236,184))*(1-f)+np.array((201,154,88))*f
    a=np.dstack([g,np.asarray(k).astype(float)]).astype(np.uint8); Image.fromarray(a,'RGBA').save(D+f'img/napisy-{j}.webp',lossless=True,method=6)
    e=lambda v:('%.3f'%(v/ZN)).rstrip('0').rstrip('.')
    return re.sub('@@(.+?)@@',lambda q:'<i style="width:%sem;background-position:-%sem -%sem"></i>'%(e(poz[q[1]][2]),e(poz[q[1]][0]),e(poz[q[1]][1])),h),e(W)

# ---------- teksty ----------
S={
'en':dict(lang='en',inny='pl/',innyn='Polski',baza='',tytul='Gothic: Battle for the Barrier',szuk='Battle for the Barrier – Gothic 1 RTS Mod',pod='Until the Walls Fall',
 opis='A free, open-source fan mod that turns Gothic 1 into a real-time strategy game. For 2 to 8 players, alone or online.',
 lead='A free fan mod that turns Gothic 1 into a real-time strategy game. Mine magic ore, build a camp, lead squads and heroes, and tear down the enemy strongholds.',
 nav=[('films','Videos'),('factions','Factions'),('screens','Screenshots'),('versions','Versions'),('install','Install'),('licence','Open source')],
 pobierz='Download version %s',pobierz2='Windows, 36 MB. You need Gothic 1 from Steam.',zobacz='Watch the trailer',conowego='What is new',
 filmyh='Watch it in motion',nowy='Trailer 5.1: Until the Walls Fall',nowyd='The whole mod in under two minutes.',namd='Plays on ModDB',nayt='Plays from YouTube',graj='Play',ytinfo='Videos load from YouTube only after you click them.',kanal='All videos on YouTube',
 frh='Four camps, four ways to win',
 fr=[('Old Camp','A strong economy. The king sends ore and wood, and troops train faster.'),('New Camp','Hard hits, low health. A stronghold upgrade adds damage to the whole army.'),('Swamp Camp','The largest squads, protected by a barrier that grows back.'),('Orcs','Few warriors, but very strong ones, with trolls that hurl boulders at walls.')],
 grh='A strategy game that still feels like Gothic',
 gr=[('mury','Build it, wall it, hold it','Houses, mines, barracks, mage towers, smithies and watchtowers. Walls come with gates, towers and archers. Capture outposts and turn them into new strongholds: you lose only when every base is gone.'),
     ('demon','Blows with weight','Warriors circle, step back, parry and strike in combos with Gothic’s own animations, and stagger when hit. Squads march behind a leader with a banner and grow with experience.'),
     ('superbron','Magic that changes the battle','Every faction has its own powers, such as Thunderstorm, Pyrokinesis or Call of the Ancestors. The Ore Mound adds a superweapon every four minutes.')],
 trh='Ways to play',tr=[('Skirmish','Against the computer in three modes: destroy the enemy, hold Xardas’ Tower for 8 minutes, or survive 16 waves of creatures.'),('Campaign','A roguelike expedition from the exchange place to the Orc City, alone or for two.'),('Multiplayer','2 to 8 people over an IP address, with alliances and computer players in empty slots.'),('Map editor','Draw your own map and play on it. Online, it is sent to the other players.')],
 zrh='Screenshots',zamk='Close',pop='Previous',nas='Next',
 zmg='The most important changes from version 5.0 to 5.6',weh='Every version and what changed',wei='Newest first. Open a version to read its changes.',wydanie='This version on GitHub',
 insh='Install it in a few minutes',ins=['Download the installer and run it. It has no paid digital signature, so Windows may warn you: choose “More info”, then “Run anyway”.','Check the Gothic 1 folder and pick a language: English, German, Russian, Ukrainian or Polish.','Click <strong>Install</strong>. The mod is built from your own copy of the game.','Start it with the <strong>Bitwa o Bariere</strong> shortcut on your desktop.'],
 poth='What you need',pot=['64-bit Windows','Gothic 1 from Steam, version 1.08k_mod, started at least once','1.5 GB of free space during installation'],usun='Regular Gothic and its saves stay unchanged. To remove the mod, run the installer again and click “Remove mod”.',akt='Already have the mod? Get the updater',podr='Game manual',podrl=G+'/blob/main/MANUAL.md',insl=G+'/blob/main/INSTALL.en.md',insn='Full installation guide',
 lih='Open source, MIT licence',lit='The code and build scripts are public. The MIT licence lets you use, copy, change and share them, also commercially, as long as you keep the copyright and licence notice. They come with no warranty.',
 lin='<strong>The licence does not cover Gothic itself:</strong> its name, characters, models, textures, recordings and music, screenshots, or packages built from its files.',
 kod='Browse the code',lic='Read the licence',bud='Build it yourself',budl=G+'/blob/main/BUILDING.md',blad='Report a problem',
 stopka='An unofficial fan project, not affiliated with the creators or publisher of Gothic. The mod contains no game files from Gothic beyond two finished pictures of scenes.',
 md='Mod page on ModDB',ytn='YouTube channel',gh='Code on GitHub'),
'pl':dict(lang='pl',inny='../',innyn='English',baza='../',tytul='Gothic: Bitwa o Barierę',szuk='Bitwa o Barierę – mod do Gothic 1 (RTS)',pod='Aż runą mury',
 opis='Darmowy fanowski mod z otwartym kodem, który zamienia Gothica 1 w strategię czasu rzeczywistego. Od 2 do 8 graczy, samemu albo przez sieć.',
 lead='Darmowy fanowski mod, który zamienia Gothica 1 w strategię czasu rzeczywistego. Wydobywaj magiczną rudę, buduj obóz, prowadź oddziały i bohaterów, a na końcu zburz twierdze wrogów.',
 nav=[('films','Filmy'),('factions','Frakcje'),('screens','Zrzuty'),('versions','Wersje'),('install','Instalacja'),('licence','Otwarty kod')],
 pobierz='Pobierz wersję %s',pobierz2='Windows, 36 MB. Potrzebny jest Gothic 1 ze Steama.',zobacz='Zobacz trailer',conowego='Co nowego',
 filmyh='Zobacz moda w ruchu',nowy='Trailer 5.1: Aż runą mury',nowyd='Cały mod w niecałe dwie minuty, z angielskimi napisami.',namd='Otwiera się na ModDB',nayt='Odtwarza się z YouTube',graj='Odtwórz',ytinfo='Filmy ładują się z YouTube dopiero po kliknięciu.',kanal='Wszystkie filmy na YouTube',
 frh='Cztery obozy, cztery drogi do zwycięstwa',
 fr=[('Stary Obóz','Silna gospodarka. Król przysyła rudę i drewno, a wojsko szkoli się szybciej.'),('Nowy Obóz','Mocne ciosy, mało zdrowia. Ulepszenie twierdzy zwiększa obrażenia całego wojska.'),('Obóz na Bagnie','Największe oddziały, które chroni odnawialna bariera.'),('Orkowie','Mało wojowników, za to bardzo silnych, i trolle ciskające głazami w mury.')],
 grh='Strategia, w której nadal czuć Gothica',
 gr=[('mury','Zbuduj, otocz murem, utrzymaj','Domy, kopalnie, koszary, wieże magów, kuźnie i wieże strażnicze. Mury mają bramy, baszty i strzelców. Zajmuj posterunki i zamieniaj je w nowe twierdze: przegrywasz dopiero po stracie wszystkich baz.'),
     ('demon','Ciosy, które czuć','Wojownicy krążą, cofają się, parują i biją seriami z animacjami Gothica, a trafieni się chwieją. Oddziały idą za dowódcą ze sztandarem i zdobywają doświadczenie.'),
     ('superbron','Magia, która odwraca bitwę','Każda frakcja ma własne moce, na przykład Burzę piorunów, Pirokinezę albo Zew przodków. Kopiec rudy co cztery minuty daje superbroń.')],
 trh='Jak można grać',tr=[('Potyczka','Z komputerem w trzech trybach: zniszcz wroga, utrzymaj Wieżę Xardasa przez 8 minut albo przetrwaj 16 fal stworów.'),('Kampania','Wyprawa roguelike od placu wymiany do Miasta Orków, samemu albo we dwóch.'),('Multiplayer','Od 2 do 8 osób po adresie IP, z sojuszami, a wolne miejsca zajmuje komputer.'),('Edytor map','Narysuj własną mapę i zagraj na niej. W sieci sama wysyła się do pozostałych graczy.')],
 zrh='Zrzuty ekranu',zamk='Zamknij',pop='Poprzedni',nas='Następny',
 weh='Wszystkie wersje i zmiany',zmg='Najważniejsze zmiany od wersji 5.0 do 5.6',wei='Od najnowszej. Otwórz wersję, żeby przeczytać, co się w niej zmieniło.',wydanie='Ta wersja na GitHubie',
 insh='Instalacja zajmuje kilka minut',ins=['Pobierz instalator i uruchom go. Nie ma płatnego podpisu cyfrowego, więc Windows może ostrzec: wybierz „Więcej informacji”, a potem „Uruchom mimo to”.','Sprawdź folder Gothica 1 i wybierz język: polski, angielski, niemiecki, rosyjski albo ukraiński.','Kliknij <strong>Zainstaluj</strong>. Mod powstaje z plików Twojej własnej gry.','Uruchom grę skrótem <strong>Bitwa o Bariere</strong> na pulpicie.'],
 poth='Co jest potrzebne',pot=['64-bitowy Windows','Gothic 1 ze Steama w wersji 1.08k_mod, uruchomiony choć raz','1,5 GB wolnego miejsca na czas instalacji'],usun='Zwykły Gothic i jego zapisy zostają bez zmian. Żeby usunąć moda, uruchom ponownie instalator i kliknij „Usuń mod”.',akt='Masz już moda? Pobierz aktualizator',podr='Instrukcja gry',podrl=G+'/blob/main/INSTRUKCJA.md',insl=G+'/blob/main/README.pl.md#instalacja',insn='Pełny opis instalacji',
 lih='Otwarty kod, licencja MIT',lit='Kod i skrypty budujące są publiczne. Licencja MIT pozwala ich używać, kopiować je, zmieniać i rozpowszechniać, także komercyjnie, jeśli zachowasz informację o autorze i treść licencji. Nie dają żadnej gwarancji.',
 lin='<strong>Licencja nie obejmuje samego Gothica:</strong> jego nazwy, postaci, modeli, tekstur, nagrań i muzyki, zrzutów ekranu ani paczek zbudowanych z jego plików.',
 kod='Zobacz kod',lic='Przeczytaj licencję (po angielsku)',bud='Zbuduj mod samodzielnie',budl=G+'/blob/main/BUDOWANIE.md',blad='Zgłoś problem',
 stopka='Nieoficjalny projekt fanowski, niepowiązany z twórcami ani wydawcą Gothica. Poza dwoma gotowymi obrazami scen instalator nie zawiera niczego z Gothica.',
 md='Strona moda na ModDB',ytn='Kanał na YouTube',gh='Kod na GitHubie')}
S['en']['stopka']='An unofficial fan project, not affiliated with the creators or publisher of Gothic. Apart from two finished pictures of scenes, the installer contains nothing from Gothic.'
# ---------- podglad frakcji, kampania, poradnik sieciowy ----------
TLU={l.split(' | ')[0].strip():[x.strip() for x in l.split(' | ')[1:]] for l in open('jezyki.txt',encoding='utf-8') if l.count(' | ')>=4}
SJ_WL=dict(ru={'Saturas':'Сатурас','Lee':'Ли',"Y'Berion":"Ю'Берион",'Troll':'Тролль'},uk={'Saturas':'Сатурас','Lee':'Лі',"Y'Berion":"Ю'Беріон",'Troll':'Троль'})
def tl(t,j): return t if j=='pl' else TLU[t][('en','de','ru','uk').index(j)] if t in TLU else SJ_WL.get(j,{}).get(t,t) # nazwy wlasne bez zmian
WOJ=[['Cień','Łucznik','Wilk','Strażnik','Magnat','Mag Ognia','Golemy','Katapulta'],['Szkodnik','Łucznik','Wilk','Najemnik','Dowódca najemników','Mag Wody','Golemy','Katapulta'],
 ['Nowicjusz','Łucznik','Wilk','Strażnik Świątynny','Mistrz straży','Guru','Golemy','Katapulta'],['Ork zwiadowca','Ork kusznik','Orczy pies','Orkowy wojownik','Ork elitarny','Szaman','Golemy','Troll']]
BOH=[['Gomez','Blizna','Kruk'],['Bezimienny','Milten','Gorn','Saturas','Lee'],['Lester',"Y'Berion"],['Ur-Shak','Śniący']]
MOC=dict(pl=['Straż zamkowa, Dostawa zza Bariery, Ostrzał z zamku, Łaska Innosa','Lodowa fala, Uzdrowienie, Burza piorunów, Lodowe golemy',"Sen, Kontrola umysłu, Wielkie Przyzwanie, Straż Y'Beriona, Pirokineza, Pięść burzy",'Szał bojowy, Trzęsienie ziemi, Zew przodków, Groza Śniącego'],
 en=['Castle Guard, Outside Delivery, Castle Bombardment, Grace of Innos','Ice Wave, Healing, Thunderstorm, Ice Golems',"Sleep, Mind Control, Great Invocation, Y'Berion's Guard, Pyrokinesis, Storm Fist",'Battle Rage, Earthquake, Call of the Ancestors, Dread of the Sleeper'])
KUZ=dict(pl=['Haracz dla Gomeza: połowa wartości każdego pokonanego wroga wraca do Ciebie w rudzie.','Runiczna broń: piechota, najemnicy i ich dowódcy zadają +35% obrażeń.','Sprzedaż bagiennego ziela: co 30 sekund +60 rudy i +40 drewna.','Furia: każdy cios ma 8% szansy na podwójne obrażenia. Potem Ciskanie głazów: trolle burzą budynki i mury z daleka.'],
 en=["Gomez's Tribute: half the value of every enemy you defeat comes back to you in ore.",'Runic Weapons: infantry, mercenaries and their captains deal +35% damage.','Swampweed Trade: +60 ore and +40 wood every 30 seconds.','Fury: every hit has an 8% chance to deal double damage. Then Boulder Throwing: trolls smash buildings and walls from afar.'])
KOP=dict(pl=['Kopalni bronią strażnicy.','Kopalnia daje dodatkową rudę.','Kopacze szybciej noszą surowce.','W kopalni pracują dodatkowi niewolnicy.'],en=['Guards defend the mine.','The mine gives extra ore.','Diggers carry their loads faster.','Extra slaves work in the mine.'])
S['pl'].update(nawk='Kampania',nawm='Multiplayer',frw='Wybierz frakcję, żeby zobaczyć jej obóz i wojsko.',woj='Wojsko',boh='Bohaterowie',moc='Moce',kuz='Ulepszenie w kuźni',kop='Kopalnia',dem='Każda frakcja może też przyzwać demona.',
 kah='Kampania: droga przez Kolonię',kal='Prowadzisz wyprawę od placu wymiany do Miasta Orków. Na mapie Kolonii wybierasz drogę wśród 20 miejsc, a każde to osobna bitwa z podanym wrogiem, siłą i nagrodą.',
 ka=[('Wybierz drogę','Zaplanuj szlak przez obozy, kopalnie i Wieżę Xardasa. Im dalej, tym silniejsi wrogowie i większe nagrody.'),('Weź bonus','Przed walką wybierasz jeden z trzech bonusów. Działa do końca wyprawy, a bonusy się sumują.'),('Kup stałe ulepszenia','Za zdobytą rudę wzmacniasz wojsko i bazę. Ulepszenia zostają także na następne wyprawy.')],
 kad='Jedną walkę możesz przegrać i powtórzyć, a druga porażka kończy wyprawę, chyba że masz „Medyków” albo „Drugą szansę”. Całą kampanię przejdziesz też we dwóch: kliknij „Zaproś gracza” i podaj znajomemu adres z ekranu.',
 muh='Multiplayer przez Radmin VPN',mul='Radmin VPN to darmowy program, który łączy komputery przez internet w jedną sieć. Wszyscy potrzebują tej samej wersji moda.',
 mu=[('Zainstaluj Radmin VPN','Każdy gracz pobiera program ze strony <a href="https://www.radmin-vpn.com/">radmin-vpn.com</a> i sprawdza, czy ma włączone ON. Jedna osoba, gospodarz, otwiera menu Sieć i wybiera „Utwórz sieć”.'),('Utwórz sieć','Gospodarz wymyśla nazwę i hasło sieci, a potem podaje je znajomym.'),('Dołącz do sieci','Znajomi wybierają „Dołącz do sieci” i wpisują tę samą nazwę i hasło.'),('Załóż grę','W modzie gospodarz klika Multiplayer i „Załóż grę”. Na dole ekranu widzi swój adres i wysyła go znajomym.'),('Wpisz adres','Znajomi klikają Multiplayer, wpisują adres gospodarza i klikają „Dołącz”.'),('Wybierzcie frakcje i start','Każdy wybiera frakcję i kolor, a gospodarz także mapę, tryb i drużyny. Potem klika „Rozpocznij”.')],
 mpr='Adres i nazwa sieci na obrazkach są przykładowe.',mfi='Zobacz to na filmie',nieh='Nie łączy?',
 nie=['Sprawdź, czy Radmin VPN ma ON i czy adres gospodarza się zgadza.','Gdy Windows zapyta o zaporę dla GothicRTS.exe, zezwól na dostęp. Gra używa portu TCP 27610.','Porównajcie wersje moda w rogu menu głównego. Muszą być takie same.','Graj tylko z osobami, którym ufasz: połączenie z grą nie ma hasła ani własnego szyfrowania.'])
S['en'].update(nawk='Campaign',nawm='Multiplayer',frw='Choose a faction to see its camp and army.',woj='Army',boh='Heroes',moc='Powers',kuz='Smithy upgrade',kop='Mine',dem='Every faction can also summon a demon.',
 kah='Campaign: the road across the Colony',kal='You lead an expedition from the exchange place to the Orc City. On the map of the Colony you choose your road among 20 places, and each is a battle with a given enemy, strength and reward.',
 ka=[('Choose your road','Plan a route through camps, mines and Xardas’ Tower. The further you go, the stronger the enemies and the bigger the rewards.'),('Take a bonus','Before a battle you pick one of three bonuses. It lasts for the whole expedition, and bonuses add up.'),('Buy permanent upgrades','Spend the ore you win on your army and base. Upgrades also stay for later expeditions.')],
 kad='You may lose one battle and try again. The second defeat ends the expedition, unless you have “Medics” or “Second chance”. Two people can play the whole campaign: click “Invite a player” and give your friend the address on the screen.',
 muh='Multiplayer with Radmin VPN',mul='Radmin VPN is a free program that joins computers over the internet into one network. Everyone needs the same version of the mod.',
 mu=[('Install Radmin VPN','Every player gets it from <a href="https://www.radmin-vpn.com/">radmin-vpn.com</a> and checks that it is ON. One person, the host, opens the Network menu and picks “Create Network”.'),('Create a network','The host makes up a network name and a password, then shares them with friends.'),('Join the network','Friends pick “Join Network” and type the same name and password.'),('Host a game','In the mod the host clicks Multiplayer and “Host a game”. The host’s address is at the bottom of the screen: send it to your friends.'),('Type the address','Friends click Multiplayer, type the host’s address and click “Join”.'),('Pick factions and start','Everyone picks a faction and a colour, the host also picks the map, mode and teams. Then the host clicks “Start”.')],
 mpr='The address and network name in the pictures are examples.',mfi='Watch it as a video',nieh='Not connecting?',
 nie=['Check that Radmin VPN is ON and that the host’s address is right.','If Windows asks about the firewall for GothicRTS.exe, allow access. The game uses TCP port 27610.','Compare the mod version in the corner of the main menu. It must be the same for everyone.','Only play with people you trust: the game’s connection has no password or encryption of its own.'])
for j in S: S[j]['jw']=dict(pl='Wybór języka',en='Choose a language')[j]; v=S[j]['nav']; v[2:2]=[('campaign',S[j]['nawk']),('multiplayer',S[j]['nawm'])]
MOCP=[[x.strip() for x in t.split(',')] for t in MOC['pl']]
for j in SJ.S: S[j]=dict(SJ.S[j],baza='../'); MOC[j]=[', '.join(tl(x,j) for x in t) for t in MOCP]; KUZ[j]=SJ.KUZ[j]; KOP[j]=SJ.KOP[j]
JEZ=[('en','English'),('de','Deutsch'),('ru','Русский'),('uk','Українська'),('pl','Polski')]
def adres(j): return '' if j=='en' else j+'/'
# id, miniatura, tytul pl, tytul en, ktore jezyki
FILMY=[('1AQwv8ap0Xs','f50',T+'Battle for the Barrier 5.0 - miniatura EN.jpg','Nowości 5.0: Stal i Krew','New in 5.0: Steel and Blood','1:24','pl en'),
 ('etsJP4EvXdA','fmulti',T+'Bitwa o Bariere multi - miniatura EN.jpg','Jak grać na multi przez Radmin VPN','How to play multiplayer with Radmin VPN','1:15','pl en'),
 ('MCSaOEln3p8','f45',T+'Battle for the Barrier 4.5 - miniatura EN.jpg','Nowości 4.5','New in 4.5','1:02','pl en'),
 ('SwIQYGADgIs','f42',T+'Battle for the Barrier 4.2 - miniatura EN.jpg','Nowości 4.2','New in 4.2','1:12','pl en'),
 ('uT4UxxdzKA8','f40pl',T+'Bitwa o Bariere 4.0 - miniatura PL.jpg','Wersja 4.0: Wieża Xardasa','','1:07','pl'),
 ('qXfDaPP7sOo','f40en',T+'Bitwa o Bariere 4.0 - miniatura EN.jpg','',"Version 4.0: Xardas' Tower",'1:07','en'),
 ('LzeWxCCg2ug','f3pl',T+'Bitwa o Bariere - miniatura PL.jpg','Pierwszy trailer','','1:07','pl'),
 ('kdgVMp-IOrI','f3en',T+'Bitwa o Bariere - miniatura EN.jpg','','The first trailer','1:07','en')]
ZRZ=[('baza','moddb/5 obrazkow/1-baza.jpg',0,'Baza Starego Obozu','Old Camp base'),('mury',O+'1-mury1.jpg',0,'Mury z bramą i strzelcami','Walls with a gate and archers'),
 ('superbron',O+'4-wybuch.jpg',0,'Superbroń: wybuch magicznej rudy','Superweapon: a magic ore blast'),('demon','moddb/5 obrazkow/4-demon.jpg',0,'Demon w środku bitwy','A demon in the middle of a battle'),
 ('glazy',O+'2-glazy.jpg',0,'Troll orków ciska głazami','An orc troll hurling boulders'),('walka',O+'3-walka.jpg',0,'Pojedynki jak w Gothicu','Duels in the style of Gothic'),
 ('wieza','wieza.jpg',1,'Walka o Wieżę Xardasa','The fight for Xardas’ Tower'),('bagno','bagno.jpg',1,'Obóz na Bagnie','Swamp Camp'),('orkowie','orkowie.jpg',1,'Kwatera orków','Orc quarters'),
 ('osmiu','osmiu.jpg',1,'Ośmiu graczy, osiem sztandarów','Eight players, eight banners'),('potyczka','moddb/5 obrazkow/5-menu-potyczki.jpg',0,'Ustawienia potyczki','Skirmish setup'),('edytor','edytor.jpg',1,'Edytor map','Map editor')]

CSS='''
:root{color-scheme:dark;--ink:#e9dcc0;--cichy:#b5a68a;--zl:#8a6f3c;--zl2:#d6a94e;--link:#f0c878}
*{box-sizing:border-box;min-width:0}html{scroll-behavior:smooth;scroll-padding-top:76px;cursor:url(img/kur0.png) 1 1,auto}
body{margin:0;background:#0d0b09 url(img/kamien.webp);color:var(--ink);font:18px/1.6 "Palatino Linotype",Palatino,"Book Antiqua","URW Palladio L",Georgia,serif;overflow-x:clip}
a,button,summary{cursor:url(img/kur1.png) 1 1,pointer}a{color:var(--link)}a:hover{color:#fff0cf}a:focus-visible,button:focus-visible,summary:focus-visible{outline:2px solid var(--zl2);outline-offset:4px}
img{max-width:100%;height:auto;display:block}p{margin:0 0 1em;max-width:66ch}
.u{position:absolute;width:1px;height:1px;overflow:hidden;clip-path:inset(50%);white-space:nowrap}
.n{position:relative;font-size:1em}.n i{display:inline-block;height:1em;background:var(--nap) 0 0/var(--nw) auto no-repeat;vertical-align:middle;filter:drop-shadow(0 .04em .05em #000)}
h1,h2,h3,h4{margin:0;font-weight:400}h2{font-size:clamp(38px,4.6vw,58px);line-height:1;text-align:center;display:flex;align-items:center;gap:22px;margin-bottom:34px}h2:before,h2:after{content:"";flex:1 1 20px;height:1px;background:linear-gradient(90deg,#0000,var(--zl))}h2:after{background:linear-gradient(90deg,var(--zl),#0000)}h2 .n{flex:0 1 auto;word-spacing:0}
h3{font-size:36px;line-height:1.05;margin-bottom:12px}
.b{padding:clamp(40px,5vw,72px) max(3vw,12px)}.w{max-width:1260px;margin:auto}
.rama{position:relative;border:26px solid;border-image:url(img/rama.webp) 36 round;background:#0c0a08e0 url(img/kamien.webp);background-clip:padding-box;padding:clamp(22px,3.4vw,48px)}
.czaszka:before{content:"";position:absolute;left:50%;top:-74px;width:200px;height:100px;margin-left:-100px;background:url(img/czaszka.webp) center/contain no-repeat;pointer-events:none}
.obraz{position:relative;background:#0a0806 center/cover}.obraz:before{content:"";position:absolute;inset:0;background:linear-gradient(#0d0b09,#0d0b0966 22%,#0d0b0966 78%,#0d0b09)}.obraz>.w{position:relative}
nav{position:sticky;top:0;z-index:5;background:#0c0a08 url(img/kamien.webp);border-bottom:1px solid var(--zl);box-shadow:0 3px 14px #000c;padding:0 max(3vw,12px)}
nav .w{display:flex;align-items:center;gap:4px 24px}nav a{text-decoration:none;padding:14px 0;white-space:nowrap;font-size:25px;line-height:1;flex:none;filter:brightness(.85)}nav a:hover{filter:brightness(1.15)}
nav .ico{padding:5px 0;filter:none}nav .ico img{width:44px;height:44px;border-radius:50%}nav .sr{display:flex;gap:24px;overflow-x:auto;flex:1;scrollbar-width:none}
.hero{position:relative;height:max(620px,min(calc(100vh - 55px),56.25vw));max-height:1080px;overflow:hidden;background:#090705}
.hero>img{position:absolute;inset:0;width:100%;height:100%;object-fit:cover;object-position:50% 40%}.hero:after{content:"";position:absolute;inset:auto 0 0;height:22%;background:linear-gradient(#0000,#0d0b09)}
.hero h1{position:absolute;z-index:1;top:1.5%;left:0;right:0}.hero h1 img{width:clamp(250px,min(30vw,50vh),560px);margin:auto}
.menu{position:absolute;z-index:1;left:0;right:0;bottom:3.5%;display:grid;justify-items:center;gap:0}.menu a{font-size:clamp(31px,4.5vh,42px);line-height:1;padding:.07em 14px;text-decoration:none;filter:brightness(.95) drop-shadow(0 0 3px #000) drop-shadow(0 0 7px #000)}.menu a:hover,.menu a:focus-visible{filter:brightness(1.25) drop-shadow(0 0 9px #f39a2a)}
.wstep{text-align:center}.wstep p{margin-inline:auto;font-size:21px}.wstep small{display:block;color:var(--cichy);font-size:16px;margin-top:10px}
.p{display:inline-block;border:0 solid;border-width:0 34px;border-image:url(img/przycisk.webp) 0 68 fill/0 34px stretch;min-height:58px;padding:13px 22px;font-size:32px;line-height:1;text-decoration:none;margin:4px;text-align:center}.p.c{border-image-source:url(img/przycisk2.webp)}.p:hover{filter:brightness(1.3)}
.linki{display:flex;flex-wrap:wrap;gap:8px 26px;margin-top:18px}
.film{position:relative;display:block;aspect-ratio:16/9;background:#000;overflow:hidden;border:1px solid var(--zl);box-shadow:0 0 0 4px #0b0907,0 0 0 5px #4b3d22}.film:hover{border-color:var(--zl2)}.film img,.film iframe{width:100%;height:100%;object-fit:cover;border:0;display:block}
.film:after{content:"";position:absolute;left:50%;top:50%;width:0;height:0;margin:-26px 0 0 -16px;border:solid #0000;border-width:26px 0 26px 42px;border-left-color:#ffe6ad;filter:drop-shadow(0 0 3px #000) drop-shadow(0 2px 9px #000)}.film:hover:after{border-left-color:#fff}.film.gra:after{display:none}
.glowny{display:grid;grid-template-columns:minmax(0,2.3fr) minmax(0,1fr);gap:36px;align-items:center;margin-bottom:44px}
.siatka{display:grid;gap:30px 28px;grid-template-columns:repeat(auto-fill,minmax(min(100%,300px),1fr))}.siatka p{margin:14px 0 0}.siatka small,.cz{color:var(--cichy);font-size:16px}
.pole{position:relative;border:1px solid var(--zl);background:#0b0907d9;padding:34px 22px 24px}.pole>h3,.pole>h4{position:absolute;left:18px;top:-20px;background:#0f0c09;border:1px solid var(--zl);padding:5px 14px;font-size:28px;margin:0;line-height:1}.pole p{margin:0}
.fr{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:26px}.fr img{height:250px;width:auto;margin:4px auto 18px;filter:drop-shadow(0 6px 8px #000)}
.fr a{display:block;color:inherit;text-decoration:none}.fr a:hover,.fr a.wyb1{border-color:#ffd782;background:#2a150ee6}.wyb{text-align:center;margin:22px auto}.sr2{text-align:center;margin-inline:auto}
.fra{margin-bottom:22px}.fra[hidden]{display:none}.gr2{display:grid;grid-template-columns:minmax(0,1.45fr) minmax(0,1fr);gap:32px;align-items:start}dl{margin:0}dt{color:var(--link);font-weight:700}dd{margin:0 0 10px}
.tr3{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:28px;margin-top:28px;align-items:start}.tr3 p{margin:0}.tr3 img{margin-bottom:16px}.tr3 h3{font-size:31px}
nav .jez{position:relative;margin:0 0 0 auto;flex:none;border:0;background:none}nav .jez summary{display:block;list-style:none;padding:14px 22px 14px 0;font-size:25px;border:0;background:none;min-height:0;line-height:1;white-space:nowrap;position:relative;filter:brightness(.95)}.jez summary::-webkit-details-marker{display:none}.jez summary:after{content:"";position:absolute;right:2px;top:23px;border:6px solid transparent;border-top-color:var(--zl2);border-bottom:0}.jez[open] summary:after{transform:rotate(180deg)}
.jez>div{position:absolute;right:0;top:100%;min-width:190px;background:#0c0a08 url(img/kamien.webp);border:1px solid var(--zl);box-shadow:0 8px 24px #000}nav .jez a{display:block;padding:13px 18px}nav .jez[open] summary{border:0;background:none}nav .jez summary .n{font-size:1em}.jez a[aria-current]{background:#4a1710}
.pow{display:block;cursor:zoom-in}.kr{list-style:none;padding:0;margin:48px 0 0;display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:48px 24px}.kr h3{font-size:25px;white-space:nowrap}.kr img{border:1px solid #4b3d22;margin-bottom:14px;width:100%}
.gr{display:grid;grid-template-columns:minmax(0,1.5fr) minmax(0,1fr);gap:clamp(20px,4vw,52px);align-items:center;margin-bottom:52px}.gr:nth-of-type(even) .fot{order:2}.gr p{margin:0}
.fot{display:block;border:1px solid var(--zl);box-shadow:0 0 0 4px #0b0907,0 0 0 5px #4b3d22}
.tr{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:44px 24px;margin-top:70px}.tr p{font-size:17px}
.zr{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:22px}.zr a{display:block;text-decoration:none;color:var(--cichy);font-size:16px}.zr img{aspect-ratio:16/9;object-fit:cover;width:100%;margin-bottom:8px;border:1px solid var(--zl)}.zr a:hover{color:var(--ink)}.zr a:hover img{border-color:#ffd782;box-shadow:0 0 0 1px #ffd782}
details{border:1px solid #4b3d22;background:#0b0907d9;margin-bottom:8px}details[open]{border-color:var(--zl2)}[open]>summary{background:#2a150e}summary{display:flex;flex-wrap:wrap;gap:0 18px;align-items:center;padding:10px 20px;list-style:none}summary::-webkit-details-marker{display:none}summary:hover{background:#2a150e}
summary .n{font-size:34px;line-height:1.1}summary .n+.n{font-size:28px;filter:brightness(.85)}summary time{color:var(--cichy);font-size:16px;margin-left:auto}
.zm{padding:18px 24px 22px;max-width:92ch}.zm ul{margin:0 0 16px;padding-left:22px}.zm li{margin:0 0 7px}.zm li::marker,.in li::marker{color:var(--zl2)}.zm h4{margin:16px 0 6px;font-size:20px;font-weight:700}.zm p{max-width:none}code{background:#000a;padding:1px 5px;font-size:.88em;overflow-wrap:anywhere}
.in{display:grid;grid-template-columns:minmax(0,1.6fr) minmax(0,1fr);gap:clamp(28px,5vw,64px)}.in ol,.in ul{margin:0 0 20px;padding-left:26px}.in li{margin-bottom:10px;padding-left:4px}.in .pole p{margin-top:0}
.lic{text-align:center}.lic p{margin-inline:auto}.lic .linki,footer .linki{justify-content:center}
footer{padding:34px max(5vw,16px) 48px;color:var(--cichy);font-size:16px;text-align:center;border-top:1px solid #4b3d22}footer p{margin:14px auto 0}
dialog{border:0;padding:0;background:#090705 url(img/kamien.webp);color:var(--ink);width:100vw;height:100dvh;max-width:none;max-height:none}dialog::backdrop{background:#000d}dialog[open]{display:grid;grid-template-rows:minmax(0,1fr) auto}
dialog img{width:100%;height:100%;object-fit:contain}dialog div{display:flex;align-items:center;gap:8px;padding:8px 12px;border-top:1px solid var(--zl)}dialog p{flex:1;margin:0;text-align:center}dialog button{background:none;color:inherit;font-family:inherit;font-size:26px;min-height:50px;padding:10px 4px}
@media(max-width:900px){.fr,.tr{grid-template-columns:1fr 1fr;row-gap:44px}.glowny,.gr,.in,.gr2,.tr3{grid-template-columns:minmax(0,1fr)}.kr{grid-template-columns:1fr 1fr}.gr:nth-of-type(even) .fot{order:0}.zr{grid-template-columns:1fr 1fr}.gr{gap:18px}}
@media(max-width:560px){body{font-size:17px}nav .jez summary{font-size:20px;padding:16px 18px 16px 0}.kr{grid-template-columns:minmax(0,1fr)}.kr .pole>h3{font-size:23px}h2{font-size:34px;gap:10px}h3{font-size:31px}.b{padding-inline:6px}.rama{border-width:16px;padding:26px 14px}.czaszka:before{width:150px;height:75px;margin-left:-75px;top:-54px}.fr{column-gap:12px}.fr img{height:170px}.fr .pole{padding:32px 12px 18px}.pole>h3,.pole>h4{font-size:22px;left:8px;padding:5px 8px;white-space:nowrap}.fr{margin-inline:-8px}.tr{grid-template-columns:1fr}.zr{gap:14px 10px}summary{padding:10px 12px}summary time{margin-left:0;width:100%}.p{font-size:26px;padding-inline:6px;border-width:0 28px;border-image-width:0 28px}.wstep p{font-size:18px}.zm{padding:14px 12px}dialog button{font-size:21px;border-width:0 14px;border-image-width:0 14px}nav a{font-size:25px}.hero{height:620px}}
@media(prefers-reduced-motion:reduce){html{scroll-behavior:auto}}
'''
JS='''{
for(const a of document.querySelectorAll('.film[data-id]'))a.addEventListener('click',e=>{if(e.ctrlKey||e.metaKey||e.shiftKey||a.classList.contains('gra'))return;e.preventDefault();
 const f=document.createElement('iframe');f.src='https://www.youtube-nocookie.com/embed/'+a.dataset.id+'?autoplay=1&rel=0';f.title=a.getAttribute('aria-label');f.allow='autoplay; encrypted-media; picture-in-picture; fullscreen';f.allowFullscreen=true;f.referrerPolicy='strict-origin-when-cross-origin';
 const d=document.createElement('div');d.className='film gra';d.append(f);a.replaceWith(d);f.focus()});
const F=[...document.querySelectorAll('.fra')],K=[...document.querySelectorAll('.fr a')],wyb=i=>{F.forEach((f,k)=>f.hidden=k!=i);K.forEach((a,k)=>{a.classList.toggle('wyb1',k==i);a.setAttribute('aria-current',k==i)})};
K.forEach((a,i)=>a.addEventListener('click',e=>{e.preventDefault();wyb(i);if(F[i].getBoundingClientRect().top>innerHeight*.6)F[i].scrollIntoView({block:'nearest'})}));wyb(Math.max(0,['#fr0','#fr1','#fr2','#fr3'].indexOf(location.hash)));
const jz=document.querySelector('.jez');document.addEventListener('click',e=>{if(!jz.contains(e.target))jz.open=false});document.addEventListener('keydown',e=>{if(e.key=='Escape'&&jz.open){jz.open=false;jz.querySelector('summary').focus()}});jz.querySelectorAll('a').forEach(a=>a.addEventListener('click',()=>{if(location.hash&&!a.hash)a.href+=location.hash}));
let L=[];const d=document.querySelector('dialog'),im=d.querySelector('img'),p=d.querySelector('p');let n=0;
const pokaz=i=>{n=(i+L.length)%L.length;im.src=L[n].href;im.alt=p.textContent=L[n].title||L[n].textContent.trim()};
for(const g of document.querySelectorAll('#factions,#campaign,#multiplayer,#screens,#versions')){const G=[...g.querySelectorAll('.zr a,.pow')];G.forEach((a,i)=>a.addEventListener('click',e=>{if(e.ctrlKey||e.metaKey||e.shiftKey)return;e.preventDefault();L=G;bp.style.visibility=bn.style.visibility=G.length>1?'':'hidden';pokaz(i);d.showModal()}))}
const [bp,bz,bn]=d.querySelectorAll('button');bp.onclick=()=>pokaz(n-1);bn.onclick=()=>pokaz(n+1);bz.onclick=()=>d.close();
d.addEventListener('keydown',e=>{if(e.key=='ArrowLeft')pokaz(n-1);if(e.key=='ArrowRight')pokaz(n+1)});im.onclick=()=>d.close();
}'''

def strona(j,W,ROZ):
    s=S[j]; b=s['baza']; k=0 if j=='pl' else 1; v=SJ.KOL.get(j); pl=j=='pl'; o='pl' if pl else 'en'; I=b+'img/'; w0=W[0]['tag_name']; nr=w0[1:]
    exe=next(a['browser_download_url'] for a in W[0]['assets'] if 'instalator' in a['name']); akt=None # aktualizator jest w instalatorze
    def img(n,alt,lazy=1,x=''): w,h=ROZ[n]; return f'<img src="{I}{n}.webp" width="{w}" height="{h}" alt="{esc(alt)}"{" loading=lazy" if lazy else ""}{x}>'
    def duzy(n,t,x=''): return f'<a class="pow" href="{I}{n}.webp" title="{esc(t)}">{img(n,t,1,x)}</a>' # powiekszany po kliknieciu
    def film(id,mini,t): return f'<a class="film" data-id="{id}" href="https://youtu.be/{id}" aria-label="{esc(s["graj"]+": "+t)}">{img(mini,"")}</a>'
    f51=F51.get(j) or F51['en']; gl=film(f51,'f51',s['nowy']) if f51 else f'<a class="film" href="{F51MD}" aria-label="{esc(s["graj"]+": "+s["nowy"])}">{img("f51","")}</a>'
    filmy=''.join(f'<div>{film(f[0],f[1],t)}<p>{esc(t)} <small>{f[5]}</small></p></div>' for f in FILMY if o in f[6].split() for t in [f[3+k] if v is None else SJ.FILMY[f[0]][v]])
    zr=''.join('<a href="%s%s.webp">%s%s</a>'%(I,n+('-pl' if w and pl else ''),img(n+('-pl' if w and pl else '')+'-m',t),esc(t)) for n,_,w,p,e in ZRZ for t in [(p,e)[k] if v is None else SJ.ZRZ[n][v]])
    wer=''
    for i,r in enumerate(W):
        t=r['tag_name']; z=zmiany(r['body'],j); assert '<li>' in z,(t,j)
        wer+=f'<details{" open" if i==0 else ""}><summary>{N(t[1:])}{N(NAZWY[t][k] if v is None else SJ.NAZWY[t][v]) if t in NAZWY else ""}<time datetime="{r["published_at"][:10]}">{data(r["published_at"],j)}</time></summary><div class="zm">{z}<a href="{r["html_url"]}">{s["wydanie"]}</a></div></details>'
    fra=''.join(f'<div class="rama fra" id="fr{i}"><h3>{N(s["fr"][i][0])}</h3><div class="gr2">{duzy("obozy%d"%i,s["fr"][i][0]," class=fot")}<dl><dt>{s["woj"]}</dt><dd>{", ".join(esc(tl(x,j)) for x in WOJ[i])}</dd><dt>{s["boh"]}</dt><dd>{", ".join(esc(tl(x,j)) for x in BOH[i])}</dd><dt>{s["moc"]}</dt><dd>{MOC[j][i]}</dd><dt>{s["kuz"]}</dt><dd>{KUZ[j][i]}</dd><dt>{s["kop"]}</dt><dd>{KOP[j][i]}</dd></dl></div></div>' for i in range(4))+f'<p class="wyb">{s["dem"]}</p>'
    ja=URL+adres(j)
    S_=f'''<!DOCTYPE html>
<html lang="{j}"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>{s['szuk']}</title><meta name="description" content="{esc(s['opis'])}">
<link rel="canonical" href="{ja}">{''.join(f'<link rel="alternate" hreflang="{a}" href="{URL+adres(a)}">' for a,_ in JEZ)}<link rel="alternate" hreflang="x-default" href="{URL}">
<meta property="og:type" content="website"><meta property="og:title" content="{s['szuk']}"><meta property="og:description" content="{esc(s['opis'])}"><meta property="og:url" content="{ja}"><meta property="og:image" content="{URL}img/udostepnij.jpg"><meta name="twitter:card" content="summary_large_image">
<link rel="icon" href="{I}ikona.png"><link rel="stylesheet" href="{b}styl.css"><style>:root{{--nw:%%NW%%em}}</style></head><body>
<nav><div class="w"><a class="ico" href="#top" aria-label="{s['tytul']}"><img src="{I}ikona.png" alt="" width="44" height="44"></a><div class="sr">{''.join(f'<a href="#{a}">{N(n)}</a>' for a,n in s['nav'])}</div><details class="jez"><summary aria-label="{s['jw']}: {dict(JEZ)[j]}">{N(dict(JEZ)[j])}</summary><div>{''.join(f'<a href="{b+adres(a) or "./"}" hreflang="{a}" lang="{a}"{" aria-current=page" if a==j else ""}>{N(t)}</a>' for a,t in JEZ)}</div></details></div></nav>
<main id="top"><header class="hero">{img('hero','',0,' fetchpriority=high')}<h1>{img('tytul-'+j,s['tytul']+' – '+s['pod'],0)}</h1><div class="menu"><a href="{exe}">{N(s['pobierz']%nr)}</a>{''.join(f'<a href="{u}">{N(t)}</a>' for u,t in (('#films',s['zobacz']),('#versions',s['conowego']),('#screens',s['zrh']),(MD,'ModDB'),(YT,'YouTube'),(G,'GitHub')))}</div></header>
<section class="b" style="padding-top:84px"><div class="w rama czaszka wstep" style="max-width:940px"><p>{s['lead']}</p><a class="p c" href="{exe}">{N(s['pobierz']%nr)}</a><small>{s['pobierz2']}</small></div></section>
<section class="b" id="films"><div class="w"><h2>{N(s['filmyh'])}</h2><div class="glowny">{gl}<div><h3>{N(s['nowy'])}</h3><p>{s['nowyd']}</p><p class="cz">{s['nayt'] if f51 else s['namd']}, 1:55</p></div></div><div class="siatka">{filmy}</div><p class="cz" style="margin-top:28px">{s['ytinfo']} <a href="{YT}">{s['kanal']}</a></p></div></section>
<section class="b obraz" id="factions" style="background-image:url({I}bitwa.webp)"><div class="w"><h2 style="margin-bottom:56px">{N(s['frh'])}</h2><div class="fr">{''.join(f'<a class="pole" href="#fr{i}"><h3>{N(n)}</h3>{img("flaga%d"%i,"")}<p>{t}</p></a>' for i,(n,t) in enumerate(s['fr']))}</div><p class="wyb">{s['frw']}</p>{fra}</div></section>
<section class="b"><div class="w"><h2>{N(s['grh'])}</h2>{''.join(f'<div class="gr">{img(n,h,1," class=fot")}<div><h3>{N(h)}</h3><p>{t}</p></div></div>' for n,h,t in s['gr'])}<h2 style="margin-top:70px">{N(s['trh'])}</h2><div class="tr" style="margin-top:56px">{''.join(f'<div class="pole"><h3>{N(h)}</h3><p>{t}</p></div>' for h,t in s['tr'])}</div></div></section>
<section class="b obraz" id="campaign" style="background-image:url({I}hero.webp)"><div class="w rama czaszka"><h2>{N(s['kah'])}</h2><p class="sr2">{s['kal']}</p>{duzy('kamp1-'+j,s['ka'][0][0],' class=fot')}<div class="tr3"><div><h3>{N(s['ka'][0][0])}</h3><p>{s['ka'][0][1]}</p></div>{''.join(f'<div>{duzy("kamp%d-%s"%(o,j),s["ka"][i][0]," class=fot")}<h3>{N(s["ka"][i][0])}</h3><p>{s["ka"][i][1]}</p></div>' for i,o in((1,3),(2,2)))}</div><p class="sr2" style="margin:26px auto 0">{s['kad']}</p></div></section>
<section class="b" id="multiplayer"><div class="w"><h2>{N(s['muh'])}</h2><p class="sr2">{s['mul']}</p><ol class="kr">{''.join(f'<li class="pole"><h3>{N(str(i+1)+". "+h)}</h3>{duzy("siec%d-%s"%(i,j),h)}<p>{t}</p></li>' for i,(h,t) in enumerate(s['mu']))}</ol><p class="cz" style="text-align:center;margin:16px auto 46px">{s['mpr']}</p><div class="in"><div><h3>{N(s['mfi'])}</h3>{film('etsJP4EvXdA','fmulti',s['mfi'])}</div><div><h3>{N(s['nieh'])}</h3><ul>{''.join(f'<li>{x}</li>' for x in s['nie'])}</ul></div></div></div></section>
<section class="b" id="screens"><div class="w rama"><h2>{N(s['zrh'])}</h2><div class="zr">{zr}</div></div></section>
<section class="b" id="versions"><div class="w"><h2>{N(s['weh'])}</h2><p style="text-align:center;margin-inline:auto">{s['wei']}</p>{duzy('zmiany-pl' if pl else 'zmiany',s['zmg'],' class=fot style="margin-bottom:44px"')}{wer}</div></section>
<section class="b obraz" id="install" style="background-image:url({I}hero.webp)"><div class="w rama czaszka"><h2>{N(s['insh'])}</h2><div class="in"><div><ol>{''.join(f'<li>{x}</li>' for x in s['ins'])}</ol><a class="p c" style="margin-left:0" href="{exe}">{N(s['pobierz']%nr)}</a><div class="linki">{f'<a href="{akt}">'+s['akt']+'</a>' if akt else ''}<a href="{s['insl']}">{s['insn']}</a><a href="{s['podrl']}">{s['podr']}</a></div></div><div class="pole" style="align-self:start;margin-top:20px"><h3>{N(s['poth'])}</h3><ul>{''.join(f'<li>{x}</li>' for x in s['pot'])}</ul><p>{s['usun']}</p></div></div></div></section>
<section class="b lic" id="licence"><div class="w"><h2>{N(s['lih'])}</h2><p>{s['lit']}</p><p>{s['lin']}</p><a class="p" href="{G}">{N(s['kod'])}</a><div class="linki"><a href="{G}/blob/main/LICENSE">{s['lic']}</a><a href="{s['budl']}">{s['bud']}</a><a href="{G}/issues">{s['blad']}</a></div></div></section>
</main><footer><div class="w"><div class="linki"><a href="{MD}">{s['md']}</a><a href="{YT}">{s['ytn']}</a><a href="{G}">{s['gh']}</a></div><p>{s['stopka']}</p><p>© 2026 ZolaGorgon97</p></div></footer>
<dialog aria-label="{s['zrh']}"><img alt=""><div><button class="p">{N(s['pop'])}</button><p></p><button class="p">{N(s['zamk'])}</button><button class="p">{N(s['nas'])}</button></div></dialog>
<script src="{b}strona.js"></script></body></html>
'''
    h,nw=wstaw(S_,j); return h.replace('%%NW%%',nw)

if __name__=='__main__':
    os.makedirs(D+'img',exist_ok=True); [os.makedirs(D+j,exist_ok=True) for j in S if j!='en']; ROZ={}
    W=json.loads(subprocess.run(['gh','api','repos/ZolaGorgon97/Gothic-1-Bitwa-o-Bariere/releases?per_page=100'],capture_output=True,check=True).stdout.decode('utf-8'))
    W=[r for r in W if not r['draft']]; W.sort(key=lambda r:r['published_at'],reverse=True)
    ROZ['hero']=obraz('out/tlo_menu.png','hero',1920,84); obraz('out/tlo_ladowanie.png','bitwa',1920,76); ozdoby(); tytuly(ROZ); ROZ['f51']=obraz('moddb/miniatura.jpg','f51',1080)
    for n,e in(('zmiany','en'),('zmiany-pl','pl')): ROZ[n]=obraz(f'grafika/zmiany-5.0-5.6-{e}.jpg',n,1920)
    for f in FILMY: ROZ[f[1]]=obraz(f[2],f[1],640)
    for n,p,v,_,_ in ZRZ:
        for dop,q in ([('',Z+p),('-pl',Z+'pl/'+p)] if v else [('',p)]): ROZ[n+dop]=obraz(q,n+dop); ROZ[n+dop+'-m']=obraz(q,n+dop+'-m',640)
    A='trailer/strona/'
    for j in S:
        for i in(1,2,3):
            m=Image.open(A+f'kw{j}_{i}.png').convert('RGB'); ROZ[f'kamp{i}-{j}']=obraz(m.crop(((150,20,1770,1060),(270,0,1650,1040),(270,0,1650,1040))[i-1]) if i<3 else m.crop((290,150,1630,1000)),f'kamp{i}-{j}',1600 if i==1 else 1100)
        for i,(n,c) in enumerate((('rm_3',(320,110,1600,830)),('ru_5.5',(320,110,1600,830)),('rd_5',(320,110,1600,830)),('zaloz_6.3',(120,0,1800,1080)),('dolacz_9.5',(320,180,1600,900)),('zaloz_19',(120,0,1800,1080)))):
            ROZ[f'siec{i}-{j}']=obraz(Image.open(A+f'p_{n}_{j if i>2 or j=="pl" else "en"}.png').convert('RGB').crop(c),f'siec{i}-{j}',900)
    for f in range(4): ROZ[f'obozy{f}']=obraz(A+f'f{f}_5.png',f'obozy{f}')
    for f in range(4):
        m=baner.plotno(f); m=m.crop(m.getchannel('A').getbbox()); m.save(D+'img/flaga%d.webp'%f,quality=88,method=6); ROZ['flaga%d'%f]=m.size
    shutil.copy('moddb/ikona.png',D+'img/ikona.png'); Image.open('moddb/miniatura.jpg').convert('RGB').resize((1200,675),Image.LANCZOS).crop((0,0,1200,630)).save(D+'img/udostepnij.jpg',quality=85)
    open(D+'styl.css','w',encoding='utf-8',newline='\n').write(CSS.lstrip()+''.join(f':root:lang({j}){{--nap:url(img/napisy-{j}.webp)}}\n' for j in S)); open(D+'strona.js','w',encoding='utf-8',newline='\n').write(JS); open(D+'.nojekyll','w').close()
    for j in S: open(D+adres(j)+'index.html','w',encoding='utf-8',newline='\n').write(strona(j,W,ROZ))
    # znacznik wersji w adresach plikow, zeby po wydaniu nikt nie widzial starych napisow z pamieci przegladarki
    def wersje(p,wz):
        import re,hashlib
        t=open(p,encoding='utf-8').read(); k=os.path.dirname(p)
        t=re.sub(wz,lambda m:m[0]+'?v='+hashlib.md5(open(os.path.join(k,m[0]),'rb').read()).hexdigest()[:8],t); open(p,'w',encoding='utf-8',newline='\n').write(t)
    OBR=r'(?<=["(])((?:\.\./)?img/[\w-]+\.(?:webp|png|jpg))(?=[")])'
    wersje(D+'styl.css',OBR)
    for j in S: wersje(D+adres(j)+'index.html',OBR+r'|(?<=")((?:\.\./)?(?:styl\.css|strona\.js))(?=")')
    open(D+'sitemap.xml','w',encoding='utf-8',newline='\n').write('<?xml version="1.0" encoding="UTF-8"?>\n<urlset xmlns="http://www.sitemaps.org/schemas/sitemap/0.9">\n'+''.join(f'<url><loc>{URL+adres(j)}</loc></url>\n' for j in S)+'</urlset>\n') # mapa strony dla wyszukiwarek
    for r in W: print(r['tag_name'],[zmiany(r['body'],j).count('<li>') for j in('en','pl')],end='  ')
    if SJ.BRAK: print('\nBEZ TLUMACZENIA:',*SJ.BRAK,sep='\n  ')
    print('\nrazem KB',sum(os.path.getsize(os.path.join(a,f)) for a,_,c in os.walk(D) for f in c)//1024,ROZ['flaga0'])
