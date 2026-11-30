// Grid (nx2-flow's own style): The covers in rows, six across.

// The row a grid shows first: the selected game's row kept in sight, the rows moving smoothly as it changes.
function firstRow(ctx, rows) {
  var lastRow = Math.floor((ctx.count - 1) / ctx.columns);
  var row = ctx.position / ctx.columns;
  return Math.max(0, Math.min(row - Math.floor(rows / 2), Math.max(0, lastRow - rows + 1)));
}

// Grid: six cases across, two rows in sight.
function layout(ctx) {
  var cols = ctx.columns, rows = 2, out = [];
  var ch = 220, cw = ch * 0.615, gx = 40, gy = 34;
  var gridW = cols * cw + (cols - 1) * gx;
  var x0 = (ctx.screenWidth - gridW) / 2 + cw / 2, y0 = 84 + ch / 2;
  var first = firstRow(ctx, rows);
  for (var i = 0; i < ctx.count; i++) {
    var row = Math.floor(i / cols), col = i % cols;
    var y = y0 + (row - first) * (ch + gy);
    if (y < -ch || y > ctx.screenHeight * 0.80) continue;
    var sel = i === ctx.selected;
    out.push({ place: i, x: x0 + col * (cw + gx), y: y, h: ch * (sel ? 1.06 : 1), yaw: sel ? 0.12 * Math.sin(ctx.time * 1.5) : 0,
               reflect: false, outline: sel, shade: sel ? 0 : 0.12, z: sel ? 10 : 0 });
  }
  return out;
}
