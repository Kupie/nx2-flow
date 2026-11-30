// Details (nx2-flow's own style): A list of wide rows: each game's icon, name and maker on the left, what it is, its size and saved data on the right.

// Details: a row a game across the screen, six in sight, the chosen one lit and ringed.
function layout(ctx) {
  var out = [], rw = 1120, rh = 74, step = 84, icon = 58, top = 96;
  var first = Math.max(0, Math.min(ctx.position - 2.5, ctx.count - 6));
  var cx = ctx.screenWidth / 2;
  for (var i = 0; i < ctx.count; i++) {
    var y = top + rh / 2 + (i - first) * step;
    if (y < 60 || y > 600) continue;
    var sel = i === ctx.selected;
    var panel = sel ? { pad: 1, radius: 14, top: '#323844', bottom: '#2A2F39' } : { pad: 1, radius: 14, top: '#20242C', bottom: '#1C2027' };
    out.push({ empty: true, place: i, x: cx, y: y, h: rh, aspect: rw / rh, plate: panel, outline: sel, z: sel ? 10 : 0,
               label: { dx: -rw / 2 + icon + 44, dy: -4, size: 21, align: 'left', width: 560, fields: ['publisher'], lineSize: 15 } });
    out.push({ place: i, x: cx - rw / 2 + 16 + icon / 2, y: y, h: icon, aspect: 1, depth: 0, plain: true, radius: 0.12,
               art: 'icon', reflect: false, z: sel ? 11 : 1 });
    // (the facts on the right, a column of their own)
    out.push({ empty: true, place: i, x: cx + rw / 2 - 26, y: y, h: 1, aspect: 1, z: 12,
               label: { dx: 0, dy: -14, size: 15, align: 'right', title: false, width: 420, fields: ['kind', 'line', 'slot'],
                        lineSize: 14 } });
  }
  return out;
}
