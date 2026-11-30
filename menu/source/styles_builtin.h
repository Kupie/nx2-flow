// Made by tools/embed_styles.py from styles/: not to be edited.
#pragma once

struct BuiltinStyle {
    const char* id;
    const char* json;
    const char* layout;
};

inline const BuiltinStyle kBuiltinStyles[] = {
    {"showroom",
     R"NX2STYLE({
  "name": "Showroom",
  "author": "nx2-flow",
  "description": "A row of cases, each turned towards the one in the middle.",
  "native": "showroom",
  "endless": true
}
)NX2STYLE",
     R"NX2STYLE(// Showroom (nx2-flow's own style): A row of cases, each turned towards the one in the middle.
// layout(ctx) gives each game drawn: where its middle is, how tall, how it is turned. docs/styles.md has the rest.

// What every one of the menu's flows shares: the places to draw, each game's distance from the selected one, and its hover.
function places(ctx, reach) {
  var out = [], c = Math.round(ctx.position);
  for (var k = -reach; k <= reach; k++) {
    var place = c + k;
    if (!ctx.loop && (place < 0 || place >= ctx.count)) continue;
    var d = place - ctx.position;
    out.push({ place: place, d: d, ad: Math.abs(d), s: d < 0 ? -1 : 1 });
  }
  return out;
}
function bob(ctx, p, H) {
  // the games that are not selected hover, each to its own beat
  var away = Math.min(p.ad, 1);
  return away * H * 0.014 * (1 + Math.sin(ctx.time * 1.7 + p.place * 1.9));
}

function layout(ctx) {
  var H = ctx.caseHeight, W = H * 0.615, out = [];
  var list = places(ctx, ctx.gpu ? 7 : 3);
  for (var i = 0; i < list.length; i++) {
    var p = list[i], t = Math.min(p.ad, 1), ease = t * t * (3 - 2 * t), beyond = Math.max(0, p.ad - 1);
    var sway = Math.sin(ctx.time * 1.2 + p.place * 2.1);
    var h = H * (1 - 0.20 * ease);
    var x = ctx.centerX + p.s * W * (0.98 * ease + 0.80 * beyond);
    if (x < ctx.x - h || x > ctx.x + ctx.width + h) continue;
    out.push({ place: p.place, x: x, y: ctx.floor - h / 2 - t * H * 0.012 * (1 + sway), h: h,
               yaw: p.s * 0.66 * ease + 0.05 * sway * t, pitch: 0.06 * t,
               shade: Math.min(0.50, 0.07 * t + 0.10 * beyond), z: -p.ad });
  }
  return out;
}
)NX2STYLE"},
    {"coverflow",
     R"NX2STYLE({
  "name": "Coverflow",
  "author": "nx2-flow",
  "description": "The side covers turn away from you and close ranks.",
  "native": "coverflow",
  "endless": true
}
)NX2STYLE",
     R"NX2STYLE(// Coverflow (nx2-flow's own style): The side covers turn away from you and close ranks.
// layout(ctx) gives each game drawn: where its middle is, how tall, how it is turned. docs/styles.md has the rest.

// What every one of the menu's flows shares: the places to draw, each game's distance from the selected one, and its hover.
function places(ctx, reach) {
  var out = [], c = Math.round(ctx.position);
  for (var k = -reach; k <= reach; k++) {
    var place = c + k;
    if (!ctx.loop && (place < 0 || place >= ctx.count)) continue;
    var d = place - ctx.position;
    out.push({ place: place, d: d, ad: Math.abs(d), s: d < 0 ? -1 : 1 });
  }
  return out;
}
function bob(ctx, p, H) {
  // the games that are not selected hover, each to its own beat
  var away = Math.min(p.ad, 1);
  return away * H * 0.014 * (1 + Math.sin(ctx.time * 1.7 + p.place * 1.9));
}

function layout(ctx) {
  var H = ctx.caseHeight, W = H * 0.615, out = [];
  var list = places(ctx, ctx.gpu ? 10 : 5);
  for (var i = 0; i < list.length; i++) {
    var p = list[i], t = Math.min(p.ad, 1), beyond = Math.max(0, p.ad - 1);
    var x = ctx.centerX + p.s * W * (1.02 * t + 0.50 * beyond);
    var h = H * (1 - 0.14 * t);
    var yaw = -p.s * 1.15 * t;
    var shade = Math.min(0.60, 0.12 * t + 0.10 * beyond);
    var lift = 0;
    if (x < ctx.x - W || x > ctx.x + ctx.width + W) continue;
    var gap = lift + bob(ctx, p, H);
    out.push({ place: p.place, x: x, y: ctx.floor - gap - h / 2, h: h, yaw: yaw, shade: shade, z: -p.ad });
  }
  return out;
}
)NX2STYLE"},
    {"shelf",
     R"NX2STYLE({
  "name": "Shelf",
  "author": "nx2-flow",
  "description": "Upright cases side by side, the outer ones turned a little towards the middle.",
  "native": "shelf",
  "endless": true
}
)NX2STYLE",
     R"NX2STYLE(// Shelf (nx2-flow's own style): Upright cases side by side, the outer ones turned a little towards the middle.
