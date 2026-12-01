// SPDX-License-Identifier: GPL-2.0-or-later
//
// Host unit, fuzz, and concurrency tests for loader/runtime/lz4b.h (NUP codec = 2).
// Built and run on a PC via `make lz4btest` (no console or external files needed).

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <random>
#include <thread>
#include <vector>

#include "lz4b.h"

namespace {

int g_failed = 0;
int g_passed = 0;

void Check(bool ok, const char* what) {
    if (ok) {
        ++g_passed;
    } else {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++g_failed;
    }
}

void Wr32(std::vector<std::uint8_t>& out, std::uint32_t v) {
    out.push_back(static_cast<std::uint8_t>(v));
    out.push_back(static_cast<std::uint8_t>(v >> 8));
    out.push_back(static_cast<std::uint8_t>(v >> 16));
    out.push_back(static_cast<std::uint8_t>(v >> 24));
}

void Wr64(std::vector<std::uint8_t>& out, std::uint64_t v) {
    Wr32(out, static_cast<std::uint32_t>(v));
    Wr32(out, static_cast<std::uint32_t>(v >> 32));
}

// Minimal raw LZ4 block encoder (hash table, valid standard LZ4 blocks) for self-contained tests.
std::vector<std::uint8_t> Lz4EncodeBlock(const std::uint8_t* src, std::size_t n) {
    std::vector<std::uint8_t> out;
    if (n == 0) {
        return out;
    }
    constexpr std::size_t kHashBits = 12;
    constexpr std::size_t kHashSize = 1u << kHashBits;
    std::vector<int> table(kHashSize, -1);

    auto hash4 = [](const std::uint8_t* p) -> std::size_t {
        std::uint32_t v = 0;
        std::memcpy(&v, p, 4);
        return static_cast<std::size_t>((v * 2654435761u) >> (32 - kHashBits));
    };

    auto emit_len = [&](std::size_t extra) {
        while (extra >= 255) {
            out.push_back(255);
            extra -= 255;
        }
        out.push_back(static_cast<std::uint8_t>(extra));
    };

    std::size_t anchor = 0;
    std::size_t pos = 0;
    const std::size_t mflimit = n > 12 ? n - 12 : 0;
    const std::size_t match_limit = n > 5 ? n - 5 : 0;

    while (pos < mflimit) {
        const std::size_t h = hash4(src + pos);
        const int ref = table[h];
        table[h] = static_cast<int>(pos);
        if (ref >= 0 && pos > static_cast<std::size_t>(ref) && (pos - static_cast<std::size_t>(ref)) <= 65535 &&
            std::memcmp(src + ref, src + pos, 4) == 0) {
            const std::size_t off = pos - static_cast<std::size_t>(ref);
            std::size_t mlen = 4;
            while (pos + mlen < match_limit && src[static_cast<std::size_t>(ref) + mlen] == src[pos + mlen]) {
                ++mlen;
            }
            const std::size_t lit = pos - anchor;
            const std::uint8_t lit_tok = static_cast<std::uint8_t>(lit < 15 ? lit : 15);
            const std::uint8_t mat_tok = static_cast<std::uint8_t>((mlen - 4) < 15 ? (mlen - 4) : 15);
            out.push_back(static_cast<std::uint8_t>((lit_tok << 4) | mat_tok));
            if (lit >= 15) {
                emit_len(lit - 15);
            }
            out.insert(out.end(), src + anchor, src + anchor + lit);
            out.push_back(static_cast<std::uint8_t>(off & 0xFFu));
            out.push_back(static_cast<std::uint8_t>((off >> 8) & 0xFFu));
            if (mlen - 4 >= 15) {
                emit_len((mlen - 4) - 15);
            }
            pos += mlen;
            anchor = pos;
        } else {
            ++pos;
        }
    }

    // Last literal run (mandatory in raw LZ4 blocks).
    const std::size_t last_lit = n - anchor;
    const std::uint8_t lit_tok = static_cast<std::uint8_t>(last_lit < 15 ? last_lit : 15);
    out.push_back(static_cast<std::uint8_t>(lit_tok << 4));
    if (last_lit >= 15) {
        emit_len(last_lit - 15);
    }
    out.insert(out.end(), src + anchor, src + n);
    return out;
}

// Build a synthetic LZ4B extent from uncompressed payload bytes.
std::vector<std::uint8_t> BuildLz4bExtent(const std::vector<std::uint8_t>& plain, std::uint32_t shift) {
    const std::size_t bsize = std::size_t{1} << shift;
    const std::uint32_t nblocks =
        plain.empty() ? 0u : static_cast<std::uint32_t>(((plain.size() - 1) >> shift) + 1);
    const std::uint64_t table_end = 16ull + (static_cast<std::uint64_t>(nblocks) + 1ull) * 8ull;

    std::vector<std::uint64_t> offs;
    offs.reserve(static_cast<std::size_t>(nblocks) + 1);
    offs.push_back(table_end);

    std::vector<std::uint8_t> payload;
    for (std::uint32_t b = 0; b < nblocks; ++b) {
        const std::size_t start = static_cast<std::size_t>(b) << shift;
        const std::size_t raw_len = std::min(bsize, plain.size() - start);
        const auto comp = Lz4EncodeBlock(plain.data() + start, raw_len);
        if (!comp.empty() && comp.size() < raw_len) {
            payload.insert(payload.end(), comp.begin(), comp.end());
            offs.push_back(table_end + payload.size());
        } else {
            payload.insert(payload.end(), plain.data() + start, plain.data() + start + raw_len);
            offs.push_back(table_end + payload.size());
        }
    }

    std::vector<std::uint8_t> out;
    out.reserve(static_cast<std::size_t>(table_end) + payload.size());
    out.push_back('L');
    out.push_back('Z');
    out.push_back('4');
    out.push_back('B');
    Wr32(out, shift);
    Wr32(out, nblocks);
    Wr32(out, 0);
    for (std::uint64_t o : offs) {
        Wr64(out, o);
    }
    out.insert(out.end(), payload.begin(), payload.end());
    return out;
}

struct MemBacking {
    const std::uint8_t* data{};
    std::size_t size{};
    std::atomic<std::uint64_t> reads{0};
};

std::uint32_t MemReadFn(void* ctx, std::uint64_t at, void* dst, std::uint64_t size) {
    auto* m = static_cast<MemBacking*>(ctx);
    m->reads.fetch_add(1, std::memory_order_relaxed);
    if (at > m->size || size > m->size - at) {
        return NX2_LZ4B_ERR_IO;
    }
    if (size) {
        std::memcpy(dst, m->data + at, static_cast<std::size_t>(size));
    }
    return 0;
}

void TestRawLz4BlockEdges() {
    // 1. Overlapping periodic matches for offsets 1..8 and non-overlapping 9, 16, 65535.
    const std::size_t offsets[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 16, 255, 4096};
    const std::size_t match_lens[] = {4, 5, 7, 8, 15, 16, 17, 18, 19, 31, 32, 64, 300};
    bool all_ok = true;
    for (std::size_t off : offsets) {
        for (std::size_t mlen : match_lens) {
            // Craft an exact LZ4 block: `off` literal bytes, then match(off, mlen), then 5 trailing literals.
            std::vector<std::uint8_t> expected;
            for (std::size_t i = 0; i < off; ++i) {
                expected.push_back(static_cast<std::uint8_t>((i * 37 + 13) & 0xFF));
            }
            for (std::size_t i = 0; i < mlen; ++i) {
                expected.push_back(expected[expected.size() - off]);
            }
            const std::uint8_t tail[5] = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE};
            expected.insert(expected.end(), tail, tail + 5);

            std::vector<std::uint8_t> enc;
            const std::uint8_t lit_tok = static_cast<std::uint8_t>(off < 15 ? off : 15);
            const std::uint8_t mat_tok = static_cast<std::uint8_t>((mlen - 4) < 15 ? (mlen - 4) : 15);
            enc.push_back(static_cast<std::uint8_t>((lit_tok << 4) | mat_tok));
            if (off >= 15) {
                std::size_t x = off - 15;
                while (x >= 255) {
                    enc.push_back(255);
                    x -= 255;
                }
                enc.push_back(static_cast<std::uint8_t>(x));
            }
            enc.insert(enc.end(), expected.begin(), expected.begin() + static_cast<std::ptrdiff_t>(off));
            enc.push_back(static_cast<std::uint8_t>(off & 0xFFu));
            enc.push_back(static_cast<std::uint8_t>((off >> 8) & 0xFFu));
            if (mlen - 4 >= 15) {
                std::size_t x = (mlen - 4) - 15;
                while (x >= 255) {
                    enc.push_back(255);
                    x -= 255;
                }
                enc.push_back(static_cast<std::uint8_t>(x));
            }
            enc.push_back(5u << 4);
            enc.insert(enc.end(), tail, tail + 5);

            std::vector<std::uint8_t> dec(expected.size(), 0x55);
            const int rc = nx2_lz4_decompress_safe(enc.data(), enc.size(), dec.data(), dec.size());
            if (rc != 0 || dec != expected) {
                all_ok = false;
            }
            // Also verify wrong dst_size is rejected.
            if (expected.size() > 1) {
                std::vector<std::uint8_t> small(expected.size() - 1, 0);
                if (nx2_lz4_decompress_safe(enc.data(), enc.size(), small.data(), small.size()) == 0) {
                    all_ok = false;
                }
            }
        }
    }
    Check(all_ok, "raw LZ4 overlapping matches across offsets 1..4096 and lengths 4..300");

