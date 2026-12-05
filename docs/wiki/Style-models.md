# Style models

A style can draw each game as its own 3D object instead of a case: a cartridge, a disc box, a cassette, a card. Models
are defined in `style.json`'s `"models"` and used by `layout.js` items with `model: "<name>"`. Each model can be built
from **boxes** (`parts`) or read from an **OBJ file**, and any face can show the game's picture (its **label**).

See [[Styles]] for style.json and [Style layout.js](Style-layout-js.md) for the layout.

| | |
|---|---|
| ![8-bit cartridges](images/style-cartridges.png) | ![16-bit cartridges](images/style-super.png) |
| The Cartridges built-in: an 8-bit cartridge of 35 boxes | The Super built-in: a wide 16-bit cartridge of 24 boxes |

## Defining a model

```json
"models": {
  "cart8": {
    "parts": [
      { "box": [0, 0, 0, 0.87, 1.0, 0.13], "color": "#7C7C7C" },
      { "box": [0.18, -0.115, -0.071, 0.43, 0.65, 0.004], "color": "#F0F0F0", "label": "front" }
    ],
    "labelColor": "#202020"
  },
  "disc": {
    "file": "models/disc-box.obj",
    "materials": { "plastic": "#1A1A1A", "cover": "label" }
  }
}
```

| key | type | default | description |
|---|---|---|---|
| `parts` | array | none | boxes, at most 200 per model (below) |
| `file` | string | none | an OBJ file in the style's folder (below). Only for styles on the card, not built-ins |
| `materials` | object | none | for `file`: OBJ material name to a colour (any style.json colour form) or `"label"` |
| `labelColor` | colour | `#E0E0E0` | the label's colour when the game has no picture to show |

A style can have up to 32 models. `parts` and `file` can be combined in one model: the boxes are added first.

## Using a model in layout.js

```js
out.push({ place: i, x: x, y: y, h: 132, model: 'cart8', aspect: 0.87, art: 'icon',
           yaw: 0.1, pitch: -0.08, outline: sel, reflect: false, z: sel ? 10 : 0 });
```

- `h` is the model's height on screen: the model's units are multiplied by it.
- `aspect` doesn't change the model, but it sizes the outline ring, the plate and the pointer's target (a rectangle
  `h * aspect` wide). Set it to the model's width (0.87 for the cartridge above).
- `yaw`, `pitch`, `roll`, `shade`, `outline`, `plate`, `reflect`, `z` and `label` work as for cases. `plain`, `depth`,
  `radius` and `gloss` don't apply.
- `art: 'icon'` puts the game's icon on the label instead of its cover. Without it, the label shows the cover, or the
  icon when there is no cover.
- The selected model turns round when the user flips it (X), like a case: its back is then seen.
- With `reflect: true` (and `cover.reflection`), the model is mirrored about `ctx.floor`: only useful when it stands on
  the floor.
- A name that isn't in `models` (or a model that ended up empty) draws the normal case.

## Boxes

Each part is a box:

| key | type | default | description |
|---|---|---|---|
| `box` | [x, y, z, w, h, d] | [0, 0, 0, 0.1, 0.1, 0.1] | the box's middle (x, y, z) and its size (w, h, d). A shorter array keeps the default for the numbers left out (`[0.2, 0, 0]` is a 0.1 cube at x 0.2) |
| `color` | colour | `#B4B4B4` | its colour (any style.json colour form) |
| `label` | string | none | the face that shows the game's picture: `front`, `back`, `left`, `right`, `top` or `bottom` |

### Units and axes

- The unit is the item's height on screen (`h`): a model 1 unit tall is exactly `h` pixels tall.
- The origin is the item's (`x`, `y`): the model's middle should be at 0, so make it run from y -0.5 to 0.5.
- **x** points right, **y** points **down**, **z** points **away** from the viewer. The front face of a box is at
  `z - d/2` (its smallest z), facing the viewer.
- The view is in perspective, with the eye 3.4 units in front of the origin. Each face is lit by how directly it faces
  the eye (a face seen edge-on is darkened by about 30%), on top of the item's `shade`.

### Drawing order: no depth buffer

Boxes are drawn whole, one after another, **farthest middle first** (after the model is turned). Faces turned away from
the eye are skipped. There is no per-pixel depth test, so:

- a detail on a face (a label, a rib, a groove) is a thin box whose middle is a little nearer than the box it sits on:
  it is drawn after it and shows on top;