// layout(ctx) gives each game drawn: where its middle is, how tall, how it is turned. docs/styles.md has the rest.

// What every one of the menu's flows shares: the places to draw, each game's distance from the selected one, and its hover.
function places(ctx, reach) {
  var out = [], c = Math.round(ctx.position);
  for (var k = -reach; k <= reach; k++) {
    var place = c + k;
    if (!ctx.loop && (place < 0 || place >= ctx.count)) continue;
    var d = place - ctx.position;
    out.push({ place: place, d: d, ad: Math.abs(d), s: d < 0 ? -1 : 1 });
  }
  return out;
}
function bob(ctx, p, H) {
  // the games that are not selected hover, each to its own beat
  var away = Math.min(p.ad, 1);
  return away * H * 0.014 * (1 + Math.sin(ctx.time * 1.7 + p.place * 1.9));
}

function layout(ctx) {
  var H = ctx.caseHeight, W = H * 0.615, out = [];
  var list = places(ctx, ctx.gpu ? 10 : 5);
  for (var i = 0; i < list.length; i++) {
    var p = list[i], t = Math.min(p.ad, 1), beyond = Math.max(0, p.ad - 1);
    var x = ctx.centerX + p.s * W * (0.96 * t + 0.70 * beyond);
    var h = H * (1 - 0.20 * t);
    var yaw = -p.s * 0.75 * t;
    var shade = Math.min(0.45, 0.06 * t + 0.10 * beyond);
    var lift = 0;
    if (x < ctx.x - W || x > ctx.x + ctx.width + W) continue;
    var gap = lift + bob(ctx, p, H);
    out.push({ place: p.place, x: x, y: ctx.floor - gap - h / 2, h: h, yaw: yaw, shade: shade, z: -p.ad });
  }
  return out;
}
)NX2STYLE"},
    {"carousel",
     R"NX2STYLE({
  "name": "Carousel",
  "author": "nx2-flow",
  "description": "Flat, shrinking with distance.",
  "native": "carousel",
  "endless": true
}
)NX2STYLE",
     R"NX2STYLE(// Carousel (nx2-flow's own style): Flat, shrinking with distance.
// layout(ctx) gives each game drawn: where its middle is, how tall, how it is turned. docs/styles.md has the rest.

// What every one of the menu's flows shares: the places to draw, each game's distance from the selected one, and its hover.
function places(ctx, reach) {
  var out = [], c = Math.round(ctx.position);
  for (var k = -reach; k <= reach; k++) {
    var place = c + k;
    if (!ctx.loop && (place < 0 || place >= ctx.count)) continue;
    var d = place - ctx.position;
    out.push({ place: place, d: d, ad: Math.abs(d), s: d < 0 ? -1 : 1 });
  }
  return out;
}
function bob(ctx, p, H) {
  // the games that are not selected hover, each to its own beat
  var away = Math.min(p.ad, 1);
  return away * H * 0.014 * (1 + Math.sin(ctx.time * 1.7 + p.place * 1.9));
}

function layout(ctx) {
  var H = ctx.caseHeight, W = H * 0.615, out = [];
  var list = places(ctx, ctx.gpu ? 10 : 5);
  for (var i = 0; i < list.length; i++) {
    var p = list[i], t = Math.min(p.ad, 1), beyond = Math.max(0, p.ad - 1);
    var scale = Math.max(0.42, 1 - 0.20 * p.ad);
    var x = ctx.centerX + p.s * W * (0.94 * t + 0.74 * beyond);
    var h = H * scale;
    var yaw = 0;
    var shade = Math.min(0.55, 0.16 * p.ad);
    var lift = 0;
    if (x < ctx.x - W || x > ctx.x + ctx.width + W) continue;
    var gap = lift + bob(ctx, p, H);
    out.push({ place: p.place, x: x, y: ctx.floor - gap - h / 2, h: h, yaw: yaw, shade: shade, z: -p.ad });
  }
  return out;
}
)NX2STYLE"},
    {"arc",
     R"NX2STYLE({
  "name": "Arc",
  "author": "nx2-flow",
  "description": "Flat, rising towards the sides like the rim of a bowl.",
  "native": "arc",
  "endless": true
}
)NX2STYLE",
     R"NX2STYLE(// Arc (nx2-flow's own style): Flat, rising towards the sides like the rim of a bowl.
// layout(ctx) gives each game drawn: where its middle is, how tall, how it is turned. docs/styles.md has the rest.

