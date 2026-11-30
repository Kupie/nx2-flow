# Companion app

The companion is a program for your computer (Windows, macOS, Linux) that prepares the menu's pictures, styles and settings
and sends them to the SD card, either with the card in a reader or over FTP to the console. It is a normal double-click
program; nothing else has to be installed.

![The styles page](images/companion-styles.png)

## Install and run

| System | How |
| --- | --- |
| Windows | The setup `.exe` (installs for your user only), or the portable zip: unpack it and open the program. |
| macOS | The `.app`. It isn't signed: the first time, right-click it and choose **Open**. |
| Linux | The AppImage: make it executable (`chmod +x`), then double-click it. |

The download is on the companion's own releases page.

## Connecting to the card

![Connected over FTP](images/companion-connect.png)

- **SD card in a reader**: the companion finds the cards that have `nx2-flow/` or `switch/` on them.
- **FTP**: start an FTP program on the console and type its address, for example `192.168.0.100:5000` (anonymous login by
  default). The console needs no internet connection; the computer and the console only need to be on the same network.

## Games

![The games page](images/companion-library.png)

It lists what the menu lists: the games folder (NUP files whole or in parts, NSP, XCI, game folders), `/nx2/`, and the
homebrew in `/switch/`. Title ids come from the menu's `cache/library.txt` or from the files' headers. Each game shows which
pictures it already has: case wrap, cover, icon, background.

## Download art (SteamGridDB)

![Download art](images/companion-steamgriddb.png)

Pictures are downloaded from SteamGridDB, by hand for one game or for all of them. It gets what the styles in your L/R cycle
use, and writes:

| Picture | Where on the SD card |
| --- | --- |
| Full case wrap (front, spine, back) | `/nx2-flow/covers/full/<title id>.jpg` |
| Flat cover | `/nx2-flow/covers/<title id>.jpg` |
| Square icon (256x256 JPEG) | `/nx2-flow/cache/<title id>.jpg` |
| Background | `/nx2-flow/backgrounds/<title id or name>/sgdb-<n>.jpg` (or the folder a style's background layer names) |

A case wrap is built from SteamGridDB's cover, background and logo when no real wrap is known for the game.

You need your own SteamGridDB API key (free, from your SteamGridDB account). Put it in the companion's settings (the gear,
top right). It stays on your computer, in the companion's own settings file.

## Styles

- Turn each style on or off in the L/R cycle (the menu keeps this as `styles_off` in `menu.cfg`).
- Choose the style in use.
- **Install a style** from a `.zip` or a folder: it is copied to `/nx2-flow/styles/<id>/`. Remove the ones you installed.
- A `preview.png` in a style's folder is the picture shown for it.

How to make a style: [Style files guide](Style-files-guide) and [Styles](Styles).

## Views and menu settings

![The views editor](images/companion-views.png)

The companion edits `views.txt` (the views and folders, see [Views and folders](Views-and-folders)) and `menu.cfg`
(the menu's settings). Keys it doesn't know are kept as they are.

![Menu settings](images/companion-settings.png)

## Transfers

Everything sent to the card goes through a queue with its progress, on the **Transfers** page.
