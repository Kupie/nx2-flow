# Styles

A **style** decides how the menu's library looks and moves: the background, the colours, which texts and buttons are on
screen, and where every game stands each frame. nx2-flow ships 23 built-in styles, and you can add your own.

A style is a folder with two files:

| file | what it is |
|---|---|
| `style.json` | the look: colours, background layers, texts, buttons, cursor, 3D models, rules (all optional) |
| `layout.js` | a JavaScript function, `layout(ctx)`, called every frame, that says where each game is drawn. See [Style layout.js](Style-layout-js) |

Pictures the style uses (a background, a logo, button pictures, a cursor) and OBJ models go in the same folder.

Related pages: [Style layout.js](Style-layout-js) (the layout API) and [Style models](Style-models) (3D models made of
boxes or OBJ files).

| | |
|---|---|
| ![Cards](images/style-cards.png) | ![Pastel](images/style-pastel.png) |
| Cards: a grid with labels beside each icon | Pastel: its own panels, buttons and texts |
| ![Cartridges](images/style-cartridges.png) | ![Waves](images/style-waves.png) |
| Cartridges: a 3D model per game, pixel font | Waves: a vertical list over animated layers |

## Where styles live

```
/nx2-flow/styles/<id>/style.json     your style (the folder's name is its id)
/nx2-flow/styles/<id>/layout.js      its layout (or another name, set by style.json's "layout")
/nx2-flow/styles/<id>/...            its pictures and models, referred to by paths relative to this folder
/nx2-flow/style-log.txt              why a style failed (one line per failure, appended)
/nx2-flow/arrange/<id>@<view>.txt    where each game was placed by hand in an "arrange" style
/nx2-flow/backgrounds/<title id>/    pictures of a game for a "selected" background layer (see below)
```

- Built-in styles are listed first, then the card's folders in alphabetical order.
- A folder without `style.json` is skipped. A folder whose name is the same as a built-in's id gets the id
  `<id> (card)` and is listed next to the built-in, marked "(yours)".
- `style.json` and `layout.js` are read up to about 1 MB; anything larger is cut and will fail to parse.

## Installing a style

- **By hand:** copy the folder to `/nx2-flow/styles/<id>/` on the SD card, then open Settings > Styles and press **Y**
  (read again), or restart the menu.
- **With the companion:** on its Styles page, install from a `.zip` or a folder. `style.json` may be at the top of the zip
  or one folder inside it. The companion checks that `style.json` is valid JSON and that the layout file it names
  exists, and writes the files to `/nx2-flow/styles/<id>/`. The id comes from the folder (or zip) name, lower-cased, with
  anything other than letters, digits, `-` and `_` turned into `-`. Hidden files and `__MACOSX` are skipped. A
  `preview.png` (or `.jpg`, or `screenshot.*`) at the top of the folder is shown as the style's preview in the companion.

