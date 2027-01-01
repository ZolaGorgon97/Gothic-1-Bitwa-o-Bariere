# Gothic 1: Battle for the Barrier (Bitwa o Barierę)

**English** · [Polski](README.pl.md) · Installation guide: [Deutsch](INSTALL.de.md) · [Русский](INSTALL.ru.md) · [Українська](INSTALL.uk.md)

An unofficial fan mod that turns Gothic 1 into a real-time strategy game. You gather magic ore, build a base,
lead squads with their leaders and heroes, and finally tear down the enemy strongholds. You play alone
or with friends, 2 to 8 players, on nine maps enclosed by the Barrier.

**Current version: 5.6 "Until the Walls Fall"** · [what is new](../../releases/tag/v5.6) · **[Mod website](https://zolagorgon97.github.io/Gothic-1-Bitwa-o-Bariere/)** · **[Mod page on ModDB](https://www.moddb.com/mods/gothic-battle-for-the-barrier-bitwa-o-barier)**

![Old Camp fighting orcs at an outpost](zrzuty/bitwa.jpg)

[![The most important changes from version 5.0 to 5.6](zrzuty/zmiany-5.0-5.6.jpg)](../../releases)

**[Watch what is new in version 5.0 on YouTube](https://youtu.be/1AQwv8ap0Xs)** (84 seconds)

[![New in version 5.0](zrzuty/film50.jpg)](https://youtu.be/1AQwv8ap0Xs)

**[How to play multiplayer with Radmin VPN](https://youtu.be/etsJP4EvXdA)** (video guide, 75 seconds)

Older videos: [version 4.5](https://youtu.be/MCSaOEln3p8) (62 seconds) · [version 4.2](https://youtu.be/SwIQYGADgIs) (72 seconds) · [version 4.0](https://youtu.be/qXfDaPP7sOo) (67 seconds)

**[Installation](#installation)** · **[Game manual](MANUAL.md)** · **[Changelog](../../releases)**

> Neither the repository nor the installer contains **any game files**. The mod takes models, textures, recordings
> and music from your own copy of Gothic.

## Installation

**What you need:** 64-bit Windows and Gothic 1 from Steam (version 1.08k_mod). On any other version the mod shows a
message and does not run, and the game itself stays unchanged. Other releases and language versions have not been
tested yet.

1. Download **[Bitwa-o-Bariere-5.6-instalator.exe](../../releases/download/v5.6/Bitwa-o-Bariere-5.6-instalator.exe)** (39 MB).
2. Run it. The file has no paid digital signature, so Windows may warn about an unknown publisher. If it does, choose "More info" and then "Run anyway".
3. Check the Gothic 1 folder. Setup finds the Steam version by itself, and you can pick the language in the window.
4. Click **Install** and wait. Setup builds the mod from your own game, which takes from one to a few minutes.
5. Start the game with the **Bitwa o Bariere** shortcut on your desktop.

**Updating:** the mod (since version 4.1) puts a **Bitwa o Bariere - aktualizacja** shortcut on your desktop. It checks GitHub for a newer version
and installs it when you agree. The installer does the same check when you open it. If you have version 4.0 or older,
run the new installer over it.

To remove the mod, run the installer again and click **Remove mod**. Regular Gothic and its saves stay unchanged.
The installer and the game use the language of your Windows. More details: [installation guide](INSTALL.en.md).

**Why does it take a while?** The installer has no Gothic files in it, because they may not be redistributed. Apart from two
finished pictures of scenes (the menu background and the loading screen), it takes models, textures and the font from
your own game and builds the mod from them on your computer. It needs 1.5 GB of free
space on the system drive, only during installation. Start regular Gothic at least once beforehand.

"Code → Download ZIP" and "Source code (zip)" on the releases page are **only the code: you cannot install the mod from
them**. If you know Python, there are separate [build instructions](BUILDING.md).

## Factions

| Faction | Play style | Stronghold upgrade |
|---|---|---|
| **Old Camp** | Strong economy | Ore and wood deliveries from the king, faster training |
| **New Camp** | Hard hits, low health | More damage for the whole army |
| **Swamp Camp** | The largest squads | A regenerating barrier for warriors |
| **Orcs** | Few warriors, but very strong ones | Six more diggers |

## What is in the mod

- **Five text languages:** English, German, Russian, Ukrainian and Polish. You can improve the translations in
  [jezyki.txt](jezyki.txt)
- **Roguelike campaign:** an expedition across the Colony, from the exchange place to the Orc City, with a choice of roads,
  bonuses before each battle and permanent upgrades bought with ore, alone or for two ([how it works](MANUAL.md#campaign))
- **Saves, replays and a tutorial:** also saves of multiplayer matches, and replays at up to 8x speed
- **Melee combat in the style of Gothic:** warriors circle, step back, jump away and strike in combos, and their skill grows with promotions
- **Defensive walls:** a stronghold upgrade with gates, towers and archers. The Old Camp has a palisade, the New Camp stone. Orcs have 8 warriors on guard instead
- **Mines and forester's huts to upgrade:** bigger ore and wood crates, extra diggers, better pickaxes and a tree nursery, plus a free mine trait for each faction
- **Smithy:** better weapons and armour for the whole army, plus one upgrade unique to each faction
- **Faction powers:** each camp has its own, such as Castle Bombardment, Thunderstorm, Pyrokinesis or Call of the Ancestors
- **Experience:** heroes reach level 10 and gain two abilities each, squads reach level 5
- **Two kinds of workers:** diggers mine ore, foresters plant and cut trees
- **Base building:** houses, mines, barracks, mage towers, forester's huts and watchtowers, also around your allies' bases and in place of trees
- **Multiplayer:** 2 to 8 people over an IP address, with your own nickname, a way back after a lost connection, and the computer in the empty slots ([how to play together](MANUAL.md#playing-with-friends-multiplayer))
- **Three game modes:** destroy the enemy, hold Xardas' Tower for 8 minutes, or survive 16 waves of creatures, alone or together
- **Objectives on the map (Tab):** an ore convoy, the great troll, the crawler queen and the great shadowbeast
- **Your own keyboard shortcuts** in Options
- **Alliances and 14 player colours:** set them before the match
- **Squads in formation:** drawn with the mouse, each led by a leader with a banner in the player's colour
- **Melee as in Gothic:** series of two or three blows, parrying, hits from the side and from behind, squads that push each other back
- **Units that counter each other:** archers beat ore barons, beasts beat mages, and the computer picks its army against the troops it has seen
- **Defended bases:** warriors live around your houses and guard barracks and mage towers, and watchtowers have guards and can get a mage
- **Heroes:** their auras strengthen nearby troops and add up
- **Faction leaders and war machines:** Gomez, Saturas and Lee, Y'Berion, the Sleeper, catapults and trolls
- **Powers:** Summon Demon and powers unique to each faction
- **Superweapon:** every 4 minutes the Ore Mound gives you a huge magic ore blast. The computer uses it too
- **Lands on the maps:** orc, swamp, forest, graveyard and camp lands, with settlements behind palisades: beat the garrison and choose a reward
- **Outposts:** capture flags, build around them and turn them into more strongholds
- **A living world:** fog of war, rivers with bridges, wild creatures whose lairs you can destroy for ore, and harpies in the sky
- **Map editor:** draw your own map and play on it ([how it works](MANUAL.md#map-editor)). The installer includes it, and in a network game your map is sent to the other players
- **Dynamic music:** every faction has its own tracks from your Gothic, battle music and a signal at the start of a fight
- **Music from the web:** a YouTube video plays in a small player next to the minimap, an mp3 file or web radio plays
  in the background
- **Windowed or full screen:** choose it in Options, together with the resolution
- **After the match:** charts of army, resources, kills and buildings, and after a victory you can keep playing

## Screenshots

| | |
|---|---|
| ![Xardas' Tower](zrzuty/wieza.jpg) | ![Multiplayer lobby](zrzuty/lobby.jpg) |
| Lord of the Tower: the fight for Xardas' Tower | Lobby for 8 players |
| ![Eight players](zrzuty/osmiu.jpg) | ![Ore Mound and a hero's aura](zrzuty/kopiec.jpg) |
| Eight leaders, each with a banner in their own colour | Ore Mound and a hero's aura |
| ![Old Camp base](zrzuty/stary-oboz.jpg) | ![Orc quarters with watchtowers](zrzuty/orkowie.jpg) |
| Old Camp base and army by the Barrier | Orc quarters with watchtowers |
| ![Swamp Camp temple](zrzuty/bagno.jpg) | ![Capturing an outpost](zrzuty/posterunek.jpg) |
| Swamp Camp and its large squads | Capturing an outpost |
| ![Superweapon just before the blast](zrzuty/wybuch.jpg) | ![Chart after a match](zrzuty/wykres.jpg) |
| Superweapon just before the blast | Charts after a match |

![Map editor](zrzuty/edytor.jpg)

Map editor

## Use of AI

This mod was made with the help of AI. Claude, an AI assistant by Anthropic, helped write the code, the texts and the
translations, under the direction of ZolaGorgon97. The Gothic models, textures, sounds and music are the original ones
from your own copy of the game.

## License and rights

The mod's code and scripts are available under the [MIT](LICENSE) license. The license does not cover Gothic: its name,
characters, models, textures, recordings and music, screenshots of the game, or packages built from its files.
Gothic belongs to its creators and publisher. This mod is not affiliated with them.
