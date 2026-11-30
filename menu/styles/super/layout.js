// Super (nx2-flow's own style): Wide grey cartridges in a row over a moving lavender check, purple words in pixels: the home menu a 16-bit console of 1990 might have had.

// Super: wide cartridges in a row, the chosen one in the middle, larger and lifted, the others smaller to the sides.
function layout(ctx) {
  var out = [], c = Math.round(ctx.position);
  for (var k = -5; k <= 5; k++) {
    var place = c + k;
    if (!ctx.loop && (place < 0 || place >= ctx.count)) continue;
    var d = place - ctx.position, ad = Math.abs(d), t = Math.min(ad, 1);
    var tall = 150 - 46 * t;
    var x = ctx.centerX + d * 250;
    if (x < -260 || x > ctx.screenWidth + 260) continue;
    var y = 330 - 26 * (1 - t) + 4 * Math.sin(ctx.time * 2 + place);
    // (the style's own model, "snes" in style.json: a wide grey cartridge, its picture on the label)
    out.push({ place: place, x: x, y: y, h: tall, model: 'snes', aspect: 1.42, outline: ad < 0.5, art: 'icon', reflect: false,
               yaw: -d * 0.22 + (ad < 0.5 ? 0.12 * Math.sin(ctx.time * 1.2) : 0), pitch: -0.10,
               shade: Math.min(0.35, 0.12 * ad), z: -ad });
  }
  return out;
}
