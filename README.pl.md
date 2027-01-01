# Gothic 1: Bitwa o Barierę

[English](README.md) · **Polski** · Instrukcja instalacji: [Deutsch](INSTALL.de.md) · [Русский](INSTALL.ru.md) · [Українська](INSTALL.uk.md)

Nieoficjalny, fanowski mod, który zamienia Gothica 1 w strategię czasu rzeczywistego. Zbierasz magiczną
rudę, budujesz bazę, prowadzisz oddziały z dowódcami i bohaterami, a na końcu burzysz twierdze wrogów.
Grasz sam albo ze znajomymi, od 2 do 8 graczy, na dziewięciu mapach otoczonych Barierą.

**Aktualna wersja: 5.6 „Aż runą mury”** · [co nowego](../../releases/tag/v5.6) · **[Strona internetowa moda](https://zolagorgon97.github.io/Gothic-1-Bitwa-o-Bariere/pl/)** · **[Strona moda na ModDB](https://www.moddb.com/mods/gothic-battle-for-the-barrier-bitwa-o-barier)**

![Bitwa Starego Obozu z orkami przy posterunku](zrzuty/pl/bitwa.jpg)

[![Najważniejsze zmiany od wersji 5.0 do 5.6](zrzuty/pl/zmiany-5.0-5.6.jpg)](../../releases)

**[Zobacz na YouTube, co nowego w wersji 5.0](https://youtu.be/1AQwv8ap0Xs)** (84 sekundy, po angielsku)

[![Nowości wersji 5.0](zrzuty/film50.jpg)](https://youtu.be/1AQwv8ap0Xs)

**[Jak grać na multi przez Radmin VPN](https://youtu.be/etsJP4EvXdA)** (poradnik wideo, 75 sekund, po angielsku)

Starsze filmy: [wersja 4.5](https://youtu.be/MCSaOEln3p8) (62 sekundy, po angielsku) · [wersja 4.2](https://youtu.be/SwIQYGADgIs) (72 sekundy, po angielsku) · [wersja 4.0](https://youtu.be/uT4UxxdzKA8) (67 sekund)

**[Instalacja](#instalacja)** · **[Instrukcja gry](INSTRUKCJA.md)** · **[Lista zmian](../../releases)**

> W repozytorium i w instalatorze **nie ma plików gry**. Modele, tekstury, nagrania i muzykę mod bierze z Twojej
> własnej kopii Gothica.

## Instalacja

**Co jest potrzebne:** Windows i Gothic 1 ze Steama (wersja 1.08k_mod). Przy innej wersji mod pokaże komunikat
i się nie uruchomi, a sama gra zostanie bez zmian. Innych wydań i wersji językowych nikt jeszcze nie testował.

1. Pobierz **[Bitwa-o-Bariere-5.6-instalator.exe](../../releases/download/v5.6/Bitwa-o-Bariere-5.6-instalator.exe)** (39 MB).
2. Uruchom go. Plik nie ma płatnego podpisu cyfrowego, więc Windows może ostrzec przed nieznanym wydawcą. Wybierz wtedy „Więcej informacji” i „Uruchom mimo to”.
3. Sprawdź folder Gothica 1. Instalator sam znajduje wersję ze Steama, a w oknie możesz wybrać język.
4. Kliknij **Zainstaluj** i poczekaj. Mod powstaje z plików Twojej własnej gry, co trwa od jednej do kilku minut.
5. Uruchom grę skrótem **Bitwa o Bariere** na pulpicie.

**Aktualizacja:** mod (od wersji 4.1) dodaje na pulpicie skrót **Bitwa o Bariere - aktualizacja**. Sprawdza on na GitHubie, czy jest
nowsza wersja, i instaluje ją, gdy się zgodzisz. Instalator po otwarciu sprawdza to samo. Jeśli masz wersję 4.0
lub starszą, uruchom na niej nowy instalator.

Okno instalatora i gra same wybierają język Windows. Żeby usunąć moda, uruchom ponownie instalator i kliknij **Usuń mod**. Zwykły Gothic i jego zapisy zostają bez zmian.

**Dlaczego to trwa?** W instalatorze nie ma plików Gothica, bo nie wolno ich rozpowszechniać. Poza dwoma gotowymi
obrazami scen (tłem menu i ekranem ładowania) modele, tekstury i czcionkę bierze on z Twojej własnej gry i składa
z nich moda na Twoim komputerze. Potrzebuje do tego 1,5 GB
wolnego miejsca na dysku systemowym, tylko na czas instalacji. Zwykłego Gothica uruchom wcześniej choć raz.

„Code → Download ZIP” i „Source code (zip)” przy wydaniach to **sam kod: nie da się z niego zainstalować moda**.
Dla znających Pythona jest osobny [opis budowania](BUDOWANIE.md).

## Frakcje

| Frakcja | Styl gry | Ulepszenie twierdzy |
|---|---|---|
| **Stary Obóz** | Silna gospodarka | Dostawy rudy i drewna od króla, szybsze szkolenie |
| **Nowy Obóz** | Mocne ciosy, mało zdrowia | Większe obrażenia całego wojska |
| **Obóz na Bagnie** | Największe oddziały | Odnawialna bariera wojowników |
| **Orkowie** | Mało wojowników, za to bardzo silnych | Sześciu dodatkowych kopaczy |

## Co jest w modzie

- **Pięć języków napisów:** polski, angielski, niemiecki, rosyjski i ukraiński. Tłumaczenia można poprawić w pliku
  [jezyki.txt](jezyki.txt)
- **Kampania roguelike:** wyprawa przez Kolonię od placu wymiany do Miasta Orków, z wyborem drogi, bonusami przed każdą
  walką i stałymi ulepszeniami za rudę, samemu albo we dwóch ([jak to działa](INSTRUKCJA.md#kampania))
- **Zapisy, powtórki i samouczek:** także zapisy meczów multiplayer oraz powtórki w tempie do 8x
- **Walka wręcz jak w Gothicu:** wojownicy krążą, cofają się, odskakują i biją seriami, a ich wyszkolenie rośnie z awansami
- **Mury obronne:** ulepszenie twierdzy z bramami, basztami i strzelcami. Stary Obóz ma palisadę, Nowy Obóz kamień. Orkowie zamiast murów mają 8 wojowników na straży
- **Ulepszane kopalnie i chaty leśniczego:** większe skrzynie na rudę i drewno, dodatkowi kopacze, lepsze kilofy i szkółka leśna, a do tego darmowa cecha kopalni każdej frakcji
- **Kuźnia:** lepsza broń i pancerze dla całego wojska oraz jedno ulepszenie tylko dla danej frakcji
- **Moce frakcji:** każdy obóz ma własne, na przykład Ostrzał z zamku, Burzę piorunów, Pirokinezę albo Zew przodków
- **Doświadczenie:** bohaterowie dochodzą do 10. poziomu i mają po dwie zdolności, a oddziały do 5. poziomu
- **Dwa rodzaje robotników:** kopacze wydobywają rudę, a leśnicy sadzą i ścinają drzewa
- **Budowa bazy:** domy, kopalnie, koszary, wieże magów, chaty leśniczego i wieże strażnicze, także wokół baz sojuszników i w miejscu drzew
- **Multiplayer:** od 2 do 8 osób po adresie IP, z własnym nickiem i powrotem po zerwanym połączeniu, a wolne miejsca zajmuje komputer ([jak grać razem](INSTRUKCJA.md#gra-ze-znajomymi-multiplayer))
- **Trzy tryby gry:** zniszcz wroga, utrzymaj Wieżę Xardasa przez 8 minut albo przetrwaj 16 fal stworów, sam lub razem ze znajomymi
- **Zadania na mapie (Tab):** konwój z rudą, wielki troll, królowa pełzaczy i wielki cieniostwór
- **Własne skróty klawiszowe** w Opcjach
- **Sojusze i 14 kolorów graczy:** ustawiasz je przed meczem
- **Oddziały w szyku:** ustawiasz je myszą, a każdy prowadzi dowódca ze sztandarem w kolorze gracza
- **Walka wręcz jak w Gothicu:** serie dwóch lub trzech ciosów, bloki, ciosy z boku i w plecy, oddziały spychające się nawzajem
- **Jednostki, które się kontrują:** łucznicy biją magnatów, bestie magów, a komputer dobiera armię pod wojsko, które zobaczył
- **Obrona bazy:** wokół domów mieszkają wojownicy, koszar i wież magów pilnuje straż, a na wieżach stoją strażnicy i może stanąć mag
- **Bohaterowie:** ich aury wzmacniają wojsko w pobliżu i się sumują
- **Przywódcy frakcji i machiny wojenne:** Gomez, Saturas i Lee, Y'Berion, Śniący, katapulty i trolle
- **Moce:** przyzwanie demona i moce własne każdej frakcji
- **Superbroń:** Kopiec rudy co 4 minuty daje wielki wybuch magicznej rudy. Komputer też jej używa
- **Krainy na mapach:** orkowe, bagienne, leśne, cmentarne i obozowe, z osadami za palisadą: pokonaj załogę i wybierz nagrodę
- **Posterunki:** przejmujesz flagi, budujesz wokół nich i zamieniasz je w kolejne twierdze
- **Żywy świat:** mgła wojny, rzeki z mostami, dzikie stwory, których legowiska niszczysz dla rudy, i harpie na niebie
- **Edytor map:** rysujesz własną mapę i grasz na niej ([jak to działa](INSTRUKCJA.md#edytor-map)). Jest w instalatorze, a w grze sieciowej mapa sama wysyła się do pozostałych graczy
- **Dynamiczna muzyka:** każda frakcja ma własne utwory z Twojego Gothica, muzykę bitewną i sygnał na początku walki
- **Muzyka z internetu:** film z YouTube gra w małym odtwarzaczu obok minimapy, a plik mp3 albo radio w tle
- **Okno albo pełny ekran:** do wyboru w Opcjach, razem z rozdzielczością
- **Po meczu:** wykresy armii, surowców, zabitych i budynków, a po wygranej możesz grać dalej

## Zrzuty ekranu

| | |
|---|---|
| ![Wieża Xardasa](zrzuty/pl/wieza.jpg) | ![Lobby multiplayera](zrzuty/pl/lobby.jpg) |
| Władca Wieży: walka o Wieżę Xardasa | Lobby dla 8 graczy |
| ![Ośmiu graczy](zrzuty/pl/osmiu.jpg) | ![Kopiec rudy i aura bohatera](zrzuty/kopiec.jpg) |
| Ośmiu dowódców, każdy ze sztandarem w swoim kolorze | Kopiec rudy i aura bohatera |
| ![Baza Starego Obozu](zrzuty/pl/stary-oboz.jpg) | ![Kwatera orków z wieżami](zrzuty/pl/orkowie.jpg) |
| Baza i wojsko Starego Obozu przy Barierze | Kwatera orków z wieżami strażniczymi |
| ![Świątynia Obozu na Bagnie](zrzuty/pl/bagno.jpg) | ![Przejmowanie posterunku](zrzuty/pl/posterunek.jpg) |
| Obóz na Bagnie i jego duże oddziały | Przejmowanie posterunku |
| ![Superbroń tuż przed wybuchem](zrzuty/wybuch.jpg) | ![Wykres po meczu](zrzuty/pl/wykres.jpg) |
| Superbroń tuż przed wybuchem | Wykresy po meczu |

![Edytor map](zrzuty/pl/edytor.jpg)

Edytor map

Napisy na zrzutach z superbronią są po angielsku.

## Wykorzystanie AI

Mod powstał z pomocą AI. Claude, asystent AI firmy Anthropic, pomagał pisać kod, teksty i tłumaczenia, a pracami
kierował ZolaGorgon97. Modele, tekstury, dźwięki i muzyka z Gothica są oryginalne i pochodzą z Twojej kopii gry.

## Licencja i prawa

Kod moda i skrypty są dostępne na licencji [MIT](LICENSE). Licencja nie obejmuje Gothica: jego nazwy,
postaci, modeli, tekstur, nagrań i muzyki, zrzutów ekranu z gry ani paczek zbudowanych z jej plików.
Gothic jest własnością jego twórców i wydawcy. Mod nie jest z nimi powiązany.
