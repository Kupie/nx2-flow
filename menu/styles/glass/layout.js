// Glass (nx2-flow's own style): Five by three tiles with white glassy edges on a faint grid, a white top bar and a row of round buttons below: in the manner of a well-known console's menu of 2012.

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

// Glass: pages of five by three tiles, each the game's picture in a white glassy edge; empty places are faint glass.
// Hold A on a game to move it to another place (another page too: past the edge).
function layout(ctx) {
  var out = [];
  if (!ctx.slots) return out;
  var cellW = 196, cellH = 168, th = 132, top = 82;
  var edge = { pad: 6, radius: 22, top: '#FFFFFF', bottom: '#EEF2F5' };
  for (var i = 0; i < ctx.slots.length; i++) {
    var p = placeOf(ctx, i, cellW, cellH, top);
    if (p.x < -cellW || p.x > ctx.screenWidth + cellW) continue;
    var g = ctx.slots[i], sel = i === ctx.selectedSlot;
    if (g < 0) {
      out.push({ empty: true, place: -1, slot: i, x: p.x, y: p.y, h: th, aspect: 1,
                 plate: { pad: 6, radius: 22, top: '#FFFFFF70', bottom: '#FFFFFF38' }, outline: sel && ctx.carrying < 0, z: 0 });
      continue;
    }
    var grow = sel ? 1.07 : 1;
    out.push({ place: g, slot: i, x: p.x, y: p.y, h: th * grow, aspect: 1, depth: 0.03, plain: true, radius: 0.13, crop: true,
               art: 'icon', reflect: false, gloss: 0.55, outline: sel && ctx.carrying < 0, plate: edge, z: sel ? 10 : 0 });
  }
  if (ctx.carrying >= 0) {
    var q = placeOf(ctx, ctx.selectedSlot, cellW, cellH, top);
    out.push({ place: ctx.carrying, x: q.x, y: q.y - 12 + 4 * Math.sin(ctx.time * 5), h: th * 1.14, aspect: 1, depth: 0.03,
               plain: true, radius: 0.13, crop: true, art: 'icon', reflect: false, gloss: 0.55, outline: true, plate: edge, z: 100 });
  }
  pageDots(ctx, out, 596, '#B8C1CA', '#1FB2EE');
  return out;
}