    // 2. Fast-path boundary sizes right around ifast (18) and ofast (40).
    bool boundary_ok = true;
    for (std::size_t sz = 1; sz <= 96; ++sz) {
        std::vector<std::uint8_t> plain(sz);
        for (std::size_t i = 0; i < sz; ++i) {
            plain[i] = static_cast<std::uint8_t>((i % 7) + 'A');
        }
        const auto enc = Lz4EncodeBlock(plain.data(), plain.size());
        std::vector<std::uint8_t> dec(sz, 0);
        if (nx2_lz4_decompress_safe(enc.data(), enc.size(), dec.data(), dec.size()) != 0 || dec != plain) {
            boundary_ok = false;
        }
    }
    Check(boundary_ok, "raw LZ4 fast-path boundary sizes 1..96");

    // 3. Fuzz 20,000 malformed/random buffers: must never crash or overrun dst.
    std::mt19937 rng(0x12345678u);
    constexpr std::size_t kGuard = 64;
    std::vector<std::uint8_t> dst_buf(512 + 2 * kGuard, 0xA5);
    bool fuzz_ok = true;
    for (int i = 0; i < 20000; ++i) {
        const std::size_t slen = rng() % 128;
        const std::size_t dlen = rng() % 512;
        std::vector<std::uint8_t> src(slen);
        for (std::size_t k = 0; k < slen; ++k) {
            src[k] = static_cast<std::uint8_t>(rng() & 0xFFu);
        }
        std::memset(dst_buf.data(), 0xA5, kGuard);
        std::memset(dst_buf.data() + kGuard + dlen, 0xA5, kGuard);
        (void)nx2_lz4_decompress_safe(src.data(), slen, dst_buf.data() + kGuard, dlen);
        for (std::size_t g = 0; g < kGuard; ++g) {
            if (dst_buf[g] != 0xA5 || dst_buf[kGuard + dlen + g] != 0xA5) {
                fuzz_ok = false;
                break;
            }
        }
        if (!fuzz_ok) {
            break;
        }
    }
    Check(fuzz_ok, "raw LZ4 20,000 malformed fuzz inputs stay strictly within bounds");
}

