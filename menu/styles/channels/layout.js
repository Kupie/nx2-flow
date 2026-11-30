// Channels (nx2-flow's own style): A white grid of rounded channels, a clock under them: in the manner of a well-known home console's menu of 2006.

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
