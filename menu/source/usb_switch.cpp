// SPDX-License-Identifier: GPL-2.0-or-later

// A USB drive on the console (experimental): the Platform calls of platform.h over usb/ (usb:hs, SCSI, FatFs read-only).
// The drive is opened when the menu first lists it, and let go before a game starts (HEN opens it itself for the game's RomFS).

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

#include <switch.h>

#include "library.h"
#include "lfs/lfs_run.h"
#include "platform.h"
#include "usb/usbms.h"

namespace {
bool g_mounted = false;
bool g_watching = false;  // (no drive: usb:hs stays open, only to hear of one put in)
std::string g_why;
std::FILE* g_log = nullptr;

Result g_open_rc = 0;

Result OpenUsbHs(Service* out) {
    return g_open_rc = smGetService(out, "usb:hs");
}

void Log(const char* line) {
    // (the drive's own words, for when it isn't read: /nx2-flow/usb-log.txt)
    if (!g_log) {
        Flow::MakeFolders(Flow::kHome);
        g_log = std::fopen(Flow::OnCard(std::string{Flow::kHome} + "/usb-log.txt").c_str(), "w");
    }
    if (g_log) {
        std::fprintf(g_log, "%s\n", line);
        std::fflush(g_log);
    }
}

struct Listing {
    std::vector<Platform::UsbEntry>* out;
};
void Each(const char* name, int is_dir, u64 size, void* context) {
    static_cast<Listing*>(context)->out->push_back({name, is_dir != 0, size});
}
} // namespace

namespace Platform {

bool UsbOpen(std::string& why) {
    if (g_mounted) {
        return true;
    }
    if (g_watching) {
        usbms_close();
        g_watching = false;
    }
    // (4 KiB x 4 a read: the form known to work on Switch 2)
    int attach = 0;
    if (usbms_open(OpenUsbHs, Log, 3000) || (attach = usbms_attach(0x1000, 4)) != 0 || usbms_mount()) {
        g_why = usbms_error();
        if (g_why.empty()) {
            g_why = "no USB drive answered";
        }
        if (g_open_rc == 0x615) {
            // (SM: out of sessions. usb:hs gives one: a kaiHEN that serves a game from the drive keeps it)
            g_why = "the drive is in use: kaiHEN keeps it for a game it read from it. Restart the console, or use the HEN of the nx2 "
                    "fork's nx2-usb-romfs from 2026-12-03 on, which lets it go";
        }
        why = g_why;
        usbms_close();
        // with no drive at all, usb:hs is kept open (no wait) to hear of one put in. Not after a drive that failed: it is
        // offered again at once, and would be tried over and over.
        if (attach == USBMS_NO_DRIVE && usbms_open(OpenUsbHs, Log, 0) == 0) {
            usbms_changed();
            g_watching = true;
            Log("watching for a drive");
        }
        return false;
    }
    usbms_changed();  // (what taking the drive itself signalled)
    const UsbmsInfo* info = usbms_info();
    char line[200];
    std::snprintf(line, sizeof line, "mounted: %.8s %.16s %04x:%04x, %u blocks of %u, fs %u", info->vendor, info->product, info->vid,
                  info->pid, info->block_count, info->block_size, info->fs_type);
    Log(line);
    g_mounted = true;
    return true;
}

void UsbClose() {
    if (g_mounted || g_watching) {
        usbms_close();
        Log(g_mounted ? "let go" : "stopped watching");
        g_mounted = g_watching = false;
    }
}

bool UsbChanged() {
    if (!usbms_changed()) {
        return false;
    }
    if (g_watching) {
        Log("a drive was put in");
        return true;
    }
    if (!g_mounted) {
        return false;
    }
    // the drive in use still answers (another drive put in beside it, or a signal of its own): nothing changed
    const u32 block = usbms_info()->block_size;
    if (block && block <= 0x4000) {
        std::vector<unsigned char> buf(block);
        if (usbms_read_blocks(0, 1, buf.data()) == 0) {
            Log("usb:hs changed; the drive in use still answers");
            return false;
        }
    }
    Log("the drive was taken out");
    return true;
}

std::vector<UsbEntry> UsbList(const std::string& path) {
    std::vector<UsbEntry> out;
    if (!g_mounted) {
        return out;
    }
    Listing l{&out};
    if (usbms_list(path.empty() ? "/" : path.c_str(), Each, &l) < 0) {
        out.clear();
    }
    return out;
}

std::uint64_t UsbImageSize(const std::string& path) {
    if (!g_mounted) {
        return 0;
    }
    u64 size = 0;
    UsbmsImage* image = usbms_image_open(path.c_str(), &size);
    if (!image) {
        return 0;
    }
    usbms_image_close(image);
    return size;
}

bool UsbCopy(const std::string& from, const std::string& to_card_path, std::string& why) {
    if (!g_mounted) {
        why = "the USB drive isn't open";
        return false;
    }
    u64 size = 0;
    UsbmsFile* f = usbms_file_open(from.c_str(), &size);
    if (!f) {
        why = from + " can't be read from the USB drive (" + usbms_error() + ")";
        return false;
    }
    const std::string to = Flow::OnCard(to_card_path), temp = to + ".tmp";
    std::FILE* out = std::fopen(temp.c_str(), "wb");
    if (!out) {
        usbms_file_close(f);
        why = to_card_path + " can't be written";
        return false;
    }
    std::vector<unsigned char> buf(0x40000);
    bool ok = true;
    for (u64 at = 0; ok && at < size;) {
        const std::size_t n = static_cast<std::size_t>(std::min<u64>(buf.size(), size - at));
        ok = usbms_file_read(f, at, buf.data(), n) == 0 && std::fwrite(buf.data(), 1, n, out) == n;
        at += n;
    }
    usbms_file_close(f);
    if (std::fclose(out) != 0) {
        ok = false;
    }
    std::remove(to.c_str());
    if (!ok || std::rename(temp.c_str(), to.c_str()) != 0) {
        std::remove(temp.c_str());
        why = "copying " + from + " from the USB drive to " + to_card_path + " failed";
        return false;
    }
    return true;
}

bool HenReadsUsb() {
    return lfs_hen_reads_usb() != 0;
}

} // namespace Platform
