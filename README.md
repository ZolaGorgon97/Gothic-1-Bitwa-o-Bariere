# Gothic 1: Bitwa o Barierę

Nieoficjalny, fanowski mod, który zamienia Gothica 1 w strategię czasu rzeczywistego. Zbierasz magiczną
rudę, budujesz bazę, prowadzisz oddziały z dowódcami i bohaterami, a na końcu burzysz twierdze wrogów.
Grasz Ty przeciwko komputerowi, na jednej z pięciu map otoczonych Barierą.

![Bitwa Starego Obozu z orkami przy posterunku](zrzuty/bitwa.jpg)

**[Instalacja](#instalacja)** · **[Instrukcja gry](INSTRUKCJA.md)** · **[Lista zmian](../../releases)**

> To repozytorium zawiera kod, skrypty budujące i zrzuty ekranu. **Nie ma tu gotowego moda do pobrania ani
> plików gry.** Modele, tekstury, nagrania i muzykę skrypty biorą z Twojej własnej kopii Gothica.

## Instalacja

**Co jest potrzebne:** Windows i Gothic 1 ze Steama (wersja 1.08k_mod). Przy innej wersji mod pokaże komunikat
i się nie uruchomi, a sama gra zostanie bez zmian. Innych wydań i wersji językowych nikt jeszcze nie testował.

**Masz paczkę z modem** (`Bitwa o Bariere 3.6.zip`)?

1. Wypakuj cały zip do dowolnego folderu.
2. Kliknij dwa razy **`Instaluj lub usun mod.bat`**.
3. Wpisz **1** i naciśnij Enter. Instalator sam znajdzie Gothica i zrobi skrót na pulpicie.
4. Uruchom grę skrótem **Bitwa o Bariere**.

Żeby usunąć moda, uruchom ten sam plik i wpisz **2**. Zwykły Gothic i jego zapisy zostają bez zmian.

**Nie masz paczki?** Na tej stronie jej nie ma, bo zawiera pliki z Gothica, których nie wolno rozpowszechniać.
„Code → Download ZIP” i „Source code (zip)” przy wydaniach to **sam kod: nie da się z niego zainstalować moda**. Paczkę można zbudować samemu z własnej kopii
gry, ale wymaga to znajomości Pythona: [instrukcja dla zaawansowanych](BUDOWANIE.md).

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
- **Posterunki:** przejmujesz flagi, budujesz wokół nich i zamieniasz je w kolejne twierdze
- **Żywy świat:** mgła wojny, rzeki z mostami, jaskinie z wilkami i dzikie stwory
- **Edytor map:** rysujesz własną mapę i grasz na niej ([jak to działa](INSTRUKCJA.md#edytor-map))
- **Po meczu:** wykresy armii, surowców, zabitych i budynków, a po wygranej możesz grać dalej

## Zrzuty ekranu

| | |
|---|---|
| ![Baza Starego Obozu](zrzuty/stary-oboz.jpg) | ![Kwatera orków z wieżami](zrzuty/orkowie.jpg) |
| Baza i wojsko Starego Obozu przy Barierze | Kwatera orków z wieżami strażniczymi |
| ![Świątynia Obozu na Bagnie](zrzuty/bagno.jpg) | ![Przejmowanie posterunku](zrzuty/posterunek.jpg) |
| Obóz na Bagnie i jego duże oddziały | Przejmowanie posterunku |
| ![Wykres po meczu](zrzuty/wykres.jpg) | ![Edytor map](zrzuty/edytor.jpg) |
| Wykresy po meczu | Edytor map |

## Licencja i prawa

Kod moda i skrypty są dostępne na licencji [MIT](LICENSE). Licencja nie obejmuje Gothica: jego nazwy,
postaci, modeli, tekstur, nagrań i muzyki, zrzutów ekranu z gry ani paczek zbudowanych z jej plików.
Gothic jest własnością jego twórców i wydawcy. Mod nie jest z nimi powiązany.
