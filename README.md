# Gothic 1: Battle for the Barrier (Bitwa o Barierę)

**English** · [Polski](README.pl.md) · Installation guide: [Deutsch](INSTALL.de.md) · [Русский](INSTALL.ru.md) · [Українська](INSTALL.uk.md)

An unofficial fan mod that turns Gothic 1 into a real-time strategy game. You gather magic ore, build a base,
lead squads with their leaders and heroes, and finally tear down the enemy fortresses. You play alone against
the computer on one of five maps enclosed by the Barrier.

![Old Camp fighting orcs at an outpost](zrzuty/bitwa.jpg)

**Trailer (67 seconds, 61 MB):** click the picture to download the video.

[![Trailer: battle, menu and map editor](zrzuty/trailer.jpg)](../../releases/download/v3.7.1/Bitwa-o-Bariere-trailer-EN.mp4)

The map editor shown in it works only when you [build the mod from source](BUILDING.md). The installer does not include it.

**[Installation](#installation)** · **[Game manual](MANUAL.md)** · **[Changelog](../../releases)**

> Neither the repository nor the installer contains **any game files**. The mod takes models, textures, recordings
> and music from your own copy of Gothic.

## Installation

**What you need:** 64-bit Windows and Gothic 1 from Steam (version 1.08k_mod). On any other version the mod shows a
message and does not run, and the game itself stays unchanged. Other releases and language versions have not been
tested yet.

1. Download **[Bitwa-o-Bariere-3.7.1-instalator.zip](../../releases/download/v3.7.1/Bitwa-o-Bariere-3.7.1-instalator.zip)** (32 MB).
2. Extract the whole zip: right-click the file and choose "Extract All...".
3. Double-click **`Instaluj lub usun mod.bat`**, type **1** and press Enter.
4. Wait a few minutes. The installer finds Gothic, builds the mod and puts a shortcut on your desktop.
5. Start the game with the **Bitwa o Bariere** shortcut.

To remove the mod, run the same file and type **2**. Regular Gothic and its saves stay unchanged.
The installer and the game use the language of your Windows. More details: [installation guide](INSTALL.en.md).

**Why does it take a while?** The installer has no Gothic files in it, because they may not be redistributed. It takes
models, textures and the font from your own game and builds the mod from them on your computer. It needs 1.5 GB of free
space on the system drive, only during installation. Start regular Gothic at least once beforehand.

"Code → Download ZIP" and "Source code (zip)" on the releases page are **only the code: you cannot install the mod from
them**. If you know Python, there are separate [build instructions](BUILDING.md).

## Factions

| Faction | Play style | Fortress upgrade |
|---|---|---|
| **Old Camp** | Strong economy | Ore and wood deliveries from the king, faster training |
| **New Camp** | Hard hits, low health | More damage for the whole army |
| **Swamp Camp** | The largest squads | A regenerating barrier for warriors |
| **Orcs** | Few warriors, but very strong ones | Six more diggers |

## What is in the mod

- **Five text languages:** English, German, Russian, Ukrainian and Polish. You can improve the translations in
  [jezyki.txt](jezyki.txt)
- **Two kinds of workers:** diggers mine ore, foresters plant and cut trees
- **Base building:** houses, mines, barracks, mage towers, forester's huts and watchtowers
- **Squads in formation:** each led by a leader carrying the faction banner
- **Heroes:** their auras strengthen nearby troops and add up
- **Powers:** Rain of Fire, Summon Demon, Army of the Dead and powers unique to each faction
- **Superweapon:** every 4 minutes the Ore Mound gives you a huge magic ore blast. The computer uses it too
- **Outposts:** capture flags, build around them and turn them into more fortresses
- **A living world:** fog of war, rivers with bridges, caves with wolves and wild creatures
- **Map editor:** draw your own map and play on it ([how it works](MANUAL.md#map-editor))
- **Music from the web:** a YouTube video plays in a small player next to the minimap, an mp3 file or web radio plays
  in the background
- **Windowed or full screen:** choose it in Options, together with the resolution
- **After the match:** charts of army, resources, kills and buildings, and after a victory you can keep playing

## Screenshots

| | |
|---|---|
| ![Old Camp base](zrzuty/stary-oboz.jpg) | ![Orc quarters with watchtowers](zrzuty/orkowie.jpg) |
| Old Camp base and army by the Barrier | Orc quarters with watchtowers |
| ![Swamp Camp temple](zrzuty/bagno.jpg) | ![Capturing an outpost](zrzuty/posterunek.jpg) |
| Swamp Camp and its large squads | Capturing an outpost |
| ![Ore Mound and a hero's aura](zrzuty/kopiec.jpg) | ![Superweapon just before the blast](zrzuty/wybuch.jpg) |
| Ore Mound and a hero's aura | Superweapon just before the blast |
| ![Chart after a match](zrzuty/wykres.jpg) | ![Map editor](zrzuty/edytor.jpg) |
| Charts after a match | Map editor |

## License and rights

The mod's code and scripts are available under the [MIT](LICENSE) license. The license does not cover Gothic: its name,
characters, models, textures, recordings and music, screenshots of the game, or packages built from its files.
Gothic belongs to its creators and publisher. This mod is not affiliated with them.