// What every one of the menu's flows shares: the places to draw, each game's distance from the selected one, and its hover.
function places(ctx, reach) {
  var out = [], c = Math.round(ctx.position);
  for (var k = -reach; k <= reach; k++) {
    var place = c + k;
    if (!ctx.loop && (place < 0 || place >= ctx.count)) continue;
    var d = place - ctx.position;
    out.push({ place: place, d: d, ad: Math.abs(d), s: d < 0 ? -1 : 1 });
  }
  return out;
}
function bob(ctx, p, H) {
  // the games that are not selected hover, each to its own beat
  var away = Math.min(p.ad, 1);
  return away * H * 0.014 * (1 + Math.sin(ctx.time * 1.7 + p.place * 1.9));
}

function layout(ctx) {
  var H = ctx.caseHeight, W = H * 0.615, out = [];
  var list = places(ctx, ctx.gpu ? 10 : 5);
  for (var i = 0; i < list.length; i++) {
    var p = list[i], t = Math.min(p.ad, 1), beyond = Math.max(0, p.ad - 1);
    var scale = Math.max(0.46, 1 - 0.16 * p.ad);
    var x = ctx.centerX + p.s * W * (0.86 * t + 0.62 * beyond);
    var h = H * scale;
    var yaw = 0;
    var shade = Math.min(0.50, 0.12 * p.ad);
    var lift = H * 0.055 * p.ad * p.ad;
    if (x < ctx.x - W || x > ctx.x + ctx.width + W) continue;
    var gap = lift + bob(ctx, p, H);
    out.push({ place: p.place, x: x, y: ctx.floor - gap - h / 2, h: h, yaw: yaw, shade: shade, z: -p.ad });
  }
  return out;
}
)NX2STYLE"},
    {"stack",
     R"NX2STYLE({
  "name": "Stack",
  "author": "nx2-flow",
  "description": "A fanned hand of cards.",
  "native": "stack",
  "endless": true
}
)NX2STYLE",
     R"NX2STYLE(// Stack (nx2-flow's own style): A fanned hand of cards.
// layout(ctx) gives each game drawn: where its middle is, how tall, how it is turned. docs/styles.md has the rest.

// What every one of the menu's flows shares: the places to draw, each game's distance from the selected one, and its hover.
function places(ctx, reach) {
  var out = [], c = Math.round(ctx.position);
  for (var k = -reach; k <= reach; k++) {
    var place = c + k;
    if (!ctx.loop && (place < 0 || place >= ctx.count)) continue;
    var d = place - ctx.position;
    out.push({ place: place, d: d, ad: Math.abs(d), s: d < 0 ? -1 : 1 });
  }
  return out;
}
function bob(ctx, p, H) {
  // the games that are not selected hover, each to its own beat
  var away = Math.min(p.ad, 1);
  return away * H * 0.014 * (1 + Math.sin(ctx.time * 1.7 + p.place * 1.9));
}

function layout(ctx) {
  var H = ctx.caseHeight, W = H * 0.615, out = [];
  var list = places(ctx, ctx.gpu ? 10 : 5);
  for (var i = 0; i < list.length; i++) {
    var p = list[i], t = Math.min(p.ad, 1), beyond = Math.max(0, p.ad - 1);
    var scale = Math.max(0.50, 1 - 0.10 * p.ad);
    var x = ctx.centerX + p.s * W * (0.46 * t + 0.20 * beyond);
    var h = H * scale;
    var yaw = 0;
    var shade = Math.min(0.70, 0.22 * p.ad);
    var lift = 0;
    if (x < ctx.x - W || x > ctx.x + ctx.width + W) continue;
    var gap = lift + bob(ctx, p, H);
    out.push({ place: p.place, x: x, y: ctx.floor - gap - h / 2, h: h, yaw: yaw, shade: shade, z: -p.ad });
  }
  return out;
}
)NX2STYLE"},
    {"spotlight",
     R"NX2STYLE({
  "name": "Spotlight",
  "author": "nx2-flow",
  "description": "One large case, the rest small along the floor.",
  "native": "spotlight",
  "endless": true
}
)NX2STYLE",
     R"NX2STYLE(// Spotlight (nx2-flow's own style): One large case, the rest small along the floor.
// layout(ctx) gives each game drawn: where its middle is, how tall, how it is turned. docs/styles.md has the rest.

// What every one of the menu's flows shares: the places to draw, each game's distance from the selected one, and its hover.
function places(ctx, reach) {
  var out = [], c = Math.round(ctx.position);
  for (var k = -reach; k <= reach; k++) {
    var place = c + k;
    if (!ctx.loop && (place < 0 || place >= ctx.count)) continue;
    var d = place - ctx.position;
    out.push({ place: place, d: d, ad: Math.abs(d), s: d < 0 ? -1 : 1 });
  }
  return out;
}
function bob(ctx, p, H) {
  // the games that are not selected hover, each to its own beat
  var away = Math.min(p.ad, 1);
  return away * H * 0.014 * (1 + Math.sin(ctx.time * 1.7 + p.place * 1.9));
}

