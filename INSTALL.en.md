# Gothic 1: Bitwa o Barierę – Installing the mod

[Polski](README.md#instalacja) · **English** · [Deutsch](INSTALL.de.md) · [Русский](INSTALL.ru.md) · [Українська](INSTALL.uk.md)

**Battle for the Barrier** is an unofficial fan mod that turns Gothic 1 into a real-time strategy game. The game text is available in English, German, Russian, Ukrainian and Polish.

![Gothic RTS](zrzuty/bitwa.jpg)

## What you need

- 64-bit Windows
- Gothic 1 from Steam, version 1.08k_mod, started at least once before. The mod shows a message and does not run on any other version. Other releases have not been tested yet
- 1.5 GB of free space on the system drive, only during installation

## Installation

1. Download **[Bitwa-o-Bariere-3.7-instalator.zip](../../releases/download/v3.7/Bitwa-o-Bariere-3.7-instalator.zip)** (32 MB).
2. Extract the whole zip: right-click the file and choose "Extract All...".
3. Double-click **`Instaluj lub usun mod.bat`**. The installer window is in Polish.
4. Type **1** and press Enter.
5. Wait a few minutes and do not close the window. The installer finds Gothic, builds the mod and puts a shortcut on your desktop.
6. Start the game with the **Bitwa o Bariere** shortcut.

The installer contains no Gothic files. It builds the mod on your computer from your own copy of the game, which is why it takes a while. "Code → Download ZIP" and "Source code (zip)" are the source code only: you cannot install the mod from them.

## Language

On first launch the mod follows the language of Windows. To change it, choose "Options" (Polish: "Opcje") in the main menu and use the arrows in the "Language" (Polish: "Język") row. The voices stay as they are in your copy of Gothic.

## Updating and removing

To update, install the new version the same way, without removing the old one. To remove the mod, run the same file and type **2**. Gothic itself and your saves stay unchanged.

## What the Polish messages mean

| Message | Meaning |
|---|---|
| `1 - zainstaluj albo zaktualizuj` | Install or update |
| `2 - usuń` | Remove |
| `3 - wyjdź` | Exit |
| `Wpisz numer i naciśnij Enter` | Type a number and press Enter |
| `Gotowe. Uruchom grę skrótem...` | Done. The mod is installed |
| `Gothic jest włączony. Zamknij grę i spróbuj jeszcze raz.` | Gothic is running. Close the game and try again |
| `MOD NIE ZOSTAŁ ZAINSTALOWANY: archiwum nie jest rozpakowane.` | The mod was not installed: the archive has not been extracted |
| `Windows nie pozwala zapisać w folderze gry...` | Windows does not allow writing to the game folder. Right-click the file and choose "Run as administrator" |

## If something goes wrong

Your game stays untouched. The details are in the file `BitwaOBariere_log.txt` in the `%TEMP%` folder. Attach it when you [report a problem](../../issues).
