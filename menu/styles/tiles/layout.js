// Tiles (nx2-flow's own style): A row of square tiles over the selected game's own picture: in the manner of a well-known console's menu of 2013.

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
