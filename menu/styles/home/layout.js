// Home (nx2-flow's own style): A row of square tiles, a ring round the chosen one and its name over it, round buttons under them, the time and the battery at the top: in the manner of this console's own HOME menu.

// Home: one row of square tiles from the left, the row moving on once the chosen one is near its right end; the chosen one
// ringed, its name over it in the accent's colour.
function layout(ctx) {
  var out = [], tile = 176, gap = 12, left = 92, y = 318, shown = 6;
  var scroll = Math.max(0, Math.min(ctx.position - (shown - 2), ctx.count - shown));
  for (var i = 0; i < ctx.count; i++) {
    var x = left + tile / 2 + (i - scroll) * (tile + gap);
    if (x < -tile || x > ctx.screenWidth + tile) continue;
    var sel = i === ctx.selected;
    out.push({ place: i, x: x, y: y, h: tile, aspect: 1, depth: 0.01, plain: true, radius: 0.0, art: 'icon', reflect: false,
               outline: sel, z: sel ? 1 : 0,
               label: sel ? { dx: -tile / 2, dy: -tile / 2 - 22, size: 24, align: 'left', accent: true } : undefined });
  }
  return out;
}