function layout(ctx) {
  var H = ctx.caseHeight, W = H * 0.615, out = [];
  var list = places(ctx, ctx.gpu ? 10 : 5);
  for (var i = 0; i < list.length; i++) {
    var p = list[i], t = Math.min(p.ad, 1), beyond = Math.max(0, p.ad - 1);
    var scale = 1.18 - 0.74 * t;
    var x = ctx.centerX + p.s * W * (1.02 * t + 0.52 * beyond);
    var h = H * scale;
    var yaw = 0;
    var shade = Math.min(0.50, 0.30 * t + 0.05 * beyond);
    var lift = 0;
    if (x < ctx.x - W || x > ctx.x + ctx.width + W) continue;
    var gap = lift + bob(ctx, p, H);
    out.push({ place: p.place, x: x, y: ctx.floor - gap - h / 2, h: h, yaw: yaw, shade: shade, z: -p.ad });
  }
  return out;
}
)NX2STYLE"},
    {"bookshelf",
     R"NX2STYLE({
  "name": "Bookshelf",
  "author": "nx2-flow",
  "description": "A row of spines that never moves aside; the selected game is lifted out and turned to show its front.",
  "native": "bookshelf",
  "endless": true
}
)NX2STYLE",
     R"NX2STYLE(// Bookshelf (nx2-flow's own style): A row of spines that never moves aside; the selected game is lifted out and turned to show its front.
// layout(ctx) gives each game drawn: where its middle is, how tall, how it is turned. docs/styles.md has the rest.

// What every one of the menu's flows shares: the places to draw, each game's distance from the selected one, and its hover.
function places(ctx, reach) {
  var out = [], c = Math.round(ctx.position);
  for (var k = -reach; k <= reach; k++) {
    var place = c + k;
    if (!ctx.loop && (place < 0 || place >= ctx.count)) continue;
    var d = place - ctx.position;
    out.push({ place: place, d: d, ad: Math.abs(d), s: d < 0 ? -1 : 1 });
  }
  return out;
}
function bob(ctx, p, H) {
  // the games that are not selected hover, each to its own beat
  var away = Math.min(p.ad, 1);
  return away * H * 0.014 * (1 + Math.sin(ctx.time * 1.7 + p.place * 1.9));
}

function mix(a, b, t) { return a + (b - a) * t; }
function layout(ctx) {
  var H = ctx.caseHeight, out = [];
  var list = places(ctx, 26);
  var seen = H * 0.80, nearer = 3.4 / (3.4 - 0.615 / 2), thick = seen * 0.105;
  for (var i = 0; i < list.length; i++) {
    var p = list[i], t = Math.min(p.ad, 1), ease = t * t * (3 - 2 * t);
    var sway = Math.sin(ctx.time * 1.2 + p.place * 2.1);
    // in its slot, a spine; out of it, held above the row, its front to the room
    var x = ctx.centerX + p.d * (thick + 3);
    if (x < ctx.x - H || x > ctx.x + ctx.width + H) continue;
    var slotY = ctx.floor - seen / 2, slotH = seen / nearer;
    var outH = H * 0.92, outY = ctx.floor - outH / 2 - seen * 0.42 - H * 0.006 * (1 + sway);
    var k = 1 - ease;
    out.push({ place: p.place, x: x, y: mix(slotY, outY, k), h: mix(slotH, outH, k), yaw: mix(-Math.PI / 2, 0, k),
               shade: mix(Math.min(0.42, 0.04 + 0.012 * p.ad), 0, k), z: -p.ad });
  }
  return out;
}
)NX2STYLE"},
    {"pile",
     R"NX2STYLE({
  "name": "Pile",
  "author": "nx2-flow",
  "description": "Cases lying flat one on another; the selected game is drawn out of the pile and stood up beside it.",
  "native": "pile",
  "endless": false
}
)NX2STYLE",
     R"NX2STYLE(// Pile (nx2-flow's own style): Cases lying flat one on another; the selected game is drawn out of the pile and stood up beside it.
// layout(ctx) gives each game drawn: where its middle is, how tall, how it is turned. docs/styles.md has the rest.

// What every one of the menu's flows shares: the places to draw, each game's distance from the selected one, and its hover.
function places(ctx, reach) {
  var out = [], c = Math.round(ctx.position);
  for (var k = -reach; k <= reach; k++) {
    var place = c + k;
    if (!ctx.loop && (place < 0 || place >= ctx.count)) continue;
    var d = place - ctx.position;
    out.push({ place: place, d: d, ad: Math.abs(d), s: d < 0 ? -1 : 1 });
  }
  return out;
}
function bob(ctx, p, H) {
  // the games that are not selected hover, each to its own beat
  var away = Math.min(p.ad, 1);
  return away * H * 0.014 * (1 + Math.sin(ctx.time * 1.7 + p.place * 1.9));
}

