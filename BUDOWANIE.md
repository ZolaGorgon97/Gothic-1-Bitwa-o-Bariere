# Budowanie moda z kodu

[English](BUILDING.md) · **Polski**

Ta strona jest dla osób, które znają Pythona i wiersz poleceń. Do samego grania wystarczy instalator:
zobacz [Instalacja](README.pl.md#instalacja).

## Czego potrzebujesz

- Windows i Gothic 1 (Steam, wersja 1.08k_mod)
- Python 3.12 z pakietami `zenkit`, `numpy` i `Pillow`
- bash, np. z Git for Windows
- kompilator zig 0.17.1
- nagłówki `gothic-api` i `union-api` z gitlab.com/union-framework

## Krok po kroku

1. Pobierz kod i zmień w skryptach ścieżki do gry, narzędzi i folderu moda (`D:/Steam/...`, `E:/Claude/...`) na swoje.
2. Przygotuj świat i mapy:
   ```
   python wyt.py
   python orkobj.py
   python instalator/voby.py
   python beben.py
   python art.py
   python mapa.py
   python swiat.py
   ```
3. Przygotuj budynki, ziemię i banery:
   ```
   python bud.py
   python teren.py
   python zbiorka.py
   python modele38.py
   python kuznia.py
   python mury.py
   python ruiny.py
   python zycie.py
   python nosz.py
   python chomik.py
   python baner.py
   python sniacy.py
   python gniazda.py
   ```
4. Przygotuj ikony i czcionkę:
   ```
   python ikony.py
   python ikonbud.py
   python instalator/ikona.py out/GothicRTS.ico
   python ikonpost.py
   python czcionka.py
   python tytul.py
   python startowy.py
   python osady.py
   python ikony38.py
   python ikonkop.py
   python ui_frakcje.py
   python kursory.py
   python kajdany.py
   python poziomy.py
   python znaki_kampanii.py
   python przewodnik.py
   python tlo_menu.py
   python tlo_ladowanie.py
   python jezyki.py
   python simhash.py
   ```
5. Zbuduj wtyczkę: `bash build.sh`
6. Złóż archiwum i zainstaluj moda: `python pack.py`, a potem `python install.py`
7. Instalator bez plików gry, który składa moda u gracza: `python instalator/zrob_instalator.py FOLDER`, gdzie `FOLDER` to
   folder budowy z `build/GothicRTS.dll`, `src` i `out/GothicRTS.mod`. Kolejność kroków jest też w `instalator/skladaj.py`.
8. Zip z gotowymi plikami, tylko dla siebie: `python paczka.py`.

Instalację cofa `python install.py usun`. Paczki z `paczka.py` nie rozpowszechniaj, bo zawiera elementy gry.

`bash simtest.sh` rozgrywa 30 meczów kontrolnych bez uruchamiania gry.

Edytor map jest w samej grze (`src/edytor.h`). Jego pliki `install.py` i instalator kopiują do folderu gry `Edytor map RTS`, a mapy leżą tam w `mapy`.
Przycisk „Zbuduj mapę” uruchamia stamtąd `wlasne.py`. Bez tego pliku pozycji „Edytor map” nie ma w menu. Dopisek `-edytor` przy starcie gry otwiera go od razu.
