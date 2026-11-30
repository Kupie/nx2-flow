# SPDX-License-Identifier: GPL-2.0-or-later
"""Writes the styles added in 0.4 (styles/<id>/): menus inspired by well-known consoles' own, made here from nothing but
shapes and colours (no picture, logo, sound or font of anyone's), a detailed list and a grid of covers. Edited by hand
afterwards; kept for how they were made."""
import json
import os

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'styles')

GRID_HELPERS = '''
// The row a grid shows first: the selected game's row kept in sight, the rows moving smoothly as it changes.
function firstRow(ctx, rows) {
  var lastRow = Math.floor((ctx.count - 1) / ctx.columns);
  var row = ctx.position / ctx.columns;
  return Math.max(0, Math.min(row - Math.floor(rows / 2), Math.max(0, lastRow - rows + 1)));
}
'''

STYLES = {}

STYLES['channels'] = ({
    'name': 'Channels',
    'author': 'nx2-flow',
    'description': 'A white grid of rounded channels, a clock under them: in the manner of a well-known home console\'s menu of 2006.',
    'endless': False,
    'navigation': {'type': 'grid', 'columns': 4},
    'theme': 'light',
    'colors': {'background': '#EEF1F4', 'text': '#454B52', 'textDim': '#7D848C', 'accent': '#33B7EA', 'surface': '#FFFFFF',
               'surfaceHi': '#FFFFFF', 'badge': '#D6DBE0', 'line': '#C8CED4', 'hintBar': '#E4E8EC'},
    'background': [
        {'type': 'gradient', 'top': '#F7F8FA', 'bottom': '#DDE2E7', 'from': 0, 'to': 1},
        {'type': 'particles', 'color': '#C3CDD7', 'count': 36, 'size': [1.5, 3], 'speed': 5},
        {'type': 'gradient', 'top': '#DDE2E700', 'bottom': '#C4CBD2', 'from': 0.80, 'to': 1},
    ],
    'cover': {'reflection': False, 'float': False, 'case': False, 'outline': '#33B7EA'},
    'text': {'header': False, 'host': False, 'counter': False, 'title': {'show': True, 'y': -118, 'size': 24}, 'subtitle': False,
             'clock': {'show': True, 'y': 640, 'size': 40}},
    'buttons': {'pills': [{'action': 'play', 'label': 'Start'}, {'action': 'options', 'label': 'Options'},
                          {'action': 'start_settings', 'label': 'Before it starts'}, {'action': 'shelf', 'label': 'Style'}],
                'corners': True},
    'cursor': {'shape': 'hand', 'size': 72, 'player': True, 'playerText': 'P1', 'playerColor': '#33B7EA'},
}, GRID_HELPERS + '''
// Channels: four across, three rows in sight; each game a rounded tile with its icon.
function layout(ctx) {
  var cols = ctx.columns, rows = 3, out = [];
  var th = 132, gx = 54, gy = 30;
  var gridW = cols * th * 1.3 + (cols - 1) * gx;
  var x0 = (ctx.screenWidth - gridW) / 2 + th * 1.3 / 2, y0 = 96 + th / 2;
  var first = firstRow(ctx, rows);
  for (var i = 0; i < ctx.count; i++) {
    var row = Math.floor(i / cols), col = i % cols;
    var y = y0 + (row - first) * (th + gy);
    if (y < -th || y > ctx.screenHeight * 0.78) continue;
    var sel = i === ctx.selected;
    var grow = sel ? 1.06 + 0.02 * Math.sin(ctx.time * 3) : 1;
    out.push({ place: i, x: x0 + col * (th * 1.3 + gx), y: y, h: th * grow, aspect: 1.3, depth: 0.03, plain: true,
               art: 'icon', reflect: false, gloss: 0.35, outline: sel, z: sel ? 10 : 0 });
  }
  return out;
}
''')