function jitter(i, salt) {
  var h = Math.imul(i, 374761393) + Math.imul(salt, 668265263);
  h = Math.imul(h ^ (h >>> 13), 1274126177);
  return (((h ^ (h >>> 16)) & 0xFFFF) / 65535) * 2 - 1;
}
function mix(a, b, t) { return a + (b - a) * t; }
function layout(ctx) {
  var H = ctx.caseHeight, out = [];
  var list = places(ctx, ctx.gpu ? 14 : 9);
  var len = H * 0.80, thick = len * 0.105;
  for (var i = 0; i < list.length; i++) {
    var p = list[i], t = Math.min(p.ad, 1), ease = t * t * (3 - 2 * t);
    if (p.ad > 0.5 && p.d + 4 < -0.4) continue; // under the floor: the pile goes on, out of sight
    var sway = Math.sin(ctx.time * 1.2 + p.place * 2.1), k = 1 - ease;
    var lyingX = ctx.x + ctx.width * 0.24 + jitter(p.place, 1) * 12;
    var lyingY = ctx.floor - thick / 2 - (p.d + 4) * (thick + 1.5);
    out.push({ place: p.place, x: mix(lyingX, ctx.x + ctx.width * 0.62, k), y: mix(lyingY, ctx.floor - H / 2, k),
               h: mix(len, H, k), yaw: mix(-Math.PI / 2 + jitter(p.place, 2) * 0.05, -0.40 + 0.03 * sway, k),
               roll: mix(-Math.PI / 2, 0, k), pitch: mix(0.17, 0.05, k), shade: mix(Math.min(0.40, 0.04 + 0.03 * p.ad), 0, k),
               reflect: false, z: p.ad < 0.5 ? 1000 : p.place });
  }
  return out;
}
)NX2STYLE"},
    {"channels",
     R"NX2STYLE({
  "name": "Channels",
  "author": "nx2-flow",
  "description": "A white grid of rounded channels, a clock under them: in the manner of a well-known home console's menu of 2006.",
  "endless": false,
  "navigation": {
    "type": "grid",
    "columns": 4
  },
  "theme": "light",
  "colors": {
    "background": "#EEF1F4",
    "text": "#454B52",
    "textDim": "#7D848C",
    "accent": "#33B7EA",
    "surface": "#FFFFFF",
    "surfaceHi": "#FFFFFF",
    "badge": "#D6DBE0",
    "line": "#C8CED4",
    "hintBar": "#E4E8EC"
  },
  "background": [
    {
      "type": "gradient",
      "top": "#F7F8FA",
      "bottom": "#DDE2E7",
      "from": 0,
      "to": 1
    },
    {
      "type": "particles",
      "color": "#C3CDD7",
      "count": 36,
      "size": [
        1.5,
        3
      ],
      "speed": 5
    },
    {
      "type": "gradient",
      "top": "#DDE2E700",
      "bottom": "#C4CBD2",
      "from": 0.8,
      "to": 1
    }
  ],
  "cover": {
    "reflection": false,
    "float": false,
    "case": false,
    "outline": "#33B7EA"
  },
  "text": {
    "header": false,
    "host": false,
    "counter": false,
    "title": {
      "show": true,
      "y": -118,
      "size": 24
    },
    "subtitle": false,
    "clock": {
      "show": true,
      "y": 640,
      "size": 40
    }
  },
  "buttons": {
    "pills": [
      {
        "action": "play",
        "label": "Start"
      },
      {
        "action": "options",
        "label": "Options"
      },
      {
        "action": "start_settings",
        "label": "Before it starts"
      },
      {
        "action": "shelf",
        "label": "Style"
      }
    ],
    "corners": true
  },
  "cursor": {
    "shape": "hand",
    "size": 72,
    "player": true,
    "playerText": "P1",
    "playerColor": "#33B7EA"
  }
}
)NX2STYLE",
     R"NX2STYLE(// Channels (nx2-flow's own style): A white grid of rounded channels, a clock under them: in the manner of a well-known home console's menu of 2006.

// The row a grid shows first: the selected game's row kept in sight, the rows moving smoothly as it changes.
function firstRow(ctx, rows) {
  var lastRow = Math.floor((ctx.count - 1) / ctx.columns);
  var row = ctx.position / ctx.columns;
  return Math.max(0, Math.min(row - Math.floor(rows / 2), Math.max(0, lastRow - rows + 1)));
}

