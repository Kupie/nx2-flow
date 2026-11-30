// Cartridges (nx2-flow's own style): Grey cartridges on black, a blinking PUSH START and big pixels: the home menu an 8-bit console of 1985 might have had.

// The row a grid shows first: the selected game's row kept in sight, the rows moving smoothly as it changes.
function firstRow(ctx, rows) {
  var lastRow = Math.floor((ctx.count - 1) / ctx.columns);
  var row = ctx.position / ctx.columns;
  return Math.max(0, Math.min(row - Math.floor(rows / 2), Math.max(0, lastRow - rows + 1)));
}

// Cartridges: five across, three rows; each game a grey cartridge (the style's own model, "nes" in style.json) with its
// picture on the label; the chosen one hops and turns a little.
function layout(ctx) {
  var cols = ctx.columns, rows = 3, out = [];
  var cw = 200, ch = 158, tall = 132, top = 96;
  var x0 = (ctx.screenWidth - cols * cw) / 2 + cw / 2;
  var first = firstRow(ctx, rows);
  for (var i = 0; i < ctx.count; i++) {
    var row = Math.floor(i / cols), col = i % cols;
    var y = top + ch / 2 + (row - first) * ch;
    if (y < -ch || y > ctx.screenHeight * 0.80) continue;
    var sel = i === ctx.selected;
    var hop = sel ? Math.abs(Math.sin(ctx.time * 6)) * 6 : 0;
    out.push({ place: i, x: x0 + col * cw, y: y - hop, h: tall * (sel ? 1.06 : 1), model: 'nes', aspect: 0.86, outline: sel,
               art: 'icon', reflect: false,
               yaw: sel ? 0.25 * Math.sin(ctx.time * 1.5) : 0.08, pitch: -0.08, z: sel ? 10 : 0 });
  }
  return out;
}
