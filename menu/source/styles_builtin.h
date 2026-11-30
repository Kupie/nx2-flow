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
};
