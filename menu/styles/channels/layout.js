// Channels (nx2-flow's own style): A white grid of rounded channels, a clock under them: in the manner of a well-known home console's menu of 2006.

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

// Channels: pages of four by three places, each a wide white frame round a game's icon; empty places stay as frames.
// Hold A on a game to move it to another place (another page too: left and right past the edge).
function layout(ctx) {
  var out = [];
  if (!ctx.slots) return out;
  var cellW = 272, cellH = 142, th = 96, top = 74;
  for (var i = 0; i < ctx.slots.length; i++) {
    var p = placeOf(ctx, i, cellW, cellH, top);
    if (p.x < -cellW || p.x > ctx.screenWidth + cellW) continue;
    var g = ctx.slots[i], sel = i === ctx.selectedSlot;
    if (g < 0) {
      out.push({ empty: true, place: -1, slot: i, x: p.x, y: p.y, h: th, aspect: 1,
                 plate: { padX: 78, padY: 16, radius: 24, top: '#FFFFFF8C', bottom: '#E3E8EC8C' }, outline: sel && ctx.carrying < 0, z: 0 });
      continue;
    }
    var grow = sel ? 1.05 + 0.02 * Math.sin(ctx.time * 3) : 1;
    out.push({ place: g, slot: i, x: p.x, y: p.y, h: th * grow, aspect: 1, depth: 0.02, plain: true, radius: 0.12, art: 'icon',
               reflect: false, gloss: 0.25, outline: sel && ctx.carrying < 0,
               plate: { padX: 78 * grow, padY: 16 * grow, radius: 24, top: '#FFFFFF', bottom: '#E6EAEE' }, z: sel ? 10 : 0 });
  }
  if (ctx.carrying >= 0) {
    // the game being moved, held above the place it would go to
    var q = placeOf(ctx, ctx.selectedSlot, cellW, cellH, top);
    out.push({ place: ctx.carrying, x: q.x, y: q.y - 10 + 4 * Math.sin(ctx.time * 5), h: th * 1.15, aspect: 1, depth: 0.02,
               plain: true, radius: 0.12, art: 'icon', reflect: false, outline: true,
               plate: { padX: 90, padY: 20, radius: 26, top: '#FFFFFF', bottom: '#DCE3E8' }, z: 100 });
  }
  pageDots(ctx, out, 540, '#B9C2CA', '#33B7EA');
  return out;
}
