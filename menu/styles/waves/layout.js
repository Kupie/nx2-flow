// Waves (nx2-flow's own style): A list down the screen over a slowly waving ribbon of light: in the manner of a well-known console's menu of 2006.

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
