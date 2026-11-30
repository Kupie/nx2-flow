// Boxes (nx2-flow's own style): A grid of near-square boxes, five across, going down without pages: in each, the game's picture and under it its name, maker, version and what it is.

// The row a grid shows first: the selected game's row kept in sight, the rows moving smoothly as it changes.
function firstRow(ctx, rows) {
  var lastRow = Math.floor((ctx.count - 1) / ctx.columns);
  var row = ctx.position / ctx.columns;
  return Math.max(0, Math.min(row - Math.floor(rows / 2), Math.max(0, lastRow - rows + 1)));
}

// Boxes: five across, two rows and a half in sight, going down without pages; in each box the game's picture, and under
// it, in the box, its facts.
function layout(ctx) {
  var cols = ctx.columns, rows = 2, out = [];
  var bw = 214, bh = 238, gx = 18, gy = 20, pic = 132, top = 74;
  var x0 = (ctx.screenWidth - (cols * bw + (cols - 1) * gx)) / 2 + bw / 2;
  var first = firstRow(ctx, rows);
  for (var i = 0; i < ctx.count; i++) {
    var row = Math.floor(i / cols), col = i % cols;
    var x = x0 + col * (bw + gx), y = top + bh / 2 + (row - first) * (bh + gy);
    if (y < -bh || y > 700) continue;
    var sel = i === ctx.selected;
    var grow = sel ? 1.04 : 1;
    var box = sel ? { pad: 1, radius: 18, top: '#FFFFFF', bottom: '#F3F6FA' } : { pad: 1, radius: 18, top: '#FCFDFE', bottom: '#F0F2F5' };
    out.push({ empty: true, place: i, x: x, y: y, h: bh * grow, aspect: bw / bh, plate: box, outline: sel, z: sel ? 10 : 0,
               label: { dx: 0, dy: pic / 2 - 8, size: 17, align: 'center', width: bw - 24, sub: false, fields: ['publisher', 'version', 'kind'], lineSize: 13 } });
    out.push({ place: i, x: x, y: y - bh / 2 + 16 + pic / 2 * grow, h: pic * grow, aspect: 1, depth: 0, plain: true, radius: 0.12,
               art: 'icon', crop: true, reflect: false, z: sel ? 11 : 1 });
  }
  return out;
}
