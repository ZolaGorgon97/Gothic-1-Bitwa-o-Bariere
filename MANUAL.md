# Game manual

**English** · [Polski](INSTRUKCJA.md) · [Deutsch](MANUAL.de.md) · [Русский](MANUAL.ru.md) · [Українська](MANUAL.uk.md)

Manual for version 3.7.1.

## Goal

Destroy the fortresses of all your enemies. You lose when your last fortress falls.

## The first minutes

1. **Build a forester's hut** (Buildings tab, `Z`) close to a forest. It costs only 80 ore, and its three foresters
   plant and cut trees. This is your main source of wood.
2. **Diggers mine ore.** The fortress has three of them, and every mine with ore in its zone gives three more.
3. **Build a house.** It raises the population limit by 10, or by 30 once upgraded. Your limit can reach 300, the
   computer's 100.
4. **Build barracks** and train squads in the Army tab (`X`). Orcs train everything in their headquarters, two squads
   at a time.
5. **Capture the nearest outpost** before the enemy does.
6. **Build a mage tower.** It unlocks powers. Orcs have them from the start.

## Controls

| Key | Action |
|---|---|
| Left button | Select, also by dragging a box. Double-click selects all units of that type |
| Right button | Move, attack or set a building's rally point. On an icon it cancels construction or training |
| `F` + left button | Attack move |
| `G` | Stop |
| `Q` / `E` / `Tab` | Whole army / all heroes / next squad |
| `Ctrl`+`1`-`9`, then `1`-`9` | Save and select a group |
| `Z` `X` `C` `V` | Tabs: Buildings, Army, Magic, Heroes |
| `B` / `N` | Next barracks / next mage tower |
| `U` | Upgrade a house, fortress or outpost |
| `F1`-`F7` | Powers and the superweapon, then left-click a place |
| `H` or space / `T` | Camera to the fortress / to the last attack |
| `WASD`, arrows, screen edges | Move the camera |
| Wheel, `PageUp` / `PageDown` | Zoom |
| `P` / `Esc` | Pause, during which you can still give orders / menu and options |
| `M` | Music on/off |
| `~` | Console |

## Outposts

- Keep troops at a flag for 10 seconds and it is yours. Diggers and summoned creatures cannot capture it.
- While two sides stand at the flag, capturing waits.
- There is an ore boulder near every flag, so it is worth building a mine there.
- Select your flag and press `U` to turn it into another fortress for 900 ore and 700 wood.
- A destroyed fortress leaves a neutral flag behind.

![Capturing an outpost](zrzuty/posterunek.jpg)

## Fortress upgrades

| Faction | Levels | What you get |
|---|---|---|
| Old Camp | 3 | Per level: 200 ore and 130 wood a minute, training 6% faster |
| New Camp | 3 | Per level: the whole army deals 15% more damage |
| Swamp Camp | 3 | Per level: a barrier worth 10% of health. It regenerates after 6 seconds without a hit |
| Orcs | 1 | Nine diggers in the fortress instead of three |

## Powers

They are free but need time to recharge. If you lose your mage tower, they are locked again.

| Who | Powers |
|---|---|
| Everyone | Rain of Fire, Summon Demon, Army of the Dead |
| Old Camp | Castle Guard, Outside Delivery |
| New Camp | Ice Wave, Healing |
| Swamp Camp | Sleep, Mind Control, Great Invocation |
| Orcs | Battle Rage, Earthquake |

## Superweapon: Ore Mound

- Build it in the Magic tab for 700 ore and 400 wood, at most one per player. You need a mage tower first; only orcs
  do not.
- It gives you one blast every 4 minutes: the last icon on the power bar (`F6`, or `F7` for the Swamp Camp).
- Choose an uncovered place. After 4 seconds the explosion hurts enemy troops and buildings in a huge circle, most of
  all in the middle. It does not hurt your own.
- The computer builds mounds too. Before it fires you will see a warning and a red circle, so move your troops out.

![Superweapon just before the blast](zrzuty/wybuch.jpg)

## Squads and heroes

- Barracks and the mage tower train whole squads. Clicking one soldier selects the entire squad.
- The leader with the banner has twice the health. When the leader falls, another soldier picks up the banner.
- Heroes strengthen the troops around them. The auras of several heroes add up.
- Mages, gurus and shamans heal the wounded on their own. Their spells hit an area but do not hurt their own side.
- A watchtower shoots at three enemies at once.

## Bars

- **Red:** health
- **Blue:** the Swamp Camp barrier
- **Yellow:** wood left in the tree being cut

The line under a bar has the player's color.

## End of the match

You will see charts of army, resources, kills and buildings. Point at them with the mouse to read the values for a given
minute. After a victory you can click "Keep playing" and stay on the map.

![Chart after a match](zrzuty/wykres.jpg)

## Map editor

The editor works on a computer where [the mod is built from source](BUILDING.md). The installer does not include it.

1. Choose "Map editor" in the main menu.
2. Paint land, water and mountains, then place bases (2 to 4), ore, outposts, forests and roads. A road across deep
   water becomes a bridge.
3. Look at the "Check" list and fix what it reports.
4. Click "Build map". The game closes for about half a minute and starts again by itself.

A map can be small, medium or large. The right button removes objects, `Ctrl+Z` undoes a change.

The map appears in the "New game" menu. The game holds at most 3 maps of your own.

![Map editor](zrzuty/edytor.jpg)

## Options and your own music

- Change the volume, game speed, camera, resolution and windowed mode in Options, from the main menu or after pressing
  `Esc`.
- Add your own music (mp3, wav, wma) there with the "Add" button.
- "Open link" plays a YouTube video, an mp3 file or web radio inside the game. The video is shown in a small player next
  to the minimap, with a seek bar and volume. It needs the internet and the Windows WebView2 component (included in
  Windows 11), and the game then connects to YouTube. The video is not saved. Press `M` to turn the game music back on.
- Text language: English, German, Russian, Ukrainian or Polish. The voices are the ones from your copy of Gothic.

## Console

| Command | Action |
|---|---|
| `marvin` | +5000 ore and wood, or as much as you type, e.g. `marvin 800` |
| `gomez` | +50 to the population limit (up to 300), or e.g. `gomez 20` |
| `pomoc` | List of commands |
