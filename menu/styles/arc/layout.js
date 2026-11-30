// Arc (nx2-flow's own style): Flat, rising towards the sides like the rim of a bowl.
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