void TestHeaderValidation() {
    auto make_hdr = [](const char magic[4], std::uint32_t shift, std::uint32_t nblocks, std::uint32_t flags) {
        std::vector<std::uint8_t> h;
        h.reserve(16);
        for (int i = 0; i < 4; ++i) {
            h.push_back(static_cast<std::uint8_t>(magic[i]));
        }
        Wr32(h, shift);
        Wr32(h, nblocks);
        Wr32(h, flags);
        return h;
    };

    std::uint32_t shift = 0, nblocks = 0;
    auto good = make_hdr("LZ4B", 16, 2, 0);
    Check(nx2_lz4b_parse_header(good.data(), 1000, 100000, &shift, &nblocks) == 0 && shift == 16 && nblocks == 2,
          "valid LZ4B header accepted");

    auto bad_magic = make_hdr("LZ4X", 16, 2, 0);
    Check(nx2_lz4b_parse_header(bad_magic.data(), 1000, 100000, &shift, &nblocks) != 0, "bad magic rejected");

    auto bad_shift_lo = make_hdr("LZ4B", 11, 50, 0);
    Check(nx2_lz4b_parse_header(bad_shift_lo.data(), 10000, 100000, &shift, &nblocks) != 0, "shift < 12 rejected");

    auto bad_shift_hi = make_hdr("LZ4B", 17, 1, 0);
    Check(nx2_lz4b_parse_header(bad_shift_hi.data(), 10000, 100000, &shift, &nblocks) != 0, "shift > 16 rejected");

    auto bad_flags = make_hdr("LZ4B", 16, 2, 1);
    Check(nx2_lz4b_parse_header(bad_flags.data(), 1000, 100000, &shift, &nblocks) != 0, "non-zero flags rejected");

    auto bad_nblocks = make_hdr("LZ4B", 16, 3, 0);
    Check(nx2_lz4b_parse_header(bad_nblocks.data(), 1000, 100000, &shift, &nblocks) != 0, "wrong num_blocks rejected");

    Check(nx2_lz4b_parse_header(good.data(), 32, 100000, &shift, &nblocks) != 0, "truncated table extent rejected");
    Check(nx2_lz4b_parse_header(good.data(), 1000, 0, &shift, &nblocks) != 0, "zero file_size rejected");
}

