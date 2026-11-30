// Channels (nx2-flow's own style): Four by three channels in grey frames on fine white lines, a curved bar with the clock and two round buttons: in the manner of a well-known home console's menu of 2006.

// An arranged style's places (style.json's "arrange"): pages side by side, each a grid; a place's middle on the screen.
function placeOf(ctx, i, cellW, cellH, top) {
  var cols = ctx.pageColumns, pp = cols * ctx.pageRows;
  var page = Math.floor(i / pp), k = i % pp, r = Math.floor(k / cols), c = k % cols;
  var x = (ctx.screenWidth - cols * cellW) / 2 + cellW / 2 + c * cellW + (page - ctx.page) * ctx.screenWidth;
  return { x: x, y: top + cellH / 2 + r * cellH, page: page };
}
// A dot for each page under the grid, the page shown brighter.
function pageDots(ctx, out, y, color, colorOn) {
  var pp = ctx.pageColumns * ctx.pageRows, pages = Math.ceil(ctx.slots.length / pp), cur = Math.round(ctx.page);
  for (var p = 0; p < pages; p++) {
    var c = p === cur ? colorOn : color;
    out.push({ empty: true, place: -1, x: ctx.screenWidth / 2 + (p - (pages - 1) / 2) * 24, y: y, h: 8, aspect: 1,
               plate: { pad: 3, radius: 7, top: c, bottom: c }, z: 50 });
  }
}

// Channels: pages of four by three channels. Each is a wide grey frame with the game's picture filling it (its middle,
// "crop"); an empty place is a bare frame. Hold A on a game to move it to another place (another page too: past the edge).
function layout(ctx) {
  var out = [];
  if (!ctx.slots) return out;
  var cellW = 286, cellH = 150, th = 118, top = 52, wide = 1.84;
  for (var i = 0; i < ctx.slots.length; i++) {
    var p = placeOf(ctx, i, cellW, cellH, top);
    if (p.x < -cellW || p.x > ctx.screenWidth + cellW) continue;
    var g = ctx.slots[i], sel = i === ctx.selectedSlot;
    if (g < 0) {
      out.push({ empty: true, place: -1, slot: i, x: p.x, y: p.y, h: th, aspect: wide,
                 plate: { pad: 5, radius: 20, top: '#E4E6E9', bottom: '#D6D9DD' }, outline: sel && ctx.carrying < 0, z: 0 });
      continue;
    }
    var grow = sel ? 1.06 : 1;
    out.push({ place: g, slot: i, x: p.x, y: p.y, h: th * grow, aspect: wide, depth: 0.01, plain: true, radius: 0.13, art: 'icon',
               crop: true, reflect: false, gloss: 0.18, outline: sel && ctx.carrying < 0,
               plate: { pad: 5 * grow, radius: 20, top: '#C9CED3', bottom: '#AEB4BA' }, z: sel ? 10 : 0 });
  }
  if (ctx.carrying >= 0) {
    // the channel being moved, held above the place it would go to
    var q = placeOf(ctx, ctx.selectedSlot, cellW, cellH, top);
    out.push({ place: ctx.carrying, x: q.x, y: q.y - 10 + 4 * Math.sin(ctx.time * 5), h: th * 1.12, aspect: wide, depth: 0.01,
               plain: true, radius: 0.13, art: 'icon', crop: true, reflect: false, outline: true,
               plate: { pad: 6, radius: 22, top: '#C9CED3', bottom: '#AEB4BA' }, z: 100 });
  }
  return out;
}