// Channels: four across, three rows in sight; each game a rounded tile with its icon.
function layout(ctx) {
  var cols = ctx.columns, rows = 3, out = [];
  var th = 132, gx = 54, gy = 30;
  var gridW = cols * th * 1.3 + (cols - 1) * gx;
  var x0 = (ctx.screenWidth - gridW) / 2 + th * 1.3 / 2, y0 = 96 + th / 2;
  var first = firstRow(ctx, rows);
  for (var i = 0; i < ctx.count; i++) {
    var row = Math.floor(i / cols), col = i % cols;
    var y = y0 + (row - first) * (th + gy);
    if (y < -th || y > ctx.screenHeight * 0.78) continue;
    var sel = i === ctx.selected;
    var grow = sel ? 1.06 + 0.02 * Math.sin(ctx.time * 3) : 1;
    out.push({ place: i, x: x0 + col * (th * 1.3 + gx), y: y, h: th * grow, aspect: 1.3, depth: 0.03, plain: true,
               art: 'icon', reflect: false, gloss: 0.35, outline: sel, z: sel ? 10 : 0 });
  }
  return out;
}
)NX2STYLE"},
    {"waves",
     R"NX2STYLE({
  "name": "Waves",
  "author": "nx2-flow",
  "description": "A list down the screen over a slowly waving ribbon of light: in the manner of a well-known console's menu of 2006.",
  "endless": false,
  "navigation": {
    "type": "vertical"
  },
  "theme": "dark",
  "colors": {
    "background": "#0A1F4D",
    "text": "#FFFFFF",
    "textDim": "#B9C8E6",
    "accent": "#FFFFFF",
    "onAccent": "#0A1F4D",
    "surface": "#14306A",
    "surfaceHi": "#1D3F84",
    "badge": "#2A4E96",
    "line": "#2F5299",
    "hintBar": "#0A1F4D"
  },
  "background": [
    {
      "type": "gradient",
      "top": "#0B2563",
      "bottom": "#1C58B8",
      "from": 0,
      "to": 1
    },
    {
      "type": "waves",
      "color": "#FFFFFF2E",
      "count": 3,
      "y": 0.58,
      "amplitude": 34,
      "wavelength": 620,
      "speed": 0.35,
      "thickness": 70
    },
    {
      "type": "particles",
      "color": "#FFFFFF",
      "count": 26,
      "size": [
        1,
        2.4
      ],
      "speed": 4,
      "alpha": 0.6
    }
  ],
  "cover": {
    "reflection": false,
    "float": false,
    "case": false
  },
  "text": {
    "header": false,
    "host": false,
    "counter": false,
    "title": false,
    "subtitle": false,
    "clock": {
      "show": true,
      "x": 1150,
      "y": 52,
      "size": 22
    }
  },
  "buttons": {
    "pills": [
      {
        "action": "play",
        "label": "Start"
      },
      {
        "action": "options",
        "label": "Options"
      },
      {
        "action": "shelf",
        "label": "Style"
      }
    ],
    "corners": false
  }
}
)NX2STYLE",
     R"NX2STYLE(// Waves (nx2-flow's own style): A list down the screen over a slowly waving ribbon of light: in the manner of a well-known console's menu of 2006.

// Waves: the games in a column, the selected one larger with its name and maker beside it.
function layout(ctx) {
  var out = [], x = 330, ySel = 300, small = 74, big = 120, step = 92;
  for (var i = 0; i < ctx.count; i++) {
    var d = i - ctx.position, ad = Math.abs(d);
    if (ad > 6) continue;
    var t = Math.min(ad, 1);
    var h = big + (small - big) * t;
    // (a little room round the selected one, which is larger)
    var y = ySel + d * step + (d < 0 ? -1 : 1) * ((big - small) / 2 + 14) * t;
    var alpha = Math.max(0, 1 - ad * 0.17);
    out.push({ place: i, x: x, y: y, h: h, aspect: 1, depth: 0.02, plain: true, art: 'icon', reflect: false,
               shade: Math.min(0.55, 0.12 * ad),
               label: { dx: h / 2 + 26, dy: 6 + (ad < 0.5 ? -8 : 0), size: ad < 0.5 ? 26 : 19, align: 'left', sub: ad < 0.5,
                        alpha: alpha },
               z: -ad });
  }
  return out;
}
)NX2STYLE"},
    {"tiles",
     R"NX2STYLE({
  "name": "Tiles",
  "author": "nx2-flow",
  "description": "A row of square tiles over the selected game's own picture: in the manner of a well-known console's menu of 2013.",
  "endless": false,
  "navigation": {
    "type": "line"
  },
  "theme": "dark",
  "colors": {
    "background": "#0D1A30",
    "text": "#FFFFFF",
    "textDim": "#AEBBD0",
    "accent": "#FFFFFF",
    "onAccent": "#0D1A30",
    "surface": "#18294A",
    "surfaceHi": "#22375F",
    "badge": "#2C4472",
    "line": "#2C4472",
    "hintBar": "#0D1A30"
  },
  "background": [
    {
      "type": "gradient",
      "top": "#0C1A33",
      "bottom": "#1E3A6C",
      "from": 0,
      "to": 1
    },
    {
      "type": "selected",
      "alpha": 0.3,
      "y": 0.4
    },
    {
      "type": "gradient",
      "top": "#0C1A3300",
      "bottom": "#0C1A33",
      "from": 0.45,
      "to": 1
    },
    {
      "type": "glow",
      "color": "#4C8DFF",
      "x": 0.85,
      "y": 0.15,
      "radius": 420,
      "alpha": 0.25,
      "pulse": [
        0.6,
        1,
        6
      ]
    }
  ],
  "cover": {
    "reflection": false,
    "float": false,
    "case": false,
    "outline": "#FFFFFF"
  },
  "text": {
    "header": false,
    "host": false,
    "counter": false,
    "title": false,
    "subtitle": false,
    "clock": {
      "show": true,
      "x": 1150,
      "y": 50,
      "size": 22
    }
  },
  "buttons": {
    "pills": [
      {
        "action": "play",
        "label": "Start"
      },
      {
        "action": "flip",
        "label": "Flip"
      },
      {
        "action": "options",
        "label": "Options"
      },
      {
        "action": "shelf",
        "label": "Style"
      }
    ],
    "corners": true
  }
}
)NX2STYLE",
     R"NX2STYLE(// Tiles (nx2-flow's own style): A row of square tiles over the selected game's own picture: in the manner of a well-known console's menu of 2013.