- boxes that cut through each other, or long boxes beside short ones, can be drawn in the wrong order at some angles.
  Prefer boxes that touch or nest rather than cross, and check the model turned as your layout turns it.

### Labels

A face marked as the label shows the whole picture, stretched to the face (its shape is not kept: make the face the
picture's shape, or use `art: 'icon'` with a square face). The picture's top-left corner is at:

| face | top-left corner of the picture |
|---|---|
| `front` | the face's top-left, seen from the front |
| `back` | the face's top-left, seen from behind |
| `left`, `right` | the face's top corner towards the back (left) or the front (right) |
| `top` | the corner at the back and left, seen from above |
| `bottom` | the corner at the front and left, seen from below |

When the game has no picture, the label is filled with `labelColor`.

## Example: an 8-bit cartridge

A grey cartridge with ribs on the left and a label on the right, 1 tall and 0.87 wide; the front at z = -0.065. This is a
simplified version of the model in the Cartridges built-in (`menu/styles/cartridges/style.json`).

```json
"models": {
  "cart8": {
    "parts": [
      { "box": [0, -0.075, 0, 0.87, 0.79, 0.13], "color": "#7C7C7C" },
      { "box": [-0.2825, 0.405, 0, 0.305, 0.17, 0.13], "color": "#7C7C7C" },
      { "box": [0.1525, 0.39, 0, 0.565, 0.14, 0.13], "color": "#7C7C7C" },
      { "box": [0, -0.485, 0, 0.80, 0.03, 0.12], "color": "#7C7C7C" },
      { "box": [-0.215, -0.30, -0.069, 0.24, 0.04, 0.008], "color": "#626262" },
      { "box": [-0.215, -0.18, -0.069, 0.24, 0.04, 0.008], "color": "#626262" },
      { "box": [-0.215, -0.06, -0.069, 0.24, 0.04, 0.008], "color": "#626262" },
      { "box": [-0.215, 0.06, -0.069, 0.24, 0.04, 0.008], "color": "#626262" },
      { "box": [-0.215, 0.18, -0.069, 0.24, 0.04, 0.008], "color": "#626262" },
      { "box": [0.18, -0.115, -0.068, 0.47, 0.69, 0.004], "color": "#2A2A2A" },
      { "box": [0.18, -0.115, -0.071, 0.43, 0.65, 0.004], "color": "#F0F0F0", "label": "front" },
      { "box": [0.06, 0.305, -0.069, 0.10, 0.016, 0.006], "color": "#4C4C4C" },
      { "box": [0.06, 0.321, -0.069, 0.07, 0.016, 0.006], "color": "#4C4C4C" },
      { "box": [0.06, 0.337, -0.069, 0.045, 0.016, 0.006], "color": "#4C4C4C" },
      { "box": [0.06, 0.353, -0.069, 0.02, 0.016, 0.006], "color": "#4C4C4C" }
    ],
    "labelColor": "#202020"
  }
}
```

What each part is:

1. the shell, down to the label's foot;
2. and 3. the bottom edge: the left column goes all the way down, the rest stops a little higher;
4. the top edge, slightly narrower;
5. to 9. ribs on the left, set just in front of the shell;
10. the label's dark recess;
11. the label itself, nearer still, showing the game's picture;
12. to 15. an arrow under the label, four bars getting narrower.

In `layout.js` (five across, as the built-in does):

```js
out.push({ place: i, x: x0 + col * 200, y: y, h: 132 * (sel ? 1.06 : 1), model: 'cart8', aspect: 0.87,
           art: 'icon', outline: sel, reflect: false,
           yaw: sel ? 0.25 * Math.sin(ctx.time * 1.5) : 0.08, pitch: -0.08, z: sel ? 10 : 0 });
```

## Example: a 16-bit cartridge

A wide cartridge, 1 tall and 1.42 wide: a raised middle with the label above a grip, ribbed wings on both sides set a
little back; the front at z = -0.10. The main parts of the Super built-in's model:

```json
"cart16": {
  "parts": [
    { "box": [0, 0, 0, 0.96, 1.0, 0.20], "color": "#B9B9C1" },
    { "box": [-0.595, 0.04, 0.02, 0.23, 0.92, 0.16], "color": "#AEAEB7" },
    { "box": [0.595, 0.04, 0.02, 0.23, 0.92, 0.16], "color": "#AEAEB7" },
    { "box": [0, -0.27, -0.102, 0.88, 0.42, 0.004], "color": "#1E1E22" },
    { "box": [0, -0.27, -0.105, 0.84, 0.38, 0.004], "color": "#F4F4F4", "label": "front" },
    { "box": [0, 0.255, -0.096, 0.80, 0.38, 0.004], "color": "#8E8E98" },
    { "box": [0, 0.27, -0.098, 0.76, 0.32, 0.004], "color": "#B9B9C1" },
    { "box": [-0.133, 0.27, -0.099, 0.010, 0.32, 0.004], "color": "#8E8E98" },
    { "box": [0.133, 0.27, -0.099, 0.010, 0.32, 0.004], "color": "#8E8E98" },
    { "box": [0, 0.505, 0, 0.80, 0.012, 0.14], "color": "#62626C" }
  ],
  "labelColor": "#202024"
}
```

The grip (parts 6 to 9) is set slightly *behind* the middle's front face, yet it shows: its middle is nearer than the
body's, so it is drawn after it (see [Drawing order](#drawing-order-no-depth-buffer)). That is how a recessed detail is
made. The built-in adds grooves across the wings and two screws; its layout uses `aspect: 1.42` and `pitch: -0.10`.

### Making models with a script

Writing many boxes by hand is slow. The built-in cartridges are generated by a small Python script
(`menu/tools/make_new_styles.py`): a `box(x, y, z, w, h, d, color, label)` function and loops for repeated parts such
as ribs. Any language that writes JSON works the same way.

## OBJ files

For shapes boxes can't make, use an OBJ file exported from a 3D program (Blender and others), in the style's folder:

```json
"models": {
  "disc": { "file": "models/disc-box.obj", "materials": { "plastic": "#1A1A1A", "cover": "label" } }
}
```

What is read:

| OBJ line | |
|---|---|
| `v x y z` | vertices |
| `vt u v` | texture coordinates, for label faces |
| `f a b c ...` | faces of 3 to 64 corners (`v`, `v/vt`, `v/vt/vn` and `v//vn` forms; negative indices work), split into triangles |
| `usemtl name` | the material of the faces that follow |

Normals, `mtllib`, `.mtl` files, groups and smoothing are ignored: colours come from `materials` in style.json.

- **Size and place:** the model is scaled to be 1 unit tall (by its vertices' highest and lowest y) and centred on the
  middle of its bounding box. Model it in any units.
- **Axes:** as OBJ files usually are, y up and the front facing +z (towards the viewer). The menu turns it into its own
  axes.
- **Faces:** counter-clockwise as seen from outside (the usual OBJ order). Faces seen from behind are skipped, so flipped
  normals in the 3D program make holes.
- **Colours:** `materials` maps a material name to a colour (`"#RRGGBB"`, `"#RGB"`, `"#RRGGBBAA"` or
  `[r, g, b]`; alpha is ignored, models are opaque) or `"label"`. A material called `label` is a label without being
  listed. Other faces are grey (`#B4B4B4`).
- **Labels:** label faces show the game's picture by their `vt` coordinates (0,0 the picture's bottom-left, as in OBJ).
  A label face without `vt` shows a single pixel of the picture.
- **Order:** OBJ triangles are sorted one by one (farthest first), with no depth buffer: keep the model simple and
  closed, avoid long thin triangles crossing others.
- **Size limits:** the file is read up to about 1 MB (a longer file is cut, and the model is incomplete), and at most
  about 20000 faces. A few hundred to a few thousand triangles is plenty for a game on a shelf and keeps it fast,
  above all in software.

## Limits and possibilities

| what | limit |
|---|---|
| models per style | 32 |
| boxes per model | 200 |
| OBJ file | about 1 MB, about 20000 faces, faces of up to 64 corners |
| OBJ models | styles on the card only |
| colours per face | one flat colour (no textures except the label) |
| pictures on a model | one: the game's cover or icon, on every label face |

Possible:

- any number of label faces (front and back, or a spine), all showing the same picture;
- mixing boxes and an OBJ file in one model;
- several models in one style, chosen per game by the layout (for example by `place`, or a different one for the
  selected game);
- animating a model through the item: `yaw`, `pitch`, `roll`, `h`, `y` from `ctx.time`;
- plates, outlines and labels round models, as for cases.

Not possible:

- textures other than the game's picture, transparency in a model, or lighting from a chosen direction;
- a different picture per label face;
- per-pixel depth: overlapping parts rely on the drawing order above.

Every model is drawn triangle by triangle: in software, a model of hundreds of boxes on a dozen games slows the menu
down. Check `ctx.gpu` in the layout and show fewer games, or a simpler model, in software.
