# Gothic 1: Bitwa o Barierę

Nieoficjalny, fanowski mod, który dodaje do Gothica 1 tryb strategii czasu rzeczywistego:
cztery frakcje, budowa bazy, oddziały z dowódcami, bohaterowie, moce i pięć map otoczonych Barierą.

To repozytorium zawiera tylko kod moda, skrypty budujące i instrukcję. **Nie ma tu żadnych plików
z gry**: modeli, tekstur, nagrań ani muzyki. Skrypty biorą je z Twojej własnej kopii Gothica.
Zbudowanej paczki nie rozpowszechniaj, bo zawiera elementy gry.

## Wymagania
- Gothic 1 (Steam, wersja 1.08k_mod)
- Python 3.12 z pakietami `zenkit`, `numpy` i `Pillow`
- kompilator zig 0.17.1 oraz nagłówki `gothic-api` i `union-api` z gitlab.com/union-framework

## Budowanie
Ścieżki do gry, narzędzi i folderu moda są wpisane w skryptach (`D:/Steam/...`, `E:/Claude/...`).
Najpierw zmień je na swoje.

1. `python wyt.py`, `python mapa.py`, `python swiat.py`: dane świata, układy map i ich wygląd
2. `python bud.py`, `python teren.py`, `python zbiorka.py`, `python baner.py`, `python ikony.py`, `python ikonbud.py`, `python ikonpost.py`, `python czcionka.py`: budynki, ziemia, banery, ikony i czcionka
3. `bash build.sh`: wtyczka
4. `python pack.py`, `python install.py`: archiwum i instalacja (`python install.py usun` cofa instalację)

5. `python paczka.py`: zip do własnego użytku z instalatorem

`Instaluj lub usun mod.bat` instaluje albo usuwa moda jednym plikiem. Sam znajduje Gothica ze Steama.
Działa tylko obok folderu `pliki` z paczki zbudowanej w kroku 5, bo w repozytorium nie ma gotowego moda.

`bash simtest.sh` rozgrywa 30 meczów kontrolnych bez uruchamiania gry.

Sterowanie i zasady opisuje [CZYTAJ_TO.txt](CZYTAJ_TO.txt).

Gothic jest własnością jego twórców i wydawcy. Mod nie jest z nimi powiązany.

## Licencja
Kod moda i skrypty są dostępne na licencji [MIT](LICENSE). Licencja nie obejmuje Gothica: jego nazwy,
postaci, modeli, tekstur, nagrań i muzyki ani paczek zbudowanych z plików gry.
