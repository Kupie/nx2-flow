// SPDX-License-Identifier: GPL-2.0-or-later

// Host unit tests for kaihen_ini_read_at (menu/source/lfs/kaihen_ini.h): reading the [layeredfs] enabled key of
// sdmc:/kaihen/config/kaihen.ini, with the layeredfs/disabled marker file as the fall-back for an older kaiHEN. The paths are
// given when reading so a PC can point them at scratch files instead of the console's real card.

#include <cstdio>
#include <cstring>
#include <string>

#include "lfs/kaihen_ini.h"

namespace {

int g_checked = 0;
int g_failed = 0;

void Check(bool held, const std::string& what) {
    ++g_checked;
    if (!held) {
        ++g_failed;
        std::printf("FAILED: %s\n", what.c_str());
    }
}

bool Write(const char* path, const char* text) {
    FILE* f = fopen(path, "w");
    if (!f) return false;
    fputs(text, f);
    fclose(f);
    return true;
}

bool Remove(const char* path) {
    return remove(path) == 0;
}

KaihenIni Read(const char* ini, const char* disabled) {
    KaihenIni o;
    kaihen_ini_read_at(&o, ini, disabled);
    return o;
}

}  // namespace

int main() {
    const char* ini = "/tmp/kaihen_ini_test.ini";
    const char* dis = "/tmp/kaihen_ini_disabled";

    // No files at all: LayeredFS is on by default, no config.
    Remove(ini);
    Remove(dis);
    {
        KaihenIni o = Read(ini, dis);
        Check(o.present == 0, "no files: not present");
        Check(o.enabled == 1, "no files: enabled");
        Check(o.from_ini == 0, "no files: not from ini");
    }

    // Only the old marker file: off, and read from the marker (not the ini).
    Remove(ini);
    Write(dis, "");
    {
        KaihenIni o = Read(ini, dis);
        Check(o.present == 1, "marker only: present");
        Check(o.enabled == 0, "marker only: off");
        Check(o.from_ini == 0, "marker only: from marker");
    }
    Remove(dis);

    // A modern ini saying enabled = yes.
    Write(ini, "[layeredfs]\nenabled = yes\n");
    {
        KaihenIni o = Read(ini, dis);
        Check(o.present == 1, "ini yes: present");
        Check(o.enabled == 1, "ini yes: on");
        Check(o.from_ini == 1, "ini yes: from ini");
    }

    // enabled = no turns it off.
    Write(ini, "[layeredfs]\nenabled = no\n");
    {
        KaihenIni o = Read(ini, dis);
        Check(o.enabled == 0, "ini no: off");
        Check(o.from_ini == 1, "ini no: from ini");
    }

    // Case-insensitive key and value, spaces around, a comment after the value.
    Write(ini, "; a comment line\n[LAYEREDFS]\n  Enabled   =  OFF   ; turned off here\n");
    {
        KaihenIni o = Read(ini, dis);
        Check(o.present == 1, "spaced off: present");
        Check(o.enabled == 0, "spaced off: off");
    }

    // A different section first, then [layeredfs]: only the right section's key counts.
    Write(ini, "[modules]\nattach = 1\n[layeredfs]\nenabled = false\n");
    {
        KaihenIni o = Read(ini, dis);
        Check(o.enabled == 0, "false under modules ignored, layeredfs false: off");
        Check(o.from_ini == 1, "from ini");
    }

    // The [layeredfs] section present but no enabled key: still on (kaiHEN's default).
    Write(ini, "[layeredfs]\nfoo = bar\n");
    {
        KaihenIni o = Read(ini, dis);
        Check(o.present == 1, "section no key: present");
        Check(o.enabled == 1, "section no key: still on");
    }

    // An empty value reads as on.
    Write(ini, "[layeredfs]\nenabled =\n");
    {
        KaihenIni o = Read(ini, dis);
        Check(o.enabled == 1, "empty value: on");
    }

    // A later [layeredfs] overrides an earlier one (last write wins).
    Write(ini, "[layeredfs]\nenabled = yes\n[other]\nx = 1\n[layeredfs]\nenabled = no\n");
    {
        KaihenIni o = Read(ini, dis);
        Check(o.enabled == 0, "last section wins: off");
    }

    Remove(ini);
    Remove(dis);

    std::printf("%d checks, %d failed\n", g_checked, g_failed);
    return g_failed ? 1 : 0;
}