// Tiles: a row near the top, the selected tile larger and first in line, its name under it.
function layout(ctx) {
  var out = [], small = 150, big = 216, gap = 18, x0 = 150 + big / 2, y = 250;
  for (var i = 0; i < ctx.count; i++) {
    var d = i - ctx.position, ad = Math.abs(d);
    if (d < -1.5 || d > 8) continue;
    var t = Math.min(ad, 1);
    var h = big + (small - big) * t;
    var x = d <= 0 ? x0 + d * (small + gap) : x0 + big / 2 + gap + small / 2 + (d - 1) * (small + gap) - (1 - t) * (big - small) / 2;
    if (d > 0 && d < 1) x = x0 + d * (big / 2 + gap + small / 2);
    out.push({ place: i, x: x, y: y - (h - small) / 2 + (big - small) / 2, h: h, aspect: 1, depth: 0.02, plain: true, art: 'icon',
               reflect: false, outline: ad < 0.5, shade: d < 0 ? 0.5 : 0,
               label: ad < 0.5 ? { dx: -h / 2, dy: h / 2 + 46, size: 30, align: 'left', sub: true } : undefined, z: -ad });
  }
  return out;
}
)NX2STYLE"},
    {"glass",
     R"NX2STYLE({
  "name": "Glass",
  "author": "nx2-flow",
  "description": "Glossy tiles over floating bubbles: in the manner of a well-known console's menu of 2012.",
  "endless": false,
  "navigation": {
    "type": "grid",
    "columns": 5
  },
  "theme": "light",
  "colors": {
    "background": "#EAF4FB",
    "text": "#2E3B47",
    "textDim": "#6B7B8A",
    "accent": "#1FA3E0",
    "surface": "#FFFFFF",
    "surfaceHi": "#FFFFFF",
    "badge": "#CFE3F2",
    "line": "#BCD6EA",
    "hintBar": "#E2EFF8"
  },
  "background": [
    {
      "type": "gradient",
      "top": "#F3F9FD",
      "bottom": "#C6E1F4",
      "from": 0,
      "to": 1
    },
    {
      "type": "bubbles",
      "color": "#FFFFFF",
      "count": 16,
      "size": [
        30,
        110
      ],
      "speed": 16,
      "alpha": 0.7
    },
    {
      "type": "glow",
      "color": "#FFFFFF",
      "x": 0.5,
      "y": -0.1,
      "radius": 700,
      "alpha": 0.6
    }
  ],
  "cover": {
    "reflection": false,
    "float": true,
    "case": false,
    "outline": "#1FA3E0"
  },
  "text": {
    "header": true,
    "host": false,
    "counter": true,
    "title": {
      "show": true,
      "y": -122,
      "size": 26
    },
    "subtitle": {
      "show": true,
      "y": -96,
      "size": 17
    }
  },
  "buttons": {
    "pills": [
      {
        "action": "play",
        "label": "Start"
      },
      {
        "action": "options",
        "label": "Options"
      },
      {
        "action": "start_settings",
        "label": "Before it starts"
      },
      {
        "action": "shelf",
        "label": "Style"
      }
    ],
    "corners": true
  },
  "cursor": {
    "shape": "hand",
    "size": 64,
    "player": true,
    "playerText": "P1",
    "playerColor": "#1FA3E0"
  }
}
)NX2STYLE",
     R"NX2STYLE(// Glass (nx2-flow's own style): Glossy tiles over floating bubbles: in the manner of a well-known console's menu of 2012.

// The row a grid shows first: the selected game's row kept in sight, the rows moving smoothly as it changes.
function firstRow(ctx, rows) {
  var lastRow = Math.floor((ctx.count - 1) / ctx.columns);
  var row = ctx.position / ctx.columns;
  return Math.max(0, Math.min(row - Math.floor(rows / 2), Math.max(0, lastRow - rows + 1)));
}

