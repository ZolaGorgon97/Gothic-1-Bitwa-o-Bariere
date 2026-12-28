# Building the mod from source

**English** · [Polski](BUDOWANIE.md)

This page is for people who know Python and the command line. To just play, use the installer: see
[Installation](README.md#installation).

## What you need

- Windows and Gothic 1 (Steam, version 1.08k_mod)
- Python 3.12 with the packages `zenkit`, `numpy` and `Pillow`
- bash, e.g. from Git for Windows
- the zig 0.17.1 compiler
- the `gothic-api` and `union-api` headers from gitlab.com/union-framework

## Step by step

1. Get the code and change the paths to the game, tools and mod folder in the scripts (`D:/Steam/...`,
   `E:/Claude/...`) to yours.
2. Prepare the world and the maps:
   ```
   python wyt.py
   python orkobj.py
   python instalator/voby.py
   python beben.py
   python art.py
   python mapa.py
   python swiat.py
   ```
3. Prepare buildings, ground and banners:
   ```
   python bud.py
   python teren.py
   python zbiorka.py
   python modele38.py
   python baner.py
   python sniacy.py
   ```
4. Prepare icons and the font:
   ```
   python ikony.py
   python ikonbud.py
   python instalator/ikona.py out/GothicRTS.ico
   python ikonpost.py
   python czcionka.py
   python tytul.py
   python ikony38.py
   python ui_frakcje.py
   python przewodnik.py
   python tlo_menu.py
   python tlo_ladowanie.py
   python jezyki.py
   python simhash.py
   ```
5. Build the plugin: `bash build.sh`
6. Pack the archive and install the mod: `python pack.py`, then `python install.py`
7. The installer without game files, which builds the mod on the player's computer:
   `python instalator/zrob_instalator.py FOLDER`, where `FOLDER` is a build folder with `build/GothicRTS.dll`, `src` and
   `out/GothicRTS.mod`. The order of the steps is also in `instalator/skladaj.py`.
8. A zip with finished files, for yourself only: `python paczka.py`.

`python install.py usun` undoes the installation. Do not distribute packages made by `paczka.py`, because they contain
parts of the game.

`bash simtest.sh` plays 30 test matches without starting the game.

The map editor is part of the game (`src/edytor.h`) and saves maps in the `mapy` folder. The "Build map" button runs
`Zbuduj mapy.bat`, that is `edytor.py`. The "Map editor" item appears in the game menu only when the `EDK` folder from
`src/edytor.h` contains `Zbuduj mapy.bat`. Starting the game with `-edytor` opens the editor right away.

Script names, comments and messages in the code are in Polish.
