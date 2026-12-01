// SPDX-License-Identifier: GPL-2.0-or-later

// kaiHEN's own config (kaiHEN 20261201, ouncebrew/kaihen PR #43): sdmc:/kaihen/config/kaihen.ini holds a [layeredfs] section
// whose `enabled` key turns LayeredFS on or off. Older kaiHEN had no ini and used the marker file sdmc:/kaihen/layeredfs/disabled
// instead. This reads both, the ini first, the marker as the fall-back for an older kaiHEN. Everything is static and self-contained
// so it can be built and checked on a PC (menu/preview/kaihen_ini_test.cpp), like lfs_core.h.
#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

// (each program uses some of these functions; the test only links a few)
#pragma GCC diagnostic ignored "-Wunused-function"

/// What the config says of LayeredFS.
typedef struct {
    int present;   // a config was read: either the ini (from_ini) or the old marker file
    int enabled;   // LayeredFS is on (the default when nothing says otherwise)
    int from_ini;  // 1: read from sdmc:/kaihen/config/kaihen.ini; 0: fell back to the layeredfs/disabled marker
    char note[120]; // where the answer came from, in words
} KaihenIni;

// The value of one line trimmed of its surrounding spaces and a trailing comment (; or # after the value). `out` gets the text
// between the key and the '=' , lower-cased, no spaces at the ends. Returns the length written.
static size_t ini_trim_value(char* out, size_t n, const char* line) {
    const char* p = line;
    while (*p == ' ' || *p == '\t') p++;
    size_t len = 0;
    while (*p && *p != '=' && *p != ';' && *p != '#' && len + 1 < n) {
        char c = *p++;
        if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
        out[len++] = c;
    }
    while (len > 0 && (out[len - 1] == ' ' || out[len - 1] == '\t' ||
                       out[len - 1] == '\r' || out[len - 1] == '\n')) len--;
    out[len] = 0;
    return len;
}

// Parse one file as the ini. Sets `enabled` and `note`. Returns 1 when a [layeredfs] section with an `enabled` key was found,
// 0 when the section was found but the key left out (LayeredFS then stays on, kaiHEN's default), -1 when the file or section
// is not there. A missing or empty value is read as `yes` (on).
static int kaihen_ini_parse(const char* path, int* enabled, char* note, size_t n) {
    FILE* f = fopen(path, "r");
    if (!f) return -1;
    int in_section = 0, got_key = 0;
    char line[256];
    while (fgets(line, sizeof line, f)) {
        char* p = line;
        while (*p == ' ' || *p == '\t') p++;
        if (*p == 0 || *p == '\n' || *p == '\r' || *p == ';' || *p == '#') continue;
        if (*p == '[') {  // a section header
            char name[64];
            size_t i = 0;
            p++;
            while (*p && *p != ']' && *p != '\n' && *p != '\r' && i + 1 < sizeof name) {
                char c = *p++;
                if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
                name[i++] = c;
            }
            name[i] = 0;
            in_section = !strcmp(name, "layeredfs");
            if (!in_section) got_key = 0;
            continue;
        }
        if (!in_section) continue;
        char key[64];
        ini_trim_value(key, sizeof key, p);
        if (strcmp(key, "enabled")) continue;
        char val[64];
        ini_trim_value(val, sizeof val, strchr(p, '=') ? strchr(p, '=') + 1 : p);
        got_key = 1;
        if (!strcmp(val, "no") || !strcmp(val, "false") || !strcmp(val, "off") || !strcmp(val, "0")) {
            *enabled = 0;
        } else {  // yes, true, on, 1, or anything else: LayeredFS is on
            *enabled = 1;
        }
    }
    fclose(f);
    if (!got_key) {
        snprintf(note, n, "kaihen.ini has [layeredfs] without an enabled key: LayeredFS is on");
        return 0;
    }
    snprintf(note, n, *enabled ? "[layeredfs] enabled in kaihen.ini: LayeredFS is on"
                               : "[layeredfs] enabled = no in kaihen.ini: LayeredFS is off");
    return 1;
}

// Read what kaiHEN's config says of LayeredFS. The ini first (kaiHEN 20261201 and later); the old marker file
// sdmc:/kaihen/layeredfs/disabled as the fall-back for an earlier kaiHEN (absent: LayeredFS is on).
static void kaihen_ini_read_at(KaihenIni* o, const char* ini_path, const char* disabled_path) {
    memset(o, 0, sizeof *o);
    int enabled = 1;
    const int r = kaihen_ini_parse(ini_path, &enabled, o->note, sizeof o->note);
    if (r >= 0) {
        o->present = 1;
        o->from_ini = 1;
        o->enabled = r ? enabled : 1;  // section found without a key: still on
        return;
    }
    FILE* m = fopen(disabled_path, "r");
    o->present = m ? 1 : 0;
    if (m) fclose(m);
    o->enabled = o->present ? 0 : 1;
    o->from_ini = 0;
    snprintf(o->note, sizeof o->note, o->present ? "sdmc:/kaihen/layeredfs/disabled is there: LayeredFS is off"
                                                 : "no config: LayeredFS is on");
}

// The console's paths (lfs_run.c uses the same sdmc:/ form).
static void kaihen_ini_read(KaihenIni* o) {
    kaihen_ini_read_at(o, "sdmc:/kaihen/config/kaihen.ini", "sdmc:/kaihen/layeredfs/disabled");
}
