# nx2-flow

> [!WARNING]
> **Experimental software — use at your own risk.** Back up your saves before use. The authors take no responsibility for any damage or data loss.

> [!IMPORTANT]
> **Only use dumps of games you legally own, dumped by you.** No games, keys, or console files are included or provided.

**nx2-flow** is a visual game launcher and library manager for Nintendo Switch 2 running **kaiHEN**. Drop your game dumps onto your SD card, browse them with 60 FPS GPU-accelerated themes, and launch them directly from the menu.

![nx2-flow default shelf view](docs/shelf.jpg)

| | | |
|:-:|:-:|:-:|
| [![Coverflow](docs/images/thumbs/coverflow.jpg)](docs/images/coverflow.png)<br>Coverflow | [![Channels](docs/images/thumbs/channels.jpg)](docs/images/channels.png)<br>Channels | [![Glass](docs/images/thumbs/glass.jpg)](docs/images/glass.png)<br>Glass |
| [![Boxes](docs/images/thumbs/boxes.jpg)](docs/images/boxes.png)<br>Boxes | [![Cartridges](docs/images/thumbs/cartridges.jpg)](docs/images/cartridges.png)<br>Cartridges | [![Super](docs/images/thumbs/super.jpg)](docs/images/super.png)<br>Super |
| [![Details](docs/images/thumbs/details.jpg)](docs/images/details.png)<br>Details | [![Pastel](docs/images/thumbs/pastel.jpg)](docs/images/pastel.png)<br>Pastel | [![Cards](docs/images/thumbs/cards.jpg)](docs/images/cards.png)<br>Cards |
| [![Open folder](docs/images/thumbs/folder-open.jpg)](docs/images/folder-open.png)<br>Folders | [![Styles menu](docs/images/thumbs/styles-screen.jpg)](docs/images/styles-screen.png)<br>Styles | [![Joy-Con 2 pointer](docs/images/thumbs/pointer.jpg)](docs/images/pointer.png)<br>Joy-Con 2 Pointer |

---

## Quick Start

