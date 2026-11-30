// Bookshelf (nx2-flow's own style): A row of spines that never moves aside; the selected game is lifted out and turned to show its front.
// layout(ctx) gives each game drawn: where its middle is, how tall, how it is turned. docs/wiki/Styles.md has the rest.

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