STYLES['waves'] = ({
    'name': 'Waves',
    'author': 'nx2-flow',
    'description': 'A list down the screen over a slowly waving ribbon of light: in the manner of a well-known console\'s menu of 2006.',
    'endless': False,
    'navigation': {'type': 'vertical'},
    'theme': 'dark',
    'colors': {'background': '#0A1F4D', 'text': '#FFFFFF', 'textDim': '#B9C8E6', 'accent': '#FFFFFF', 'onAccent': '#0A1F4D',
               'surface': '#14306A', 'surfaceHi': '#1D3F84', 'badge': '#2A4E96', 'line': '#2F5299', 'hintBar': '#0A1F4D'},
    'background': [
        {'type': 'gradient', 'top': '#0B2563', 'bottom': '#1C58B8', 'from': 0, 'to': 1},
        {'type': 'waves', 'color': '#FFFFFF2E', 'count': 3, 'y': 0.58, 'amplitude': 34, 'wavelength': 620, 'speed': 0.35,
         'thickness': 70},
        {'type': 'particles', 'color': '#FFFFFF', 'count': 26, 'size': [1, 2.4], 'speed': 4, 'alpha': 0.6},
    ],
    'cover': {'reflection': False, 'float': False, 'case': False},
    'text': {'header': False, 'host': False, 'counter': False, 'title': False, 'subtitle': False,
             'clock': {'show': True, 'x': 1150, 'y': 52, 'size': 22}},
    'buttons': {'pills': [{'action': 'play', 'label': 'Start'}, {'action': 'options', 'label': 'Options'},
                          {'action': 'shelf', 'label': 'Style'}], 'corners': False},
}, '''
// Waves: the games in a column, the selected one larger with its name and maker beside it.
function layout(ctx) {
  var out = [], x = 330, ySel = 300, small = 74, big = 120, step = 92;
  for (var i = 0; i < ctx.count; i++) {
    var d = i - ctx.position, ad = Math.abs(d);
    if (ad > 6) continue;
    var t = Math.min(ad, 1);
    var h = big + (small - big) * t;
    // (a little room round the selected one, which is larger)
    var y = ySel + d * step + (d < 0 ? -1 : 1) * ((big - small) / 2 + 14) * t;
    var alpha = Math.max(0, 1 - ad * 0.17);
    out.push({ place: i, x: x, y: y, h: h, aspect: 1, depth: 0.02, plain: true, art: 'icon', reflect: false,
               shade: Math.min(0.55, 0.12 * ad),
               label: { dx: h / 2 + 26, dy: 6 + (ad < 0.5 ? -8 : 0), size: ad < 0.5 ? 26 : 19, align: 'left', sub: ad < 0.5,
                        alpha: alpha },
               z: -ad });
  }
  return out;
}
''')

STYLES['tiles'] = ({
    'name': 'Tiles',
    'author': 'nx2-flow',
    'description': 'A row of square tiles over the selected game\'s own picture: in the manner of a well-known console\'s menu of 2013.',
    'endless': False,
    'navigation': {'type': 'line'},
    'theme': 'dark',
    'colors': {'background': '#0D1A30', 'text': '#FFFFFF', 'textDim': '#AEBBD0', 'accent': '#FFFFFF', 'onAccent': '#0D1A30',
               'surface': '#18294A', 'surfaceHi': '#22375F', 'badge': '#2C4472', 'line': '#2C4472', 'hintBar': '#0D1A30'},
    'background': [
        {'type': 'gradient', 'top': '#0C1A33', 'bottom': '#1E3A6C', 'from': 0, 'to': 1},
        {'type': 'selected', 'alpha': 0.30, 'y': 0.4},
        {'type': 'gradient', 'top': '#0C1A3300', 'bottom': '#0C1A33', 'from': 0.45, 'to': 1},
        {'type': 'glow', 'color': '#4C8DFF', 'x': 0.85, 'y': 0.15, 'radius': 420, 'alpha': 0.25, 'pulse': [0.6, 1, 6]},
    ],
    'cover': {'reflection': False, 'float': False, 'case': False, 'outline': '#FFFFFF'},
    'text': {'header': False, 'host': False, 'counter': False, 'title': False, 'subtitle': False,
             'clock': {'show': True, 'x': 1150, 'y': 50, 'size': 22}},
    'buttons': {'pills': [{'action': 'play', 'label': 'Start'}, {'action': 'flip', 'label': 'Flip'},
                          {'action': 'options', 'label': 'Options'}, {'action': 'shelf', 'label': 'Style'}], 'corners': True},
}, '''
// Tiles: a row near the top, the selected tile larger and first in line, its name under it.
function layout(ctx) {
  var out = [], small = 150, big = 216, gap = 18, x0 = 150 + big / 2, y = 250;
  for (var i = 0; i < ctx.count; i++) {
    var d = i - ctx.position, ad = Math.abs(d);
    if (d < -1.5 || d > 8) continue;
    var t = Math.min(ad, 1);
    var h = big + (small - big) * t;
    var x = d <= 0 ? x0 + d * (small + gap) : x0 + big / 2 + gap + small / 2 + (d - 1) * (small + gap) - (1 - t) * (big - small) / 2;
    if (d > 0 && d < 1) x = x0 + d * (big / 2 + gap + small / 2);
    out.push({ place: i, x: x, y: y - (h - small) / 2 + (big - small) / 2, h: h, aspect: 1, depth: 0.02, plain: true, art: 'icon',
               reflect: false, outline: ad < 0.5, shade: d < 0 ? 0.5 : 0,
               label: ad < 0.5 ? { dx: -h / 2, dy: h / 2 + 46, size: 30, align: 'left', sub: true } : undefined, z: -ad });
  }
  return out;
}
''')