1. **Install kaiHEN (`20261201` or newer)** and replace `sd:/kaihen/bin/hen/main` with the matching modified `main` binary attached to the [latest nx2-flow release](https://github.com/Olmectron/nx2-flow/releases/latest).
2. **Install nx2-flow:** Unzip `nx2-flow-<version>.zip` to the root of your SD card (**exFAT** recommended for games over 4 GB).
3. **Add games:** Place `.nup`, `.nsp`, `.xci`, or unpacked game folders in `/nx2-flow/games/` (or send them over Wi-Fi via **Settings → Receive files**).
   - Unpacking `.nsp` or `.xci` files on the console requires your console's keys at `/switch/prod.keys`.
4. **Launch:** Hold **R** while opening an installed game to enter `hbmenu`, open **nx2-flow**, and press **A** on any game.

```text
/switch/nx2-flow/nx2-flow.nro    Menu app
/switch/nx2-flow/nx2-game.nro    Direct NUP loader
/nx2-flow/standin.nso            Service & SD-save module
/nx2-flow/games/                 Game files (.nup, .nsp, .xci, or folders)
/nx2-flow/covers/                Custom cover art (<title-id>.jpg)
/nx2-flow/styles/                Custom themes (style.json + layout.js)
/nx2-flow/<title-id>/            Per-game saves, mods, exefs_patches, and logs
```

---

## How Launching Works

By default, **nx2-flow** runs games through **kaiHEN LayeredFS**, which swaps an installed game's code and files with any game on your SD card:

- **Choosing a host ("donor") title:** Switch 1 games run in place of an installed Switch 1 game; native Switch 2 games run in place of an installed native Switch 2 game. Press **Y** on a game (**In place of**) to pick a specific title or leave it on *Automatic*.
  - *Tip:* Open `hbmenu` (hold **R**) over a different game than the one you run titles in place of so the donor's folder is never locked while you are in the menu.
- **One-time unpack:** On first launch, `.nup`, `.nsp` (plus any matching update `.nsp` next to it), and `.xci` dumps are unpacked once into a LayeredFS folder. `.nup` files can also be run directly without LayeredFS via **Options (`Y`) → Start → With the game loader**.
- **SD card saves:** For 64-bit Switch 1 games, saves are read and written directly in `/nx2-flow/<title-id>/` on your SD card — the installed donor game's saves are never touched. For Switch 2 titles (or when **Saves on the card** is set to *Off*), `nx2-flow` backs up the donor's save, swaps the game's save in during play, and restores everything next time `nx2-flow` opens.
- **Mods & patches:** Place layered files in `/nx2-flow/<title-id>/mods/`, multiple toggleable mod packs in `/nx2-flow/<title-id>/modsets/<name>/`, and IPS/IPS32 patches in `/nx2-flow/<title-id>/exefs_patches/`.
- **FAT32 cards:** If your card is formatted as FAT32, split `.nup` files over 4 GB into `<4 GB` numbered parts (`Game.nup.001`, `Game.nup.002`, etc.), or transfer them through **Settings → Receive files** to split automatically.

---

## Features

- **24 built-in styles + custom themes:** Cycle layouts with **L / R** (coverflows, grids, 3D cartridges, console-style menus). Press **X** in **Settings → Styles** to export any built-in style to `/nx2-flow/styles/<id>/`, edit `style.json` + `layout.js`, and press **Y** to hot-reload.
- **Views, folders & homebrew:** Filter by Switch 2, Switch 1, Homebrew, or custom picks, and organize grid views with drag-and-drop folders.
- **Gamepad, touch & Joy-Con 2 mouse:** Navigate with standard controls, touch gestures, or slide a Joy-Con 2 as a pointer.
- **Game card backup:** Dump your own physical game cards to `.xci` or directly to an unpacked LayeredFS folder.
- **Desktop Companion App:** Optional Windows/macOS/Linux app to batch-download SteamGridDB covers/icons, manage styles and views, and transfer files over FTP or SD card.

---

## Documentation

Full guides and format references are in [`docs/wiki/`](docs/wiki/Home.md):

| Guide | Topics |
|---|---|
| [Installation](docs/wiki/Installation.md) | SD card setup, kaiHEN requirements, file layout |
| [Using the Menu](docs/wiki/Using-the-menu.md) | Controls, game options, save slots, Wi-Fi file transfer |
| [Compatibility & LayeredFS](docs/wiki/Compatibility-and-LayeredFS.md) | Donor selection, `standin.nso`, SD saves, troubleshooting logs |
| [Views & Folders](docs/wiki/Views-and-folders.md) & [Settings](docs/wiki/Settings.md) | Library filters, folders, renderer and audio options |
| [Game Card Backup](docs/wiki/Game-card-backup.md) & [Companion App](docs/wiki/Companion-app.md) | Dumping cartridges and using the desktop manager |
| [Styles](docs/wiki/Styles.md) · [layout.js](docs/wiki/Style-layout-js.md) · [Assets](docs/wiki/Style-files-guide.md) · [3D Models](docs/wiki/Style-models.md) | Creating custom themes, scripts, audio, and 3D models |
| [FAQ](docs/wiki/FAQ.md) & [Internal Layout](docs/layout.md) | Common questions, `.nup` [LZ4B compression](docs/nup-lz4b.md), and on-card internals |

---

## Repository Structure & Licenses

| Path | Binary | Description | License |
|---|---|---|---|
| `menu/` | `nx2-flow.nro` | Main launcher UI, theme engine, unpacker, and Wi-Fi receiver (adapted from [toronja](https://github.com/Olmectron/toronja)) | GPL-2.0-or-later |
| `loader/` | `nx2-game.nro` | Direct `.nup` runtime loader (shared with [nx2-relink](https://github.com/Olmectron/nx2-relink)) | MIT (Zstd BSD) |
| `menu/standin.nso` | `standin.nso` | Service & SD-save stand-in module ([source](https://github.com/Olmectron/kaihen/tree/nx2-20261201/standin)) | GPL-2.0-only |

### Building

Requires `devkitPro` (`devkitA64`), `ounce-devkit` (`libounce`), and Python 3.10+. See `menu/README.md` and `loader/README.md` for component build steps.

### Contributing

Pull requests and bug reports are welcome — see [`docs/help-with-an-ai.md`](docs/help-with-an-ai.md) for a step-by-step reporting and PR guide:

- Include the game's title ID, donor/host used, docked vs. handheld mode, and relevant lines from `/nx2-flow/<title-id>/layered-log.txt`, `log.txt`, or `crash.txt`.
- Keep PRs focused on a single change and note any impact on other games.
- **Never** include or link to copyrighted game files, keys, or console dumps.
