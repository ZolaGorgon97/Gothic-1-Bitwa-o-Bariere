# Gothic 1: Bitwa o Barierę

[English](README.md) · **Polski** · Instrukcja instalacji: [Deutsch](INSTALL.de.md) · [Русский](INSTALL.ru.md) · [Українська](INSTALL.uk.md)

Nieoficjalny, fanowski mod, który zamienia Gothica 1 w strategię czasu rzeczywistego. Zbierasz magiczną
rudę, budujesz bazę, prowadzisz oddziały z dowódcami i bohaterami, a na końcu burzysz twierdze wrogów.
Grasz Ty przeciwko komputerowi, na jednej z pięciu map otoczonych Barierą.

![Bitwa Starego Obozu z orkami przy posterunku](zrzuty/pl/bitwa.jpg)

**[Obejrzyj trailer na YouTube](https://youtu.be/kdgVMp-IOrI)** (67 sekund, po angielsku). Polską wersję możesz [pobrać](../../releases/download/v3.7.1/Bitwa-o-Bariere-trailer-PL.mp4) (61 MB).

[![Trailer: bitwa, menu i edytor map](zrzuty/pl/trailer.jpg)](https://youtu.be/kdgVMp-IOrI)

Pokazany w nim edytor map działa tylko wtedy, gdy [budujesz moda z kodu](BUDOWANIE.md). W instalatorze go nie ma.

**[Instalacja](#instalacja)** · **[Instrukcja gry](INSTRUKCJA.md)** · **[Lista zmian](../../releases)**

> W repozytorium i w instalatorze **nie ma plików gry**. Modele, tekstury, nagrania i muzykę mod bierze z Twojej
> własnej kopii Gothica.

## Instalacja

**Co jest potrzebne:** Windows i Gothic 1 ze Steama (wersja 1.08k_mod). Przy innej wersji mod pokaże komunikat
i się nie uruchomi, a sama gra zostanie bez zmian. Innych wydań i wersji językowych nikt jeszcze nie testował.

1. Pobierz **[Bitwa-o-Bariere-3.7.1-instalator.zip](../../releases/download/v3.7.1/Bitwa-o-Bariere-3.7.1-instalator.zip)** (32 MB).
2. Wypakuj cały zip: prawy przycisk na pliku, „Wyodrębnij wszystkie...”.
3. Kliknij dwa razy **`Instaluj lub usun mod.bat`**, wpisz **1** i naciśnij Enter.
4. Poczekaj kilka minut. Instalator sam znajdzie Gothica, złoży moda i zrobi skrót na pulpicie.
5. Uruchom grę skrótem **Bitwa o Bariere**.

Okno instalatora i gra same wybierają język Windows. Żeby usunąć moda, uruchom ten sam plik i wpisz **2**. Zwykły Gothic i jego zapisy zostają bez zmian.

**Dlaczego to trwa?** W instalatorze nie ma plików Gothica, bo nie wolno ich rozpowszechniać. Modele, tekstury
i czcionkę bierze on z Twojej własnej gry i składa z nich moda na Twoim komputerze. Potrzebuje do tego 1,5 GB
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
- **Dwa rodzaje robotników:** kopacze wydobywają rudę, a leśnicy sadzą i ścinają drzewa
- **Budowa bazy:** domy, kopalnie, koszary, wieże magów, chaty leśniczego i wieże strażnicze
- **Oddziały w szyku:** każdy prowadzi dowódca z banerem frakcji
- **Bohaterowie:** ich aury wzmacniają wojsko w pobliżu i się sumują
- **Moce:** deszcz ognia, przyzwanie demona, armia nieumarłych i moce własne każdej frakcji
- **Superbroń:** Kopiec rudy co 4 minuty daje wielki wybuch magicznej rudy. Komputer też jej używa
- **Posterunki:** przejmujesz flagi, budujesz wokół nich i zamieniasz je w kolejne twierdze
- **Żywy świat:** mgła wojny, rzeki z mostami, jaskinie z wilkami i dzikie stwory
- **Edytor map:** rysujesz własną mapę i grasz na niej ([jak to działa](INSTRUKCJA.md#edytor-map))
- **Muzyka z internetu:** film z YouTube gra w małym odtwarzaczu obok minimapy, a plik mp3 albo radio w tle
- **Okno albo pełny ekran:** do wyboru w Opcjach, razem z rozdzielczością
- **Po meczu:** wykresy armii, surowców, zabitych i budynków, a po wygranej możesz grać dalej

## Zrzuty ekranu

| | |
|---|---|
| ![Baza Starego Obozu](zrzuty/pl/stary-oboz.jpg) | ![Kwatera orków z wieżami](zrzuty/pl/orkowie.jpg) |
| Baza i wojsko Starego Obozu przy Barierze | Kwatera orków z wieżami strażniczymi |
| ![Świątynia Obozu na Bagnie](zrzuty/pl/bagno.jpg) | ![Przejmowanie posterunku](zrzuty/pl/posterunek.jpg) |
| Obóz na Bagnie i jego duże oddziały | Przejmowanie posterunku |
| ![Kopiec rudy i aura bohatera](zrzuty/kopiec.jpg) | ![Superbroń tuż przed wybuchem](zrzuty/wybuch.jpg) |
| Kopiec rudy i aura bohatera | Superbroń tuż przed wybuchem |
| ![Wykres po meczu](zrzuty/pl/wykres.jpg) | ![Edytor map](zrzuty/pl/edytor.jpg) |
| Wykresy po meczu | Edytor map |

Napisy na zrzutach z superbronią są po angielsku.

## Licencja i prawa

Kod moda i skrypty są dostępne na licencji [MIT](LICENSE). Licencja nie obejmuje Gothica: jego nazwy,
postaci, modeli, tekstur, nagrań i muzyki, zrzutów ekranu z gry ani paczek zbudowanych z jej plików.
Gothic jest własnością jego twórców i wydawcy. Mod nie jest z nimi powiązany.