void TestStreamingCacheAndBatching() {
    // 1. Build a 5.5 MiB mixed file (compressible blocks + incompressible random blocks) at 64 KiB block size
    //    (88 blocks > 64 LRU slots so eviction is exercised) AND a second file using 4 KiB blocks spanning
    //    600 blocks (> 512 entries per table page so offset-table page caching is exercised).
    std::mt19937 rng(0xC0FFEE42u);
    const std::size_t size_a = (5u << 20) + 33333u; // ~5.03 MiB (81 blocks at 64 KiB)
    std::vector<std::uint8_t> plain_a(size_a);
    for (std::size_t b = 0; b < (size_a + 65535) / 65536; ++b) {
        const std::size_t start = b * 65536;
        const std::size_t len = std::min<std::size_t>(65536, size_a - start);
        if (b % 3 == 0) {
            // Incompressible block -> raw fallback (blk_len == raw_len)
            for (std::size_t i = 0; i < len; ++i) {
                plain_a[start + i] = static_cast<std::uint8_t>(rng() & 0xFFu);
            }
        } else {
            // Highly compressible patterned block
            for (std::size_t i = 0; i < len; ++i) {
                plain_a[start + i] = static_cast<std::uint8_t>(((i / 16) ^ b) & 0x3Fu);
            }
        }
    }
    const auto ext_a = BuildLz4bExtent(plain_a, 16);

    const std::size_t size_b = 600u * 4096u + 123u; // 601 blocks at 4 KiB -> spans 2 offset-table pages
    std::vector<std::uint8_t> plain_b(size_b);
    for (std::size_t i = 0; i < size_b; ++i) {
        plain_b[i] = static_cast<std::uint8_t>(((i >> 8) + (i & 7)) & 0xFFu);
    }
    const auto ext_b = BuildLz4bExtent(plain_b, 12);

    // Pack both extents into one backing buffer with a non-zero start offset.
    std::vector<std::uint8_t> container(1024, 0);
    const std::uint64_t at_a = container.size();
    container.insert(container.end(), ext_a.begin(), ext_a.end());
    container.resize((container.size() + 15) & ~std::size_t{15}, 0);
    const std::uint64_t at_b = container.size();
    container.insert(container.end(), ext_b.begin(), ext_b.end());

    MemBacking backing{container.data(), container.size(), 0};
    std::vector<std::uint8_t> pool(nx2_lz4b_pool_size(), 0);
    Nx2Lz4bCache cache{};
    nx2_lz4b_init(&cache, pool.data(), MemReadFn, &backing);

    // 2. Sequential 2 MiB aligned read -> verify batch I/O coalescing (far fewer than 32 reads).
    std::vector<std::uint8_t> got(2u << 20);
    backing.reads.store(0);
    const std::uint32_t rc_batch = nx2_lz4b_read(&cache, at_a, ext_a.size(), plain_a.size(), 0, got.data(), got.size());
    const std::uint64_t batch_reads = backing.reads.load();
    Check(rc_batch == 0 && std::memcmp(got.data(), plain_a.data(), got.size()) == 0,
          "2 MiB aligned batch read matches source bytes");
    Check(batch_reads <= 12, "2 MiB aligned read coalesces into <= 12 backing I/O calls");

    // 3. Random unaligned, cross-block, and EOF-edge reads across both files (exercises LRU & table page cache).
    bool rand_ok = true;
    std::vector<std::uint8_t> scratch(300000);
    for (int i = 0; i < 600; ++i) {
        const bool use_b = (i % 3 == 0);
        const auto& plain = use_b ? plain_b : plain_a;
        const std::uint64_t at = use_b ? at_b : at_a;
        const std::uint64_t esz = use_b ? ext_b.size() : ext_a.size();
        const std::uint64_t off = rng() % plain.size();
        const std::uint64_t max_len = std::min<std::uint64_t>(plain.size() - off, scratch.size());
        const std::uint64_t len = (i % 10 == 0) ? max_len : (1 + (rng() % std::min<std::uint64_t>(max_len, 150000)));
        if (nx2_lz4b_read(&cache, at, esz, plain.size(), off, scratch.data(), len) != 0 ||
            std::memcmp(scratch.data(), plain.data() + off, static_cast<std::size_t>(len)) != 0) {
            rand_ok = false;
            break;
        }
    }
    Check(rand_ok, "600 random unaligned / cross-block reads across 64 KiB and 4 KiB extents");

    // 4. Whole-file streaming helper (nx2_lz4b_read_whole).
    std::vector<std::uint8_t> whole_a(plain_a.size(), 0);
    std::vector<std::uint8_t> tmp64k(NX2_LZ4B_MAX_BLOCK);
    const std::uint32_t rc_whole =
        nx2_lz4b_read_whole(MemReadFn, &backing, at_a, ext_a.size(), whole_a.data(), plain_a.size(), tmp64k.data());
    Check(rc_whole == 0 && whole_a == plain_a, "nx2_lz4b_read_whole matches full 5 MiB file");

    // 5. Out-of-bounds read and corrupted extent offset table must fail cleanly.
    std::uint8_t byte = 0;
    Check(nx2_lz4b_read(&cache, at_a, ext_a.size(), plain_a.size(), plain_a.size(), &byte, 1) != 0,
          "read past EOF rejected");

    std::vector<std::uint8_t> corrupt = ext_a;
    // Corrupt offsets[1] to point past extent end.
    const std::uint64_t bad_off = corrupt.size() + 100;
    std::memcpy(corrupt.data() + 16 + 8, &bad_off, 8);
    MemBacking bad_backing{corrupt.data(), corrupt.size(), 0};
    Nx2Lz4bCache bad_cache{};
    nx2_lz4b_init(&bad_cache, pool.data(), MemReadFn, &bad_backing);
    std::vector<std::uint8_t> out_bad(64);
    Check(nx2_lz4b_read(&bad_cache, 0, corrupt.size(), plain_a.size(), 0, out_bad.data(), out_bad.size()) != 0,
          "corrupted block offset table rejected");

    // 6. 8-thread concurrent random reads exercising pin/unpin and LRU eviction under contention.
    nx2_lz4b_init(&cache, pool.data(), MemReadFn, &backing);
    std::atomic<bool> mt_ok{true};
    std::vector<std::thread> threads;
    for (int t = 0; t < 8; ++t) {
        threads.emplace_back([&, t]() {
            std::mt19937 trng(0x9000u + static_cast<std::uint32_t>(t) * 1337u);
            std::vector<std::uint8_t> buf(200000);
            for (int iter = 0; iter < 500; ++iter) {
                const bool use_b = ((iter + t) & 1) != 0;
                const auto& plain = use_b ? plain_b : plain_a;
                const std::uint64_t at = use_b ? at_b : at_a;
                const std::uint64_t esz = use_b ? ext_b.size() : ext_a.size();
                const std::uint64_t off = trng() % plain.size();
                const std::uint64_t len = 1 + (trng() % std::min<std::uint64_t>(plain.size() - off, buf.size()));
                if (nx2_lz4b_read(&cache, at, esz, plain.size(), off, buf.data(), len) != 0 ||
                    std::memcmp(buf.data(), plain.data() + off, static_cast<std::size_t>(len)) != 0) {
                    mt_ok.store(false, std::memory_order_relaxed);
                    return;
                }
            }
        });
    }
    for (auto& th : threads) {
        th.join();
    }
    Check(mt_ok.load(), "8-thread x 500 concurrent random reads match source bytes");
}

} // namespace

int main() {
    TestRawLz4BlockEdges();
    TestHeaderValidation();
    TestStreamingCacheAndBatching();
    std::printf("lz4b_test: %d passed, %d failed\n", g_passed, g_failed);
    return g_failed ? 1 : 0;
}
