// Glass (nx2-flow's own style): Glossy tiles over floating bubbles: in the manner of a well-known console's menu of 2012.

// The row a grid shows first: the selected game's row kept in sight, the rows moving smoothly as it changes.
function firstRow(ctx, rows) {
  var lastRow = Math.floor((ctx.count - 1) / ctx.columns);
  var row = ctx.position / ctx.columns;
  return Math.max(0, Math.min(row - Math.floor(rows / 2), Math.max(0, lastRow - rows + 1)));
}

// Glass: five across, three rows in sight; glossy rounded tiles that bob gently, the selected one ringed.
function layout(ctx) {
  var cols = ctx.columns, rows = 3, out = [];
  var th = 118, gx = 34, gy = 28;
  var gridW = cols * th + (cols - 1) * gx;
  var x0 = (ctx.screenWidth - gridW) / 2 + th / 2, y0 = 112 + th / 2;
  var first = firstRow(ctx, rows);
  for (var i = 0; i < ctx.count; i++) {
    var row = Math.floor(i / cols), col = i % cols;
    var y = y0 + (row - first) * (th + gy);
    if (y < -th || y > ctx.screenHeight * 0.76) continue;
    var sel = i === ctx.selected;
    var bobY = Math.sin(ctx.time * 1.4 + i * 1.3) * 3;
    out.push({ place: i, x: x0 + col * (th + gx), y: y + bobY, h: th * (sel ? 1.10 : 1), aspect: 1, depth: 0.05, plain: true,
               art: 'icon', reflect: false, gloss: 0.9, outline: sel, z: sel ? 10 : 0 });
  }
  return out;
}
