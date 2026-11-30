// Pastel (nx2-flow's own style): Light tiles in white frames on pages, soft shapes drifting behind, the buttons down both sides and the time and battery in boxes of their own: a style that places its own buttons and boxes (style.json's panels and buttons.items).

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

// Pastel: pages of five by three tiles in white frames; empty places stay as faint frames; dots for the pages.
function layout(ctx) {
  var out = [];
  if (!ctx.slots) return out;
  var cellW = 170, cellH = 166, th = 134, top = 112;
  var frame = { pad: 8, radius: 28, top: '#FFFFFF', bottom: '#F2F3FA' };
  for (var i = 0; i < ctx.slots.length; i++) {
    var p = placeOf(ctx, i, cellW, cellH, top);
    if (p.x < -cellW || p.x > ctx.screenWidth + cellW) continue;
    var g = ctx.slots[i], sel = i === ctx.selectedSlot;
    if (g < 0) {
      out.push({ empty: true, place: -1, slot: i, x: p.x, y: p.y, h: th, aspect: 1,
                 plate: { pad: 8, radius: 28, top: '#FFFFFF70', bottom: '#FFFFFF40' }, outline: sel && ctx.carrying < 0, z: 0 });
      continue;
    }
    out.push({ place: g, slot: i, x: p.x, y: p.y, h: th, aspect: 1, depth: 0, plain: true, radius: 0.16, art: 'icon', reflect: false,
               outline: sel && ctx.carrying < 0, plate: frame, z: sel ? 10 : 0 });
  }
  if (ctx.carrying >= 0) {
    var q = placeOf(ctx, ctx.selectedSlot, cellW, cellH, top);
    out.push({ place: ctx.carrying, x: q.x, y: q.y - 10 + 4 * Math.sin(ctx.time * 5), h: th * 1.12, aspect: 1, depth: 0,
               plain: true, radius: 0.16, art: 'icon', reflect: false, outline: true, plate: frame, z: 100 });
  }
  pageDots(ctx, out, 698, '#C3C7DD', '#2FA84F');
  return out;
}
