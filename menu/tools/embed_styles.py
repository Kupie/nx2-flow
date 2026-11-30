# SPDX-License-Identifier: GPL-2.0-or-later
"""source/styles_builtin.h from styles/: each folder's style.json and layout.js, built into the menu (make styles)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
STYLES = os.path.join(HERE, '..', 'styles')
OUT = os.path.join(HERE, '..', 'source', 'styles_builtin.h')
# the order the menu lists them in (L and R go through them so); any other folder after these, by name
ORDER = ['showroom', 'coverflow', 'shelf', 'carousel', 'arc', 'stack', 'spotlight', 'bookshelf', 'pile', 'channels', 'waves',
         'tiles', 'glass', 'pastel', 'home', 'list', 'grid', 'cards', 'details', 'showcase', 'cartridges',
         'pixel-list', 'super']


def raw(text):
    tag = 'NX2STYLE'
    assert ')' + tag + '"' not in text
    return 'R"' + tag + '(' + text + ')' + tag + '"'


def main():
    found = sorted(d for d in os.listdir(STYLES) if os.path.isfile(os.path.join(STYLES, d, 'style.json')))
    ids = [d for d in ORDER if d in found] + [d for d in found if d not in ORDER]
    lines = ['// Made by tools/embed_styles.py from styles/: not to be edited.', '#pragma once', '',
             'struct BuiltinStyle {', '    const char* id;', '    const char* json;', '    const char* layout;', '};', '',
             'inline const BuiltinStyle kBuiltinStyles[] = {']
    for sid in ids:
        with open(os.path.join(STYLES, sid, 'style.json'), encoding='utf-8') as f:
            js = f.read()
        with open(os.path.join(STYLES, sid, 'layout.js'), encoding='utf-8') as f:
            lay = f.read()
        lines.append('    {"%s",\n     %s,\n     %s},' % (sid, raw(js), raw(lay)))
    lines.append('};')
    with open(OUT, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(lines) + '\n')
    print('styles_builtin.h:', ', '.join(ids))


if __name__ == '__main__':
    sys.exit(main())
