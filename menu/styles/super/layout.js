// Super (nx2-flow's own style): Wide grey cartridges in a row over a moving lavender check, purple words in pixels: the home menu a 16-bit console of 1990 might have had.

// Super: wide cartridges in a row, the chosen one in the middle, larger and lifted, the others smaller to the sides.
function layout(ctx) {
  var out = [], c = Math.round(ctx.position);
  for (var k = -5; k <= 5; k++) {
    var place = c + k;
    if (!ctx.loop && (place < 0 || place >= ctx.count)) continue;
    var d = place - ctx.position, ad = Math.abs(d), t = Math.min(ad, 1);
    var label = 110 - 34 * t;
    var x = ctx.centerX + d * 230 - (d < 0 ? -1 : 1) * 0;
    if (x < -200 || x > ctx.screenWidth + 200) continue;
    var y = 330 - 26 * (1 - t) + 4 * Math.sin(ctx.time * 2 + place);
    out.push({ place: place, x: x, y: y, h: label, aspect: 1, depth: 0, plain: true, radius: 0, art: 'icon', reflect: false,
               shade: Math.min(0.35, 0.12 * ad), outline: ad < 0.5,
               plate: { padX: label * 0.62, padY: label * 0.30, radius: 10, top: '#C8C8D0', bottom: '#8C8C98' }, z: -ad });
  }
  return out;
}
