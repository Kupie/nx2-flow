// List (nx2-flow's own style): One game a line: its icon, its name, its maker and version.

// List: a line a game, scrolling to keep the selected one in the middle.
function layout(ctx) {
  var out = [], x = 220, h = 64, step = 80, mid = 300;
  for (var i = 0; i < ctx.count; i++) {
    var d = i - ctx.position;
    var y = mid + d * step;
    if (y < 70 || y > 560) continue;
    var sel = Math.abs(d) < 0.5;
    out.push({ place: i, x: x, y: y, h: sel ? h * 1.12 : h, aspect: 1, depth: 0.02, plain: true, art: 'icon', reflect: false,
               outline: sel, shade: sel ? 0 : 0.25,
               label: { dx: h / 2 + 24, dy: -2, size: 22, align: 'left', sub: true, alpha: sel ? 1 : 0.75 }, z: sel ? 1 : 0 });
  }
  return out;
}
