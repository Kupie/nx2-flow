// Showcase (nx2-flow's own style): The chosen game large on the left, everything known of it on the right, the rest in a strip below.

// Showcase: the chosen game as a case, turning a little, its facts beside it; a strip of every game's icon below.
function layout(ctx) {
  var out = [], sel = ctx.selected;
  if (sel >= 0 && sel < ctx.count) {
    out.push({ place: sel, x: 300, y: 300, h: 360, yaw: 0.22 * Math.sin(ctx.time * 0.6), z: 10, reflect: false });
    out.push({ empty: true, place: sel, x: 560, y: 150, h: 1, aspect: 1, z: 11,
               label: { dx: 0, dy: 0, size: 34, align: 'left', width: 640,
                        fields: ['publisher', 'version', 'size', 'kind', 'id', 'slot', 'start', 'error'], lineSize: 19 } });
  }
  var strip = 64, gap = 12, y = 560;
  var first = Math.max(0, Math.min(ctx.position - 7, ctx.count - 16));
  for (var i = 0; i < ctx.count; i++) {
    var x = 64 + strip / 2 + (i - first) * (strip + gap);
    if (x < -strip || x > ctx.screenWidth + strip) continue;
    var on = i === sel;
    out.push({ place: i, x: x, y: y - (on ? 6 : 0), h: on ? strip * 1.15 : strip, aspect: 1, depth: 0, plain: true, radius: 0.14,
               art: 'icon', reflect: false, shade: on ? 0 : 0.35, outline: on, z: on ? 21 : 20 });
  }
  return out;
}
