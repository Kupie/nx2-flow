// Pixel List (nx2-flow's own style): A list in big white letters on blue, as a game's own menu of 1987 was: the home menu an 8-bit console might have had.

// Pixel List: a line a game, the chosen one in the accent's colour and ringed, six lines in sight.
function layout(ctx) {
  var out = [], x = 300, h = 48, step = 66, mid = 320;
  var first = Math.max(0, Math.min(ctx.position - 2.5, ctx.count - 6));
  for (var i = 0; i < ctx.count; i++) {
    var y = mid - 2.5 * step + (i - first) * step;
    if (y < 100 || y > 600) continue;
    var sel = i === ctx.selected;
    out.push({ place: i, x: x, y: y, h: h, aspect: 1, depth: 0, plain: true, radius: 0, art: 'icon', reflect: false,
               outline: sel, z: sel ? 1 : 0,
               label: { dx: h / 2 + 28, dy: 12, size: 27, align: 'left', accent: sel } });
  }
  return out;
}