// Glass: five across, three rows in sight; glossy rounded tiles that bob gently, the selected one ringed.
function layout(ctx) {
  var cols = ctx.columns, rows = 3, out = [];
  var th = 118, gx = 34, gy = 28;
  var gridW = cols * th + (cols - 1) * gx;
  var x0 = (ctx.screenWidth - gridW) / 2 + th / 2, y0 = 112 + th / 2;
  var first = firstRow(ctx, rows);
  for (var i = 0; i < ctx.count; i++) {
    var row = Math.floor(i / cols), col = i % cols;
    var y = y0 + (row - first) * (th + gy);
    if (y < -th || y > ctx.screenHeight * 0.76) continue;
    var sel = i === ctx.selected;
    var bobY = Math.sin(ctx.time * 1.4 + i * 1.3) * 3;
    out.push({ place: i, x: x0 + col * (th + gx), y: y + bobY, h: th * (sel ? 1.10 : 1), aspect: 1, depth: 0.05, plain: true,
               art: 'icon', reflect: false, gloss: 0.9, outline: sel, z: sel ? 10 : 0 });
  }
  return out;
}
)NX2STYLE"},
    {"list",
     R"NX2STYLE({
  "name": "List",
  "author": "nx2-flow",
  "description": "One game a line: its icon, its name, its maker and version.",
  "endless": false,
  "navigation": {
    "type": "vertical"
  },
  "theme": "dark",
  "cover": {
    "reflection": false,
    "float": false,
    "case": false
  },
  "background": [
    {
      "type": "gradient",
      "top": "#1A1C20",
      "bottom": "#24272D",
      "from": 0,
      "to": 1
    }
  ],
  "text": {
    "header": true,
    "host": true,
    "counter": true,
    "title": false,
    "subtitle": false
  }
}
)NX2STYLE",
     R"NX2STYLE(// List (nx2-flow's own style): One game a line: its icon, its name, its maker and version.

// List: a line a game, scrolling to keep the selected one in the middle.
function layout(ctx) {
  var out = [], x = 220, h = 64, step = 80, mid = 300;
  for (var i = 0; i < ctx.count; i++) {
    var d = i - ctx.position;
    var y = mid + d * step;
    if (y < 70 || y > 560) continue;
    var sel = Math.abs(d) < 0.5;
    out.push({ place: i, x: x, y: y, h: sel ? h * 1.12 : h, aspect: 1, depth: 0.02, plain: true, art: 'icon', reflect: false,
               outline: sel, shade: sel ? 0 : 0.25,
               label: { dx: h / 2 + 24, dy: -2, size: 22, align: 'left', sub: true, alpha: sel ? 1 : 0.75 }, z: sel ? 1 : 0 });
  }
  return out;
}
)NX2STYLE"},
    {"grid",
     R"NX2STYLE({
  "name": "Grid",
  "author": "nx2-flow",
  "description": "The covers in rows, six across.",
  "endless": false,
  "navigation": {
    "type": "grid",
    "columns": 6
  },
  "cover": {
    "reflection": false,
    "float": false,
    "case": true
  },
  "text": {
    "header": true,
    "host": true,
    "counter": true
  }
}
)NX2STYLE",
     R"NX2STYLE(// Grid (nx2-flow's own style): The covers in rows, six across.

// The row a grid shows first: the selected game's row kept in sight, the rows moving smoothly as it changes.
function firstRow(ctx, rows) {
  var lastRow = Math.floor((ctx.count - 1) / ctx.columns);
  var row = ctx.position / ctx.columns;
  return Math.max(0, Math.min(row - Math.floor(rows / 2), Math.max(0, lastRow - rows + 1)));
}

// Grid: six cases across, two rows in sight.
function layout(ctx) {
  var cols = ctx.columns, rows = 2, out = [];
  var ch = 220, cw = ch * 0.615, gx = 40, gy = 34;
  var gridW = cols * cw + (cols - 1) * gx;
  var x0 = (ctx.screenWidth - gridW) / 2 + cw / 2, y0 = 84 + ch / 2;
  var first = firstRow(ctx, rows);
  for (var i = 0; i < ctx.count; i++) {
    var row = Math.floor(i / cols), col = i % cols;
    var y = y0 + (row - first) * (ch + gy);
    if (y < -ch || y > ctx.screenHeight * 0.80) continue;
    var sel = i === ctx.selected;
    out.push({ place: i, x: x0 + col * (cw + gx), y: y, h: ch * (sel ? 1.06 : 1), yaw: sel ? 0.12 * Math.sin(ctx.time * 1.5) : 0,
               reflect: false, outline: sel, shade: sel ? 0 : 0.12, z: sel ? 10 : 0 });
  }
  return out;
}
)NX2STYLE"},
};
