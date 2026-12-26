# Gothic 1: Bitwa o Barierę

Nieoficjalny, fanowski mod, który zamienia Gothica 1 w strategię czasu rzeczywistego. Zbierasz magiczną
rudę, budujesz bazę, prowadzisz oddziały z dowódcami i bohaterami, a na końcu burzysz twierdze wrogów.
Grasz Ty przeciwko komputerowi, na jednej z pięciu map otoczonych Barierą.

![Bitwa Starego Obozu z orkami przy posterunku](zrzuty/bitwa.jpg)

**[Instrukcja gry](INSTRUKCJA.md)** · **[Wydania i lista zmian](../../releases)** · **[Budowanie moda](#budowanie)**

> To repozytorium zawiera kod, skrypty budujące i zrzuty ekranu. **Nie ma tu gotowego moda do pobrania ani
> plików gry.** Modele, tekstury, nagrania i muzykę skrypty biorą z Twojej własnej kopii Gothica.

## Frakcje

| Frakcja | Styl gry | Ulepszenie twierdzy |
|---|---|---|
| **Stary Obóz** | Silna gospodarka | Dostawy rudy i drewna od króla, szybsze szkolenie |
| **Nowy Obóz** | Mocne ciosy, mało zdrowia | Większe obrażenia całego wojska |
| **Obóz na Bagnie** | Największe oddziały | Odnawialna bariera wojowników |
| **Orkowie** | Mało wojowników, za to bardzo silnych | Sześciu dodatkowych kopaczy |

## Co jest w modzie

- **Dwa rodzaje robotników:** kopacze wydobywają rudę, a leśnicy sadzą i ścinają drzewa
- **Budowa bazy:** domy, kopalnie, koszary, wieże magów, chaty leśniczego i wieże strażnicze
- **Oddziały w szyku:** każdy prowadzi dowódca z banerem frakcji
- **Bohaterowie:** ich aury wzmacniają wojsko w pobliżu i się sumują
- **Moce:** deszcz ognia, przyzwanie demona, armia nieumarłych i moce własne każdej frakcji
- **Posterunki:** przejmujesz flagi, budujesz wokół nich i zamieniasz je w kolejne twierdze
- **Żywy świat:** mgła wojny, rzeki z mostami, jaskinie z wilkami i dzikie stwory
- **Po meczu:** wykresy armii, surowców, zabitych i budynków, a po wygranej możesz grać dalej

## Zrzuty ekranu

| | |
|---|---|
| ![Baza Starego Obozu](zrzuty/stary-oboz.jpg) | ![Kwatera orków z wieżami](zrzuty/orkowie.jpg) |
| Baza i wojsko Starego Obozu przy Barierze | Kwatera orków z wieżami strażniczymi |
| ![Świątynia Obozu na Bagnie](zrzuty/bagno.jpg) | ![Przejmowanie posterunku](zrzuty/posterunek.jpg) |
| Obóz na Bagnie i jego duże oddziały | Przejmowanie posterunku |
| ![Wykres po meczu](zrzuty/wykres.jpg) | |
| Wykresy po meczu | |

## Wymagania

- Windows i Gothic 1 (Steam, wersja 1.08k_mod)
- Python 3.12 z pakietami `zenkit`, `numpy` i `Pillow`
- bash, np. z Git for Windows
- kompilator zig 0.17.1 oraz nagłówki `gothic-api` i `union-api` z gitlab.com/union-framework

## Budowanie

Ścieżki do gry, narzędzi i folderu moda są wpisane w skryptach (`D:/Steam/...`, `E:/Claude/...`).
Najpierw zmień je na swoje, a potem uruchom kolejno:

1. **Świat i mapy:** `python wyt.py`, `python mapa.py`, `python swiat.py`
2. **Budynki, ziemia i banery:** `python bud.py`, `python teren.py`, `python zbiorka.py`, `python baner.py`
3. **Ikony i czcionka:** `python ikony.py`, `python ikonbud.py`, `python ikonpost.py`, `python czcionka.py`
4. **Wtyczka:** `bash build.sh`
5. **Archiwum i instalacja:** `python pack.py`, `python install.py`
6. **Paczka z instalatorem (opcjonalnie):** `python paczka.py`

`python install.py usun` cofa instalację. Plik `Instaluj lub usun mod.bat` działa tylko obok folderu
`pliki` z paczki zbudowanej w kroku 6. Zbudowanej paczki nie rozpowszechniaj, bo zawiera elementy gry.

`bash simtest.sh` rozgrywa 30 meczów kontrolnych bez uruchamiania gry.

## Licencja i prawa

Kod moda i skrypty są dostępne na licencji [MIT](LICENSE). Licencja nie obejmuje Gothica: jego nazwy,
postaci, modeli, tekstur, nagrań i muzyki, zrzutów ekranu z gry ani paczek zbudowanych z jej plików.
Gothic jest własnością jego twórców i wydawcy. Mod nie jest z nimi powiązany.