![The companion's Styles page](images/companion-styles.png)

## Managing styles on the console

Settings > **Styles** lists every style, with its description, author and folder.

![The Styles screen](images/style-screen.png)

| button | what it does |
|---|---|
| Up / Down | move through the list |
| **A** | use this style (it is also put back in the L / R cycle) |
| Left / Right | put the style in or out of the **L / R cycle**. The style in use always stays in it |
| **X** | copy a built-in style to `/nx2-flow/styles/<id>-copy/` (`-copy2`, `-copy3`... if taken), to start your own from |
| **Y** | read the card's styles again (after a copy, or after editing them on a computer). This also clears earlier failures |
| **B** | back to Settings |

On the shelf, **L** and **R** step through the styles in the cycle, skipping any that can't be used. The menu remembers
the style in use (`menu.cfg`'s `style`, by id or name) and the styles left out of the cycle (`styles_off`, a
comma-separated list of ids). A view can keep its own style (Settings > Views and folders, **Y** on a view).

### Starting from a built-in

**X** on a built-in writes its `style.json` and `layout.js` to a new folder. The copy has no `"native"` key, so it is
always drawn by its `layout.js` (see [Software and GPU drawing](#software-and-gpu-drawing)). Edit the files on a computer
or over FTP, then press **Y** on the Styles screen to load your changes. X does nothing for styles already on the card.

Another way to start: keep a built-in's layout and change only the look, with `"layout": "builtin:<id>"` in your
`style.json` (for example `"builtin:grid"`).

## When a style fails

A style can't be used when:

- `style.json` isn't valid JSON;
- its layout file is missing, or `"builtin:<id>"` names a style that doesn't exist;
- `layout.js` throws an error while loading, takes longer than 500 ms to load, or defines no global `layout` function;
- `layout(ctx)` throws, returns something that isn't an array, or takes longer than **40 ms** in one frame.

The first two are found when the list is read: the style shows "can't be used" on the Styles screen with the reason.
The others are found when the style is first drawn, or while it runs: the menu writes a line to **`/nx2-flow/style-log.txt`**
(`<name> (<id>): <error>`), shows the error at the bottom of the screen, marks the style as unusable, and switches back to
the last style that worked (or the first usable one). The error text includes the JavaScript stack, so the line number is
usually there. Fix the file and press **Y** on the Styles screen to try again.

Common mistakes:

- `console.log(...)`: there is no `console` in the layout's JavaScript; it throws `ReferenceError`.
- A trailing comma or a comment in `style.json` (JSON allows neither).
- A colour with a typo inside `"colors"` becomes black. Anywhere else, a bad colour falls back to the default.
- Forgetting `"endless": false` in a grid or list style (`endless` is `true` by default).

## Software and GPU drawing

The menu draws with the console's GPU, or in software (Settings > Renderer). Your style works in both, with these
differences:

- **Built-in styles with a `"native"` key** (Showroom, Coverflow, Shelf, Carousel, Arc, Stack, Spotlight, Bookshelf,
  Pile) are drawn by the menu's own C++ code in software mode, and their `layout.js` is not run. Their `layout.js` runs
  on the GPU, or when the pointer is in use. Card styles always run their `layout.js`.
- `ctx.gpu` tells the layout which renderer is drawing. In software, each game is drawn by the CPU: keep the number of
  items low (the built-ins draw 5 games each side in software, 10 on the GPU).
- In software, `"shapes"` layers are drawn as discs only, glows and bubbles as a few rings, wave ribbons as bands, and
  pictures with nearest-pixel scaling.

## style.json reference

Every key is optional. A colour is `"#RRGGBB"`, `"#RRGGBBAA"` (alpha last), `"#RGB"`, or `[r, g, b, a]` with numbers
0..255. Positions are in screen pixels: the screen is 1280 × 720, x to the right, y down. Numbers given outside their
range are clamped.

### Meta

| key | type | default | description |
|---|---|---|---|
| `name` | string | the folder's name | shown in the Styles list and in "Style: ..." notices |
| `author` | string | empty | shown in the Styles list's help line |
| `description` | string | empty | shown in the Styles list's help line |
| `layout` | string | `"layout.js"` | the layout file in the style's folder, or `"builtin:<id>"` to use a built-in style's layout |
| `theme` | string | `"user"` | `"dark"` or `"light"` force a theme while the style is used; anything else follows the user's setting |
| `native` | string | none | built-in styles only: the menu's own drawing used in software mode. Ignored in card styles |

### Layout and navigation

| key | type | default | description |
|---|---|---|---|
| `endless` | bool | `true` | left and right wrap round from the last game to the first. Only when Settings > Endless shelf is on and there are 2+ games |
| `navigation.type` | string | `"line"` | `"line"`: left and right move one game. `"grid"`: up and down move a row, left and right one game. `"vertical"`: up, down, left and right all move one game |
| `navigation.columns` | number | `1` | games per row for `"grid"` (min 1); passed to the layout as `ctx.columns` |
| `arrange` | object | none | when present, the games sit on pages of places that the user arranges by hand (below). Replaces `navigation` |
| `arrange.columns` | number | `4` | places across a page, 1..12 |
| `arrange.rows` | number | `3` | places down a page, 1..8 |
| `folders` | bool | `false` | show the view's folders as items (only in `"grid"` or `arrange` styles) |

Other pad keys, whatever the style: ZL / ZR jump several games (3 rows in a grid, 6 in a vertical list, 5 on a line, a
page in an arranged style); X / Y jump to the next or previous first letter (not in arranged styles). With the pointer,
hovering selects in grid, vertical and arranged styles; on a line, clicking a side game brings it to the middle and
clicking the middle one starts it.

### Colours

`"colors"` is an object of role names to colours. They replace the theme's own (after `theme` is applied) on the shelf
and on the menu's screens while the style is used.

| role | used for |
|---|---|
| `background` | page background of screens and panels |
| `rail` | the drawer |
| `surface`, `surfaceHi` | rows and cards, normal and focused |
| `badge` | small fills (chips, button badges) |
| `accent`, `accentDim` | the accent (focus, outlines, highlights) |
| `text`, `textDim` | main and secondary text |
| `onAccent` | text on an accent fill |
| `error` | errors |
| `hintBar` | the bar of button hints |
| `line` | hairlines between rows |
| `focus` | the focus ring |
| `warnBg`, `warnText` | warnings |
| `wall`, `horizon` | the menu's default backdrop, top to horizon (and the default of gradient layers, see below) |
| `floorNear`, `floorFar` | the menu's default floor |

### Background layers

`"background"` is an array of layers (at most 32), drawn back to front. With no `background`, the menu draws its own
wall and floor (the `wall`, `horizon`, `floorNear` and `floorFar` colours).

Keys every layer has:

| key | type | default | description |
|---|---|---|---|
| `type` | string | `"gradient"` | `gradient`, `image`, `selected`, `waves`, `bubbles`, `particles`, `shapes`, `checker`, `scanlines`, `glow` |
| `alpha` | number | `1` | opacity, 0..1 |
| `pulse` | [min, max, seconds] | none | the opacity goes between `min` and `max` times `alpha`, over a period (all three numbers needed) |

| type | keys (default) | what it draws |
|---|---|---|
| `gradient` | `top`, `bottom` (the current wall and horizon colours, see note), `from` (0), `to` (1) | a vertical gradient across the screen. `from` / `to` are shares of the screen's height (0 = top, 1 = bottom) or `"floor"` (the shelf's floor line) |
| `image` | `file`, `fit` (`"cover"`), `x`, `y` (0.5), `scroll` ([0, 0]) | a PNG, JPEG or GIF of the style's folder. Animated GIFs play. `fit`: `cover` (fills the screen, edges cut), `contain` (whole picture, bands left), `center` (its own size), `tile` (repeated), anything else stretches. `x`, `y` (0..1) place a picture that doesn't fill the screen. `scroll`: pixels per second; it repeats seamlessly only with `tile` |
| `selected` | `images` (`"/nx2-flow/backgrounds"`), `fallback` (`"cover"`), `fit` (`"cover"`), `x`, `y` (0.5), `speed` (1) | the selected game's own picture (below), faded in over 0.4 s when the selection changes. `fallback`: `"cover"` shows the game's cover when it has no picture, `"none"` shows nothing. `speed` above 0 makes the picture drift slowly sideways |
| `waves` | `color` (white), `count` (3), `y` (0.5), `amplitude` (30), `wavelength` (400, min 20), `speed` (1), `thickness` (80) | `count` soft sine ribbons across the screen around height `y` (share of the screen) |
| `bubbles` | `color`, `count` (3), `size` ([20, 60]), `speed` (1), `seed` (1) | soft discs rising from the bottom. `size` is [min, max] radius in pixels; `speed` roughly pixels per second |
| `particles` | `color`, `count` (3), `size` ([20, 60]), `speed` (1), `seed` (1) | twinkling soft dots drifting to the right |
| `shapes` | `color`, `count` (3), `size` ([20, 60]), `speed` (1), `seed` (1) | squares, diamonds and circles drifting and turning slowly (discs only in software) |
| `checker` | `color`, `top` (the current wall colour), `size` ([20, ...]: the first number is the square's side, min 4), `scroll` ([0, 0]) | a moving checkerboard of `color` and `top` |
| `scanlines` | `color`, `size` ([20, ...]: the first number is the gap, min 2) | a 1-pixel line every few pixels, over the layers under it |
| `glow` | `color`, `x`, `y` (0.5), `radius` (300) | a soft disc fading out to its edge, at (`x`, `y`) as shares of the screen |

`count` is limited to 0..400. `seed` changes the random placement. `size` and `scroll` must be arrays of two numbers.

**Note on defaults:** when a gradient or checker layer leaves out `top` / `bottom`, it takes the wall and horizon colours
that were active when the styles were read (the dark theme's at start-up), not your style's `colors`. Always give both.

**The selected game's pictures.** For a `selected` layer, the menu looks in the `images` folder (a card path when it starts
with `/`, otherwise relative to the style's folder), first by the game's title id, then by its name:

```
<images>/<title id>/*.jpg|png|gif|jpeg     a folder of pictures: one is picked at random each time the game is selected
<images>/<title id>.jpg|png|gif|jpeg       a single picture
<images>/<game name>/...                   the same, by the game's name
<images>/<game name>.jpg...
```

The companion can download these pictures for every game. The picture is read from the card when the selection changes,
so keep the files reasonably small.

### Cover

How games are drawn. `"cover"` is an object:

| key | type | default | description |
|---|---|---|---|
| `cover.case` | bool | `true` | games stand as 3D cases. `false`: flat cards. Also off when the user turns cases off in Settings |
| `cover.reflection` | bool | `true` | reflections on the floor (each layout item can also turn its own off) |
| `cover.float` | bool | `true` | the hover of side games, in the menu's own (native) drawing only. A `layout.js` makes its own hover |
| `cover.outline` | colour | the accent | the colour of the ring drawn round items with `outline: true` |
| `cover.pixelate` | number | `0` | draw the games' pictures in squares of this many pixels (0..32): a retro look |

### Text

`"text"` is an object. It controls the menu's own lines and adds your own.

| key | type | default | description |
|---|---|---|---|
| `text.header` | bool | `true` | "nx2-flow" and the view's name at the top left |
| `text.host` | bool | `true` | the console summary line at the top |
| `text.counter` | bool | `true` | "3 of 11" at the top right |
| `text.title` | bool or object | shown, `y` -126, `size` 28 | the selected game's name, centred. Object: `show` (true), `y` (a negative `y` counts up from the bottom), `size` (10..64) |
| `text.subtitle` | bool or object | shown, `y` -100, `size` 17 | the line under it: publisher, version, saved-data slot (or why the game can't start). Same keys as `title` |
| `text.clock` | bool or object | hidden | the time (HH:MM). Object: `show` (true), `x` (-1 = centred), `y` (40), `size` (20, 10..96) |
| `text.battery` | object | hidden | a battery icon with its percentage. Keys: `show` (true), `x` (1180), `y` (40), `size` (18, 10..64). Only the object form works (`true` alone is ignored) |
| `text.font` | string | the menu's font | `"pixel"`: a pixel font for the shelf's text (titles, labels, your texts, pills). Not for the menu's screens |
| `text.pixel` | number | `3` | with `"font": "pixel"`, how many screen pixels wide each font pixel is (2..8) |
| `text.texts` | array | none | your own texts (at most 16), below |

Each entry of `text.texts`:

| key | type | default | description |
|---|---|---|---|
| `text` | string | empty | the words, with placeholders (below) |
| `x` | number | `-1` | -1 centres it on the screen; otherwise where `align` puts it |
| `y` | number | `40` | its baseline |
| `size` | number | `20` | 8..96 |
| `color` | colour | the text colour | |
| `align` | string | `"left"` | `left`, `center` or `right`: which part of the text is at `x` |
| `blink` | number | `0` | seconds per blink (shown 60% of the time); 0 is steady |

Placeholders filled in every frame:

| placeholder | becomes |
|---|---|
| `{time}` | the time, `HH:MM` |
| `{date}` | the date, `DD/MM/YYYY` |
| `{battery}` | the battery, `76%` (empty when unknown) |
| `{count}` | how many items the view shows |
| `{index}` | the selected item's number, from 1 |
| `{style}` | the style's name |
| `{title}`, `{publisher}` | the selected game's name and publisher |
| `{version}` | `Version 1.2.0` |
| `{size}` | its file size, `3.2 GB` |
| `{kind}` | `NUP file`, `NSP file`, `Game card dump`, `Game folder (LayeredFS)`, `Homebrew`, `Folder: N things` |
| `{id}` | `Title 0100...` |
| `{slot}` | `Saved data: <slot>` |
| `{start}` | `Starts through LayeredFS` or `Starts with the game loader` |
| `{line}` | publisher, version and size on one line |
| `{note}`, `{error}` | the game's note; why it can't be started |

An unknown placeholder becomes empty text. Your texts are drawn under the games.

### Panels

`"panels"` is an array (at most 32) of boxes and pictures drawn under the games and texts: a box behind a clock, a logo.

| key | type | default | description |
|---|---|---|---|
| `type` | string | `"image"` if `file` is set, else `"box"` | `box`, `image`, or `battery` (a box with a battery gauge in it) |
| `x`, `y` | number | `0` | its top-left corner |
| `w`, `h` | number | `100`, `40` | its size |
| `radius` | number | `12` | corner roundness (box, battery) |
| `color` | colour | `#FFFFFFC0` | sets `top` (and so `bottom`) at once |
| `top`, `bottom` | colour | `color` | a vertical gradient (box, battery) |
| `file` | string | none | a picture of the style's folder, stretched to `w` × `h` (image) |
| `alpha` | number | `1` | the picture's opacity (image) |
| `shadow` | bool | `false` | a soft shadow under it |

### Buttons

The menu's buttons can be shown, hidden, relabelled and placed, but **what each one does is fixed**: an action always does
the same thing as its pad button. `"buttons"` is an object:

| key | type | default | description |
|---|---|---|---|
| `buttons.corners` | bool | `true` | the round Settings and Receive buttons at the bottom left and Exit at the bottom right. When `false`, small Exit, Settings and Options buttons are added at the top right for any of the three the style doesn't place itself |
| `buttons.pills` | `false` or array | the menu's set | the row of pill buttons at the bottom. `false` hides it. An array (at most 12) of `{ "action": ..., "label": ... }` sets which pills are shown and their words (`label` empty: the menu's word). An empty array shows the menu's set |
| `buttons.startHint` | bool | `false` | a "Start" pill at the bottom right |
| `buttons.row` | object | none | a centred row of round icon buttons: `y` (560), `gap` (100, between their middles), `items` (an array of action names, at most 10) |
| `buttons.items` | array | none | buttons placed anywhere (at most 16), below |

The actions:

| action | pad button | does | pills | row | items |
|---|---|---|---|---|---|
| `play` | A | start the selected game | yes | | yes |
| `flip` | X | turn the selected case round | yes | yes | yes |
| `options` | Y | the game's options (a folder or homebrew: its views and folders) | yes | yes | yes |
| `start_settings` | ZR | the screen before a start through LayeredFS | yes | yes | yes |
| `shelf` | L R | the next style in the cycle | yes | | yes |
| `style` | L R | the same as `shelf` | | yes | yes |
| `settings` | - | Settings | yes | yes | yes |
| `transfer` | ZL | receive files from a computer | yes | yes | yes |
| `exit` | + | leave the menu | yes | yes | yes |
| `views` | V | the next view | yes | | yes |
| `dump` | D | back up a game card | yes | | yes |

Note the names: pills take `shelf`, the row takes `style`, and placed items take either.

The menu's default pills are Play, Flip, Options, Start settings, Style, Views. The row's icons and size are the menu's.

Each entry of `buttons.items`:

| key | type | default | description |
|---|---|---|---|
| `action` | string | none | one of the actions above |
| `x`, `y` | number | `0` | its middle |
| `size` | number | `64` | its width and height |
| `shape` | string | `"circle"` | `circle`, `rounded`, `square` |
| `background` | colour | `#FFFFFF` | its fill |
| `color` | colour | `#505050` | its icon's colour |
| `icon` | string | none | one of the menu's icons: `gear`, `power`, `link`, `info`, `shelf`, `flip`, `check`, `search`, `refresh`, `back` |
| `file` | string | none | a picture of the style's folder, used instead of `icon` (inset 14% from the edge) |
| `shadow` | bool | `true` | a soft shadow under it |
| `hint` | bool | `true` | read but currently not drawn |

All buttons respond to the pointer and to the pad: pressing the d-pad past the last game moves the focus onto the
buttons drawn that way, and A presses the focused one.

### Cursor

How the pointer looks (when a controller is used as a mouse). `"cursor"` is an object:

| key | type | default | description |
|---|---|---|---|
| `cursor.image` | string | none | a picture of the style's folder |
| `cursor.hotspot` | [x, y] | [0, 0] | the point of the picture that points, in the picture's own pixels |
| `cursor.size` | number | `48` | the drawn size of the picture's longer side (8..256) |
| `cursor.shape` | string | the menu's arrow | without `image`: `"hand"` draws a pointing hand |
| `cursor.player` | bool | `false` | a small badge by the cursor |
| `cursor.playerText` | string | `"P1"` | the badge's text |
| `cursor.playerColor` | colour | `#00B0E0` | the badge's colour |

![The hand cursor with its badge](images/style-pointer-hand.png)

### Models

`"models"` is an object of names to 3D models (at most 32), used by layout items with `model: "<name>"` instead of a case.
A model is made of boxes (`parts`) or read from an OBJ file. See [Style models](Style-models).

| key | type | default | description |
|---|---|---|---|
| `models.<name>.parts` | array | none | boxes, each `{ "box": [x, y, z, w, h, d], "color": ..., "label": "front" }` (at most 200) |
| `models.<name>.file` | string | none | an OBJ file of the style's folder (card styles only) |
| `models.<name>.materials` | object | none | OBJ material name to `"#RRGGBB"` or `"label"` |
| `models.<name>.labelColor` | colour | `#E0E0E0` | the label's colour when the game has no picture |

### Folders, arranged pages and endless shelves

- **`endless`** wraps the shelf round. It needs the user's Settings > Endless shelf on, and only applies to left and
  right. Set `"endless": false` for grids and lists.
- **`folders`**: the views' folders (Settings > Views and folders) appear as items only in styles with `"folders": true`
  **and** either `"navigation": {"type": "grid"}` or `"arrange"`. Elsewhere, games in folders are listed normally.
  A folder item's `{kind}` is `Folder: N things`; A opens it, B goes back out.
- **`arrange`**: the games sit on pages of `columns` × `rows` places, with empty places, and an empty page always at the
  end. Hold **A** half a second on a game to pick it up, move, then **A** to put it down (swapping with the game there)
  or **B** to cancel. ZL / ZR change page. The places are saved in `/nx2-flow/arrange/<style id>@<view>.txt`, one line
  per game: `<place>\t<game's path>`. Games not listed fill the first empty places. The layout gets `ctx.slots` and
  the related fields (see [Style layout.js](Style-layout-js#arranged-styles)).

### What is drawn, in order

1. background layers (or the menu's wall and floor)
2. panels, then your texts and the battery
3. header, counter, clock, host line
4. the games from `layout.js`: reflections, then plates, outlines and games by `z`, then labels
5. the title and subtitle
6. pills, button row, placed buttons, start hint, corner buttons
7. the cursor

## A minimal style

`style.json`:

```json
{
  "name": "My Row",
  "author": "me",
  "description": "Flat covers in a row on a dark gradient.",
  "endless": true,
  "theme": "dark",
  "colors": { "accent": "#FF8A3D" },
  "background": [
    { "type": "gradient", "top": "#101418", "bottom": "#26303A", "from": 0, "to": "floor" },
    { "type": "gradient", "top": "#26303A", "bottom": "#0A0C0E", "from": "floor", "to": 1 },
    { "type": "particles", "color": "#FFFFFF", "count": 30, "size": [1, 2.5], "speed": 6, "alpha": 0.5 }
  ],
  "cover": { "case": false, "outline": "#FF8A3D" },
  "text": { "host": false, "clock": { "x": 1180, "y": 40 } },
  "buttons": { "pills": [ { "action": "play", "label": "Start" }, { "action": "shelf", "label": "Style" } ] }
}
```

`layout.js`: see the first example in [Style layout.js](Style-layout-js#a-minimal-layout).

## The built-in styles

| id | what it is | layout |
|---|---|---|
| `showroom` | a row of cases, each turned towards the one in the middle (the default) | native in software |
| `coverflow` | side covers turned away and closed up | native in software |
| `shelf` | upright cases, the outer ones turned a little | native in software |
| `carousel` | flat, shrinking with distance | native in software |
| `arc` | flat, rising towards the sides | native in software |
| `stack` | a fanned hand of cards | native in software |
| `spotlight` | one large case, the rest small along the floor | native in software |
| `bookshelf` | a row of spines; the selected game lifted out and turned | native in software |
| `pile` | cases lying in a pile; the selected one stood up beside it | native in software |
| `channels` | a white grid of rounded frames on pages, a clock under them | arranged, folders |
| `waves` | a vertical list over a waving ribbon of light | vertical |
| `tiles` | square tiles in a row over the selected game's picture | line |
| `glass` | glossy tiles in glass frames over bubbles | arranged, folders |
| `pastel` | tiles in white frames, its own panels and side buttons | arranged, folders |
| `home` | a row of square tiles, round buttons under them, time and battery at the top | line |
| `list` | one game a line: icon, name, publisher and version | vertical |
| `grid` | the covers in rows, six across | grid, folders |
| `cards` | cards three across: icon, name and facts | grid, folders |
| `details` | wide rows with facts on the right | vertical |
| `showcase` | the selected game large with its facts, a strip of icons below | line |
| `cartridges` | 8-bit cartridges (a box model) in a grid, pixel font, blinking text | grid |
| `pixel-list` | a pixel-font list in white on blue, with scanlines | vertical |
| `super` | wide 16-bit cartridges (a box model) over a moving checkerboard | line |

The sources are in the repository under `menu/styles/<id>/`, and any of them can be copied to the card with **X**.

## Limits

| what | limit |
|---|---|
| `style.json`, `layout.js`, an OBJ file | read up to about 1 MB |
| any picture file | 48 MB |
| background pictures (`image`, `selected`) | reduced by a whole factor until the longer side is at most 1920 px (a 2000 px picture becomes 1000 px) |
| animated GIFs | longer side at most 1280 px, first 240 frames |
| panel and button pictures | longer side at most 512 px |
| cursor picture | longer side at most 256 px |
| picture formats | PNG, JPEG, GIF |
| background layers / panels / texts / placed buttons / row buttons / pills | 32 / 32 / 16 / 16 / 10 / 12 |
| models / boxes per model / OBJ faces | 32 / 200 / 20000 |
| `layout(ctx)` | 40 ms per frame, 400 items, 32 MB of JavaScript memory |

Decoded pictures take 4 bytes per pixel in memory (a 1920 × 1080 background is about 8 MB, and every GIF frame counts),
so prefer a few modest pictures.