STYLES['glass'] = ({
    'name': 'Glass',
    'author': 'nx2-flow',
    'description': 'Glossy tiles over floating bubbles: in the manner of a well-known console\'s menu of 2012.',
    'endless': False,
    'navigation': {'type': 'grid', 'columns': 5},
    'theme': 'light',
    'colors': {'background': '#EAF4FB', 'text': '#2E3B47', 'textDim': '#6B7B8A', 'accent': '#1FA3E0', 'surface': '#FFFFFF',
               'surfaceHi': '#FFFFFF', 'badge': '#CFE3F2', 'line': '#BCD6EA', 'hintBar': '#E2EFF8'},
    'background': [
        {'type': 'gradient', 'top': '#F3F9FD', 'bottom': '#C6E1F4', 'from': 0, 'to': 1},
        {'type': 'bubbles', 'color': '#FFFFFF', 'count': 16, 'size': [30, 110], 'speed': 16, 'alpha': 0.7},
        {'type': 'glow', 'color': '#FFFFFF', 'x': 0.5, 'y': -0.1, 'radius': 700, 'alpha': 0.6},
    ],
    'cover': {'reflection': False, 'float': True, 'case': False, 'outline': '#1FA3E0'},
    'text': {'header': True, 'host': False, 'counter': True, 'title': {'show': True, 'y': -122, 'size': 26},
             'subtitle': {'show': True, 'y': -96, 'size': 17}},
    'buttons': {'pills': [{'action': 'play', 'label': 'Start'}, {'action': 'options', 'label': 'Options'},
                          {'action': 'start_settings', 'label': 'Before it starts'}, {'action': 'shelf', 'label': 'Style'}],
                'corners': True},
    'cursor': {'shape': 'hand', 'size': 64, 'player': True, 'playerText': 'P1', 'playerColor': '#1FA3E0'},
}, GRID_HELPERS + '''
// Glass: five across, three rows in sight; glossy rounded tiles that bob gently, the selected one ringed.
function layout(ctx) {
  var cols = ctx.columns, rows = 3, out = [];
  var th = 118, gx = 34, gy = 28;
  var gridW = cols * th + (cols - 1) * gx;
  var x0 = (ctx.screenWidth - gridW) / 2 + th / 2, y0 = 112 + th / 2;
  var first = firstRow(ctx, rows);
  for (var i = 0; i < ctx.count; i++) {
    var row = Math.floor(i / cols), col = i % cols;
    var y = y0 + (row - first) * (th + gy);
    if (y < -th || y > ctx.screenHeight * 0.76) continue;
    var sel = i === ctx.selected;
    var bobY = Math.sin(ctx.time * 1.4 + i * 1.3) * 3;
    out.push({ place: i, x: x0 + col * (th + gx), y: y + bobY, h: th * (sel ? 1.10 : 1), aspect: 1, depth: 0.05, plain: true,
               art: 'icon', reflect: false, gloss: 0.9, outline: sel, z: sel ? 10 : 0 });
  }
  return out;
}
''')

STYLES['list'] = ({
    'name': 'List',
    'author': 'nx2-flow',
    'description': 'One game a line: its icon, its name, its maker and version.',
    'endless': False,
    'navigation': {'type': 'vertical'},
    'theme': 'dark',
    'cover': {'reflection': False, 'float': False, 'case': False},
    'background': [
        {'type': 'gradient', 'top': '#1A1C20', 'bottom': '#24272D', 'from': 0, 'to': 1},
    ],
    'text': {'header': True, 'host': True, 'counter': True, 'title': False, 'subtitle': False},
}, '''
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
''')

STYLES['grid'] = ({
    'name': 'Grid',
    'author': 'nx2-flow',
    'description': 'The covers in rows, six across.',
    'endless': False,
    'navigation': {'type': 'grid', 'columns': 6},
    'cover': {'reflection': False, 'float': False, 'case': True},
    'text': {'header': True, 'host': True, 'counter': True},
}, GRID_HELPERS + '''
// Grid: six cases across, two rows in sight.
function layout(ctx) {
  var cols = ctx.columns, rows = 2, out = [];
  var ch = 220, cw = ch * 0.615, gx = 40, gy = 34;
  var gridW = cols * cw + (cols - 1) * gx;
  var x0 = (ctx.screenWidth - gridW) / 2 + cw / 2, y0 = 84 + ch / 2;
  var first = firstRow(ctx, rows);
  for (var i = 0; i < ctx.count; i++) {
    var row = Math.floor(i / cols), col = i % cols;
    var y = y0 + (row - first) * (ch + gy);
    if (y < -ch || y > ctx.screenHeight * 0.80) continue;
    var sel = i === ctx.selected;
    out.push({ place: i, x: x0 + col * (cw + gx), y: y, h: ch * (sel ? 1.06 : 1), yaw: sel ? 0.12 * Math.sin(ctx.time * 1.5) : 0,
               reflect: false, outline: sel, shade: sel ? 0 : 0.12, z: sel ? 10 : 0 });
  }
  return out;
}
''')


def main():
    for sid, (meta, js) in STYLES.items():
        folder = os.path.join(ROOT, sid)
        os.makedirs(folder, exist_ok=True)
        with open(os.path.join(folder, 'style.json'), 'w', newline='\n') as f:
            f.write(json.dumps(meta, indent=2) + '\n')
        head = '// ' + meta['name'] + ' (nx2-flow\'s own style): ' + meta['description'] + '\n'
        with open(os.path.join(folder, 'layout.js'), 'w', newline='\n') as f:
            f.write(head + js)
    print(sorted(os.listdir(ROOT)))


if __name__ == '__main__':
    main()
