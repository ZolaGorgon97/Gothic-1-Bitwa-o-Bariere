# Budowanie moda z kodu

Ta strona jest dla osób, które znają Pythona i wiersz poleceń. Do samego grania potrzebna jest tylko gotowa paczka:
zobacz [Instalacja](README.md#instalacja).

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
   python mapa.py
   python swiat.py
   ```
3. Przygotuj budynki, ziemię i banery:
   ```
   python bud.py
   python teren.py
   python zbiorka.py
   python baner.py
   ```
4. Przygotuj ikony i czcionkę:
   ```
   python ikony.py
   python ikonbud.py
   python ikonpost.py
   python czcionka.py
   ```
5. Zbuduj wtyczkę: `bash build.sh`
6. Złóż archiwum i zainstaluj moda: `python pack.py`, a potem `python install.py`
7. Jeśli chcesz mieć zip z instalatorem, uruchom `python paczka.py`.

Instalację cofa `python install.py usun`. Zbudowanej paczki nie rozpowszechniaj, bo zawiera elementy gry.

`bash simtest.sh` rozgrywa 30 meczów kontrolnych bez uruchamiania gry.

Edytor map uruchamia `Edytor map.bat` albo `python edytor.py`. Własne mapy zapisuje w folderze `mapy`.
Pozycja „Edytor map” w menu gry pojawia się tylko wtedy, gdy ścieżka `EDYT` w `src/plugin.cpp` wskazuje istniejący plik.
