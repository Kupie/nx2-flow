// Cards (nx2-flow's own style): A grid of cards, three across: each game's icon, its name, maker, version, size, what it is and its saved data.

// The row a grid shows first: the selected game's row kept in sight, the rows moving smoothly as it changes.
function firstRow(ctx, rows) {
  var lastRow = Math.floor((ctx.count - 1) / ctx.columns);
  var row = ctx.position / ctx.columns;
  return Math.max(0, Math.min(row - Math.floor(rows / 2), Math.max(0, lastRow - rows + 1)));
}

// Cards: three across, three rows in sight; a card a game: its icon on the left, its facts beside it.
function layout(ctx) {
  var cols = ctx.columns, rows = 3, out = [];
  var cw = 376, chh = 150, gx = 22, gy = 20, icon = 112, top = 82;
  var x0 = (ctx.screenWidth - (cols * cw + (cols - 1) * gx)) / 2 + cw / 2;
  var first = firstRow(ctx, rows);
  for (var i = 0; i < ctx.count; i++) {
    var row = Math.floor(i / cols), col = i % cols;
    var x = x0 + col * (cw + gx), y = top + chh / 2 + (row - first) * (chh + gy);
    if (y < -chh || y > 600) continue;
    var sel = i === ctx.selected;
    var panel = sel ? { pad: 1, radius: 18, top: '#323844', bottom: '#2A2F39' } : { pad: 1, radius: 18, top: '#252A33', bottom: '#1F232B' };
    out.push({ empty: true, place: i, x: x, y: y, h: chh, aspect: cw / chh, plate: panel, outline: sel, z: sel ? 10 : 0,
               label: { dx: -cw / 2 + icon + 40, dy: -chh / 2 + 42, size: 21, align: 'left', width: cw - icon - 60,
                        fields: ['line', 'kind', 'slot'], lineSize: 15 } });
    out.push({ place: i, x: x - cw / 2 + 18 + icon / 2, y: y, h: icon, aspect: 1, depth: 0, plain: true, radius: 0.12,
               art: 'icon', reflect: false, z: sel ? 11 : 1 });
  }
  return out;
}
