// SPDX-License-Identifier: GPL-2.0-or-later

// The menu's styles (style.h). style.json is read with QuickJS's own JSON.parse; layout.js runs in QuickJS too, with a budget
// of time a frame (a script that loops forever is stopped, and the menu goes back to the style it had).

#include "style.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>

#include "images.h"
#include "library.h"
#include "styles_builtin.h"

extern "C" {
#include "quickjs.h"
}

namespace Flow {

using namespace SwitchFrontend::Ui;

namespace {

constexpr const char* kStyles = "/nx2-flow/styles";

std::string ReadText(const std::string& card_path) {
    std::string out;
    if (std::FILE* f = std::fopen(OnCard(card_path).c_str(), "rb")) {
        char block[4096];
        for (std::size_t n; (n = std::fread(block, 1, sizeof block, f)) > 0;) {
            out.append(block, n);
            if (out.size() > (1u << 20)) { // (a style's text is small: not a file to take in whole)
                break;
            }
        }
        std::fclose(f);
    }
    return out;
}

bool WriteText(const std::string& card_path, const std::string& text) {
    std::FILE* f = std::fopen(OnCard(card_path).c_str(), "wb");
    if (!f) {
        return false;
    }
    const bool ok = std::fwrite(text.data(), 1, text.size(), f) == text.size();
    return std::fclose(f) == 0 && ok;
}

/// "#RRGGBB", "#RRGGBBAA", "#RGB" or [r, g, b, a] (0..255) as the canvas's colour; `fallback` otherwise.
u32 ParseColor(JSContext* ctx, JSValueConst v, u32 fallback) {
    if (JS_IsString(v)) {
        const char* s = JS_ToCString(ctx, v);
        u32 out = fallback;
        if (s && s[0] == '#') {
            const std::size_t n = std::strlen(s + 1);
            unsigned long value = std::strtoul(s + 1, nullptr, 16);
            if (n == 3) {
                const u32 r = (value >> 8) & 0xF, g = (value >> 4) & 0xF, b = value & 0xF;
                out = MakeColor(static_cast<u8>(r * 17), static_cast<u8>(g * 17), static_cast<u8>(b * 17));
            } else if (n == 6) {
                out = MakeColor(static_cast<u8>(value >> 16), static_cast<u8>(value >> 8), static_cast<u8>(value));
            } else if (n == 8) {
                out = MakeColor(static_cast<u8>(value >> 24), static_cast<u8>(value >> 16), static_cast<u8>(value >> 8),
                                static_cast<u8>(value));
            }
        }
        JS_FreeCString(ctx, s);
        return out;
    }
    if (JS_IsArray(v)) {
        int c[4] = {0, 0, 0, 255};
        for (uint32_t k = 0; k < 4; ++k) {
            JSValue e = JS_GetPropertyUint32(ctx, v, k);
            if (!JS_IsUndefined(e)) {
                int32_t n = 0;
                JS_ToInt32(ctx, &n, e);
                c[k] = std::clamp(n, 0, 255);
            }
            JS_FreeValue(ctx, e);
        }
        return MakeColor(static_cast<u8>(c[0]), static_cast<u8>(c[1]), static_cast<u8>(c[2]), static_cast<u8>(c[3]));
    }
    return fallback;
}

/// The values of an object, read with defaults.
struct Reader {
    JSContext* ctx;
    JSValueConst obj;

    JSValue Get(const char* key) const { return JS_GetPropertyStr(ctx, obj, key); }
    bool Has(const char* key) const {
        JSValue v = Get(key);
        const bool has = !JS_IsUndefined(v) && !JS_IsNull(v);
        JS_FreeValue(ctx, v);
        return has;
    }
    double Num(const char* key, double fallback) const {
        JSValue v = Get(key);
        double out = fallback;
        if (JS_IsNumber(v)) {
            JS_ToFloat64(ctx, &out, v);
        }
        JS_FreeValue(ctx, v);
        return out;
    }
    bool Bool(const char* key, bool fallback) const {
        JSValue v = Get(key);
        const bool out = JS_IsBool(v) ? JS_ToBool(ctx, v) != 0 : fallback;
        JS_FreeValue(ctx, v);
        return out;
    }
    std::string Str(const char* key, const std::string& fallback = {}) const {
        JSValue v = Get(key);
        std::string out = fallback;
        if (JS_IsString(v)) {
            const char* s = JS_ToCString(ctx, v);
            if (s) {
                out = s;
            }
            JS_FreeCString(ctx, s);
        }
        JS_FreeValue(ctx, v);
        return out;
    }
    u32 Color(const char* key, u32 fallback) const {
        JSValue v = Get(key);
        const u32 out = ParseColor(ctx, v, fallback);
        JS_FreeValue(ctx, v);
        return out;
    }
    /// A pair of numbers ([a, b]); false when it isn't one.
    bool Pair(const char* key, float& a, float& b) const {
        JSValue v = Get(key);
        bool ok = false;
        if (JS_IsArray(v)) {
            JSValue x = JS_GetPropertyUint32(ctx, v, 0), y = JS_GetPropertyUint32(ctx, v, 1);
            double dx = 0, dy = 0;
            ok = JS_IsNumber(x) && JS_IsNumber(y) && JS_ToFloat64(ctx, &dx, x) == 0 && JS_ToFloat64(ctx, &dy, y) == 0;
            if (ok) {
                a = static_cast<float>(dx);
                b = static_cast<float>(dy);
            }
            JS_FreeValue(ctx, x);
            JS_FreeValue(ctx, y);
        }
        JS_FreeValue(ctx, v);
        return ok;
    }
};

/// Where a gradient's edge is: a share of the screen (0..1), or "floor".
void ParseEdge(JSContext* ctx, JSValueConst obj, const char* key, float& value, bool& floor) {
    JSValue v = JS_GetPropertyStr(ctx, obj, key);
    if (JS_IsString(v)) {
        const char* s = JS_ToCString(ctx, v);
        floor = s && std::strcmp(s, "floor") == 0;
        JS_FreeCString(ctx, s);
    } else if (JS_IsNumber(v)) {
        double d = 0;
        JS_ToFloat64(ctx, &d, v);
        value = static_cast<float>(d);
        floor = false;
    }
    JS_FreeValue(ctx, v);
}

const char* const kColorRoles[] = {"background", "rail", "surface", "surfaceHi", "badge", "accent", "accentDim", "text", "textDim",
                                   "onAccent", "error", "hintBar", "line", "focus", "warnBg", "warnText", "wall", "horizon",
                                   "floorNear", "floorFar"};

u32* ColorRole(const std::string& role) {
    u32* const slots[] = {&kColBg, &kColRail, &kColSurface, &kColSurfaceHi, &kColBadge, &kColAccent, &kColAccentDim, &kColText,
                          &kColTextDim, &kColOnAccent, &kColError, &kColHintBar, &kColLine, &kColFocus, &kColWarnBg, &kColWarnText,
                          &kColShelfTop, &kColShelfHorizon, &kColFloorNear, &kColFloorFar};
    for (std::size_t k = 0; k < std::size(kColorRoles); ++k) {
        if (role == kColorRoles[k]) {
            return slots[k];
        }
    }
    return nullptr;
}

/// style.json into `out` (its folder's files are read later, when drawn). False, with out.problem, when it isn't JSON.
bool ParseStyle(const std::string& text, Style& out) {
    JSRuntime* rt = JS_NewRuntime();
    JSContext* ctx = JS_NewContext(rt);
    JSValue root = JS_ParseJSON(ctx, text.data(), text.size(), "style.json");
    bool ok = !JS_IsException(root) && JS_IsObject(root);
    if (!ok) {
        JSValue e = JS_GetException(ctx);
        const char* s = JS_ToCString(ctx, e);
        out.problem = std::string{"style.json isn't JSON: "} + (s ? s : "?");
        JS_FreeCString(ctx, s);
        JS_FreeValue(ctx, e);
    } else {
        const Reader r{ctx, root};
        out.name = r.Str("name", out.id);
        out.author = r.Str("author");
        out.description = r.Str("description");
        out.native = out.builtin ? r.Str("native") : std::string{};
        out.endless = r.Bool("endless", true);
        out.folders = r.Bool("folders", false);
        out.theme = r.Str("theme", "user");
        out.layout_name = r.Str("layout", "layout.js");
        if (JSValue nav = r.Get("navigation"); JS_IsObject(nav)) {
            const Reader n{ctx, nav};
            out.navigation = n.Str("type", "line");
            out.columns = std::max(1, static_cast<int>(n.Num("columns", 1)));
            JS_FreeValue(ctx, nav);
        } else {
            JS_FreeValue(ctx, nav);
        }
        if (JSValue colors = r.Get("colors"); JS_IsObject(colors)) {
            for (const char* role : kColorRoles) {
                JSValue v = JS_GetPropertyStr(ctx, colors, role);
                if (!JS_IsUndefined(v)) {
                    out.colors[role] = ParseColor(ctx, v, 0xFF000000u);
                }
                JS_FreeValue(ctx, v);
            }
            JS_FreeValue(ctx, colors);
        } else {
            JS_FreeValue(ctx, colors);
        }
        JSValue bg = r.Get("background");
        if (JS_IsArray(bg)) {
            int64_t n = 0;
            JS_GetLength(ctx, bg, &n);
            for (int64_t k = 0; k < n && k < 32; ++k) {
                JSValue l = JS_GetPropertyUint32(ctx, bg, static_cast<uint32_t>(k));
                if (JS_IsObject(l)) {
                    const Reader lr{ctx, l};
                    StyleLayer layer;
                    layer.type = lr.Str("type", "gradient");
                    layer.color = lr.Color("color", 0xFFFFFFFFu);
                    layer.top = lr.Color("top", kColShelfTop);
                    layer.bottom = lr.Color("bottom", kColShelfHorizon);
                    ParseEdge(ctx, l, "from", layer.from, layer.from_floor);
                    ParseEdge(ctx, l, "to", layer.to, layer.to_floor);
                    layer.file = lr.Str("file");
                    layer.fit = lr.Str("fit", "cover");
                    layer.alpha = static_cast<float>(lr.Num("alpha", 1.0));
                    float a = 0, b = 0;
                    if (lr.Pair("scroll", a, b)) {
                        layer.scroll_x = a, layer.scroll_y = b;
                    }
                    if (lr.Pair("size", a, b)) {
                        layer.size_min = a, layer.size_max = b;
                    }
                    if (JSValue p = lr.Get("pulse"); JS_IsArray(p)) {
                        JSValue x = JS_GetPropertyUint32(ctx, p, 0), y = JS_GetPropertyUint32(ctx, p, 1), z = JS_GetPropertyUint32(ctx, p, 2);
                        double dx = 1, dy = 1, dz = 0;
                        JS_ToFloat64(ctx, &dx, x), JS_ToFloat64(ctx, &dy, y), JS_ToFloat64(ctx, &dz, z);
                        layer.pulse_min = static_cast<float>(dx), layer.pulse_max = static_cast<float>(dy), layer.pulse_period = static_cast<float>(dz);
                        JS_FreeValue(ctx, x), JS_FreeValue(ctx, y), JS_FreeValue(ctx, z);
                        JS_FreeValue(ctx, p);
                    } else {
                        JS_FreeValue(ctx, p);
                    }
                    layer.x = static_cast<float>(lr.Num("x", 0.5));
                    layer.y = static_cast<float>(lr.Num("y", 0.5));
                    layer.radius = static_cast<float>(lr.Num("radius", 300));
                    layer.count = std::clamp(static_cast<int>(lr.Num("count", 3)), 0, 400);
                    layer.speed = static_cast<float>(lr.Num("speed", 1));
                    layer.amplitude = static_cast<float>(lr.Num("amplitude", 30));
                    layer.wavelength = std::max(20.0f, static_cast<float>(lr.Num("wavelength", 400)));
                    layer.thickness = static_cast<float>(lr.Num("thickness", 80));
                    layer.seed = static_cast<int>(lr.Num("seed", 1));
                    out.background.push_back(std::move(layer));
                }
                JS_FreeValue(ctx, l);
            }
        }
        JS_FreeValue(ctx, bg);
        if (JSValue cover = r.Get("cover"); JS_IsObject(cover)) {
            const Reader c{ctx, cover};
            out.reflection = c.Bool("reflection", true);
            out.floating = c.Bool("float", true);
            out.cases = c.Bool("case", true);
            out.outline_color = c.Color("outline", 0);
            JS_FreeValue(ctx, cover);
        } else {
            JS_FreeValue(ctx, cover);
        }
        if (JSValue text = r.Get("text"); JS_IsObject(text)) {
            const Reader t{ctx, text};
            out.show_header = t.Bool("header", true);
            out.show_host = t.Bool("host", true);
            out.show_counter = t.Bool("counter", true);
            const auto line = [&](const char* key, bool& show, int& y, int& size) {
                JSValue v = t.Get(key);
                if (JS_IsBool(v)) {
                    show = JS_ToBool(ctx, v) != 0;
                } else if (JS_IsObject(v)) {
                    const Reader l{ctx, v};
                    show = l.Bool("show", true);
                    y = static_cast<int>(l.Num("y", y));
                    size = std::clamp(static_cast<int>(l.Num("size", size)), 10, 64);
                }
                JS_FreeValue(ctx, v);
            };
            line("title", out.show_title, out.title_y, out.title_size);
            line("subtitle", out.show_subtitle, out.subtitle_y, out.subtitle_size);
            if (JSValue clock = t.Get("clock"); JS_IsObject(clock) || JS_IsBool(clock)) {
                if (JS_IsBool(clock)) {
                    out.show_clock = JS_ToBool(ctx, clock) != 0;
                } else {
                    const Reader cr{ctx, clock};
                    out.show_clock = cr.Bool("show", true);
                    out.clock_x = static_cast<int>(cr.Num("x", -1));
                    out.clock_y = static_cast<int>(cr.Num("y", 40));
                    out.clock_size = std::clamp(static_cast<int>(cr.Num("size", 20)), 10, 96);
                }
                JS_FreeValue(ctx, clock);
            } else {
                JS_FreeValue(ctx, clock);
            }
            JS_FreeValue(ctx, text);
        } else {
            JS_FreeValue(ctx, text);
        }
        if (JSValue buttons = r.Get("buttons"); JS_IsObject(buttons)) {
            const Reader b{ctx, buttons};
            out.show_corners = b.Bool("corners", true);
            JSValue pills = b.Get("pills");
            if (JS_IsBool(pills)) {
                out.show_pills = JS_ToBool(ctx, pills) != 0;
            } else if (JS_IsArray(pills)) {
                int64_t n = 0;
                JS_GetLength(ctx, pills, &n);
                for (int64_t k = 0; k < n && k < 12; ++k) {
                    JSValue p = JS_GetPropertyUint32(ctx, pills, static_cast<uint32_t>(k));
                    if (JS_IsObject(p)) {
                        const Reader pr{ctx, p};
                        out.pills.push_back({pr.Str("action"), pr.Str("label")});
                    }
                    JS_FreeValue(ctx, p);
                }
            }
            JS_FreeValue(ctx, pills);
            JS_FreeValue(ctx, buttons);
        } else {
            JS_FreeValue(ctx, buttons);
        }
        if (JSValue cursor = r.Get("cursor"); JS_IsObject(cursor)) {
            const Reader c{ctx, cursor};
            out.cursor_file = c.Str("image");
            float a = 0, b = 0;
            if (c.Pair("hotspot", a, b)) {
                out.cursor_hot_x = static_cast<int>(a), out.cursor_hot_y = static_cast<int>(b);
            }
            out.cursor_size = std::clamp(static_cast<int>(c.Num("size", 48)), 8, 256);
            out.cursor_player = c.Bool("player", false);
            out.cursor_player_text = c.Str("playerText", "P1");
            out.cursor_player_color = c.Color("playerColor", out.cursor_player_color);
            JS_FreeValue(ctx, cursor);
        } else {
            JS_FreeValue(ctx, cursor);
        }
    }
    JS_FreeValue(ctx, root);
    JS_FreeContext(ctx);
    JS_FreeRuntime(rt);
    return ok;
}

const BuiltinStyle* Builtin(const std::string& id) {
    for (const BuiltinStyle& b : kBuiltinStyles) {
        if (id == b.id) {
            return &b;
        }
    }
    return nullptr;
}

// ---------------------------------------------------------------------------------------------- drawing a background

float Hash(int a, int b) {
    u32 h = static_cast<u32>(a) * 374761393u + static_cast<u32>(b) * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return static_cast<float>((h ^ (h >> 16)) & 0xFFFF) / 65535.0f;
}

u32 Faded(u32 color, float alpha) {
    const float a = ((color >> 24) & 0xFF) / 255.0f * std::clamp(alpha, 0.0f, 1.0f);
    return WithAlpha(color, static_cast<u8>(a * 255.0f + 0.5f));
}

/// A picture into a rectangle, in software: the nearest pixel, its alpha kept.
void BlitSoft(Canvas& c, const Image& img, float x0, float y0, float x1, float y1, float u0, float v0, float u1, float v1, float alpha) {
    const int xa = std::max(0, static_cast<int>(x0)), xb = std::min(c.Width(), static_cast<int>(std::ceil(x1)));
    const int ya = std::max(0, static_cast<int>(y0)), yb = std::min(c.Height(), static_cast<int>(std::ceil(y1)));
    if (xa >= xb || ya >= yb || x1 <= x0 || y1 <= y0) {
        return;
    }
    for (int y = ya; y < yb; ++y) {
        const float v = v0 + (v1 - v0) * ((y + 0.5f - y0) / (y1 - y0));
        const int vy = std::clamp(static_cast<int>(v * img.h), 0, img.h - 1);
        for (int x = xa; x < xb; ++x) {
            const float u = u0 + (u1 - u0) * ((x + 0.5f - x0) / (x1 - x0));
            const int ux = ((static_cast<int>(std::floor(u * img.w)) % img.w) + img.w) % img.w;
            const u32 px = img.px[static_cast<std::size_t>(vy) * img.w + ux];
            const u32 a = static_cast<u32>(((px >> 24) & 0xFF) * std::clamp(alpha, 0.0f, 1.0f));
            if (a > 0) {
                c.Blend(x, y, px | 0xFF000000u, static_cast<u8>(a));
            }
        }
    }
}

void Picture(Canvas& c, const Image& img, float x0, float y0, float x1, float y1, float u0, float v0, float u1, float v1, float alpha) {
    if (GpuSink* gpu = GpuFor(c)) {
        gpu->Picture(img, x0, y0, x1, y1, u0, v0, u1, v1, alpha);
    } else {
        BlitSoft(c, img, x0, y0, x1, y1, u0, v0, u1, v1, alpha);
    }
}

/// A soft disc: its middle `inner`, fading to `outer` at its edge.
void SoftDisc(Canvas& c, float cx, float cy, float r, u32 inner, u32 outer) {
    if (GpuSink* gpu = GpuFor(c)) {
        constexpr int kSides = 24;
        float xy[kSides * 6];
        u32 col[kSides * 3];
        for (int k = 0; k < kSides; ++k) {
            const float a0 = 6.2831853f * k / kSides, a1 = 6.2831853f * (k + 1) / kSides;
            xy[6 * k] = cx, xy[6 * k + 1] = cy;
            xy[6 * k + 2] = cx + r * std::cos(a0), xy[6 * k + 3] = cy + r * std::sin(a0);
            xy[6 * k + 4] = cx + r * std::cos(a1), xy[6 * k + 5] = cy + r * std::sin(a1);
            col[3 * k] = inner, col[3 * k + 1] = outer, col[3 * k + 2] = outer;
        }
        gpu->Triangles(xy, col, kSides * 3);
        return;
    }
    // (software: a few rings, from the edge inwards)
    for (int ring = 4; ring >= 1; --ring) {
        const float t = ring / 4.0f;
        FillDisc(c, cx, cy, r * t, MixColor(inner, outer, t * t));
    }
}

/// A ribbon across the screen: its middle line a sine, `thick` tall, the colour strongest in its middle.
void Ribbon(Canvas& c, float base, float amplitude, float wavelength, float phase, float thick, u32 color) {
    const int W = c.Width();
    constexpr int kStep = 16;
    if (GpuSink* gpu = GpuFor(c)) {
        std::vector<float> xy;
        std::vector<u32> col;
        const u32 clear = WithAlpha(color, 0);
        for (int x = 0; x < W; x += kStep) {
            const float x1 = static_cast<float>(std::min(W, x + kStep));
            const float m0 = base + amplitude * std::sin(x / wavelength * 6.2831853f + phase);
            const float m1 = base + amplitude * std::sin(x1 / wavelength * 6.2831853f + phase);
            for (int half = 0; half < 2; ++half) {
                const float e = half == 0 ? -thick / 2 : thick / 2;
                const float pts[12] = {static_cast<float>(x), m0, x1, m1, x1, m1 + e, static_cast<float>(x), m0, x1, m1 + e,
                                       static_cast<float>(x), m0 + e};
                const u32 cs[6] = {color, color, clear, color, clear, clear};
                xy.insert(xy.end(), pts, pts + 12);
                col.insert(col.end(), cs, cs + 6);
            }
        }
        gpu->Triangles(xy.data(), col.data(), static_cast<int>(col.size()));
        return;
    }
    const u8 a = static_cast<u8>((color >> 24) & 0xFF);
    for (int x = 0; x < W; x += 4) {
        const float m = base + amplitude * std::sin(x / wavelength * 6.2831853f + phase);
        for (int k = -2; k <= 2; ++k) { // (five bands, faint at the edges)
            const float band = thick / 5.0f;
            const u8 ba = static_cast<u8>(a * (1.0f - std::abs(k) / 3.0f));
            c.FillRect(x, static_cast<int>(m + k * band - band / 2), 4, static_cast<int>(band + 1), WithAlpha(color, ba));
        }
    }
}

void DrawLayer(Canvas& c, const Style& style, StyleLayer& l, float time, float floor, const Image* selected_art) {
    const float W = static_cast<float>(c.Width()), H = static_cast<float>(c.Height());
    float alpha = l.alpha;
    if (l.pulse_period > 0.0f) {
        const float t = 0.5f + 0.5f * std::sin(time / l.pulse_period * 6.2831853f);
        alpha *= l.pulse_min + (l.pulse_max - l.pulse_min) * t;
    }
    if (l.type == "gradient") {
        const float y0 = l.from_floor ? floor : l.from * H, y1 = l.to_floor ? floor : l.to * H;
        if (y1 > y0) {
            FillGradientV(c, 0, static_cast<int>(y0), c.Width(), static_cast<int>(std::ceil(y1 - y0)), Faded(l.top, alpha),
                          Faded(l.bottom, alpha));
        }
    } else if (l.type == "image") {
        if (!l.loaded) {
            l.loaded = true;
            const std::string path = OnCard(style.folder + "/" + l.file);
            const bool gif = l.file.size() > 4 && (l.file.substr(l.file.size() - 4) == ".gif" || l.file.substr(l.file.size() - 4) == ".GIF");
            if (gif) {
                Images::LoadAnimation(path, l.frames, l.delays_ms, 1280);
                l.total_ms = 0;
                for (int d : l.delays_ms) {
                    l.total_ms += d;
                }
            } else {
                Image img;
                if (Images::LoadPicture(path, img, 1920)) {
                    l.frames.push_back(std::move(img));
                }
            }
        }
        if (l.frames.empty()) {
            return;
        }
        std::size_t frame = 0;
        if (l.frames.size() > 1 && l.total_ms > 0) {
            int at = static_cast<int>(std::fmod(time * 1000.0f, static_cast<float>(l.total_ms)));
            while (frame + 1 < l.frames.size() && at >= l.delays_ms[frame]) {
                at -= l.delays_ms[frame++];
            }
        }
        const Image& img = l.frames[frame];
        const float iw = static_cast<float>(img.w), ih = static_cast<float>(img.h);
        float x0 = 0, y0 = 0, x1 = W, y1 = H, u0 = 0, v0 = 0, u1 = 1, v1 = 1;
        if (l.fit == "contain" || l.fit == "cover") {
            const float s = l.fit == "cover" ? std::max(W / iw, H / ih) : std::min(W / iw, H / ih);
            const float w = iw * s, h = ih * s;
            x0 = (W - w) * l.x, y0 = (H - h) * l.y, x1 = x0 + w, y1 = y0 + h;
        } else if (l.fit == "tile") {
            u1 = W / iw, v1 = H / ih;
        }
        const float sx = l.scroll_x * time, sy = l.scroll_y * time;
        if (l.fit == "tile") {
            u0 -= sx / iw, u1 -= sx / iw, v0 -= sy / ih, v1 -= sy / ih;
        } else {
            x0 += std::fmod(sx, W), x1 += std::fmod(sx, W), y0 += std::fmod(sy, H), y1 += std::fmod(sy, H);
        }
        Picture(c, img, x0, y0, x1, y1, u0, v0, u1, v1, alpha);
    } else if (l.type == "waves") {
        for (int k = 0; k < l.count; ++k) {
            const float phase = time * l.speed * (1.0f + 0.35f * k) + k * 1.7f;
            const float base = l.y * H + (k - (l.count - 1) / 2.0f) * l.thickness * 0.35f;
            Ribbon(c, base, l.amplitude * (1.0f - 0.18f * k), l.wavelength * (1.0f + 0.22f * k), phase, l.thickness,
                   Faded(l.color, alpha * (1.0f - 0.15f * k)));
        }
    } else if (l.type == "bubbles") {
        for (int k = 0; k < l.count; ++k) {
            const float size = l.size_min + (l.size_max - l.size_min) * Hash(l.seed, k);
            const float span = H + 2 * size;
            const float rise = std::fmod(Hash(l.seed, k + 101) * span + time * l.speed * (0.5f + Hash(l.seed, k + 7)), span);
            const float x = Hash(l.seed, k + 53) * W + std::sin(time * 0.5f + k) * size * 0.4f;
            const float y = H + size - rise;
            SoftDisc(c, x, y, size, Faded(l.color, alpha * 0.55f), Faded(l.color, alpha * 0.10f));
        }
    } else if (l.type == "particles") {
        for (int k = 0; k < l.count; ++k) {
            const float size = l.size_min + (l.size_max - l.size_min) * Hash(l.seed, k);
            const float x = std::fmod(Hash(l.seed, k + 11) * W + time * l.speed * (0.3f + Hash(l.seed, k + 3)), W);
            const float y = Hash(l.seed, k + 29) * H + std::sin(time * 0.7f + k) * 6.0f;
            const float twinkle = 0.5f + 0.5f * std::sin(time * (1.0f + Hash(l.seed, k + 5) * 2.0f) + k);
            SoftDisc(c, x, y, size, Faded(l.color, alpha * twinkle), Faded(l.color, 0.0f));
        }
    } else if (l.type == "selected") {
        // the selected game's cover, large and faint behind everything (a picture's own blur: drawn small, then stretched)
        if (selected_art && !selected_art->Empty()) {
            const float iw = static_cast<float>(selected_art->w), ih = static_cast<float>(selected_art->h);
            const float s = std::max(W / iw, H / ih) * 1.08f;
            const float w = iw * s, h = ih * s;
            const float drift = std::sin(time * 0.15f) * W * 0.02f;
            Picture(c, *selected_art, (W - w) / 2 + drift, (H - h) * l.y, (W + w) / 2 + drift, (H - h) * l.y + h, 0, 0, 1, 1, alpha);
        }
    } else if (l.type == "glow") {
        SoftDisc(c, l.x * W, l.y * H, l.radius, Faded(l.color, alpha), Faded(l.color, 0.0f));
    }
}

} // namespace

// ---------------------------------------------------------------------------------------------- styles

std::vector<Style> LoadStyles() {
    std::vector<Style> out;
    for (const BuiltinStyle& b : kBuiltinStyles) {
        Style s;
        s.id = b.id;
        s.builtin = true;
        ParseStyle(b.json, s);
        s.layout_source = b.layout;
        out.push_back(std::move(s));
    }
    std::vector<std::string> folders = ListFolders(kStyles);
    std::sort(folders.begin(), folders.end());
    for (const std::string& id : folders) {
        const std::string folder = std::string{kStyles} + "/" + id;
        const std::string json = ReadText(folder + "/style.json");
        if (json.empty()) {
            continue;
        }
        Style s;
        s.id = id;
        s.folder = folder;
        if (ParseStyle(json, s)) {
            // its layout: its own file, or a built-in's ("builtin:<id>")
            if (s.layout_name.rfind("builtin:", 0) == 0) {
                if (const BuiltinStyle* b = Builtin(s.layout_name.substr(8))) {
                    s.layout_source = b->layout;
                } else {
                    s.problem = "its layout, " + s.layout_name + ", isn't one of the menu's";
                }
            } else {
                s.layout_source = ReadText(folder + "/" + s.layout_name);
                if (s.layout_source.empty()) {
                    s.problem = s.layout_name + " isn't in its folder";
                }
            }
        }
        // (the same id as a built-in: the card's is a copy that stands beside it, under its folder's name)
        for (const Style& other : out) {
            if (other.id == s.id) {
                s.id += " (card)";
            }
        }
        out.push_back(std::move(s));
    }
    return out;
}

bool CopyStyle(const Style& style, std::string& to, std::string& error) {
    const BuiltinStyle* b = style.builtin ? Builtin(style.id) : nullptr;
    if (!b) {
        error = "only the menu's own styles are copied: a style on the card is already a folder of files";
        return false;
    }
    MakeFolders(kStyles);
    for (int n = 1;; ++n) {
        to = std::string{kStyles} + "/" + style.id + (n == 1 ? "-copy" : "-copy" + std::to_string(n));
        if (!Exists(to)) {
            break;
        }
    }
    MakeFolders(to);
    // (its style.json as it is, less "native": the copy is drawn by its layout.js whatever draws the menu)
    std::string json = b->json;
    if (const std::size_t at = json.find("\"native\""); at != std::string::npos) {
        const std::size_t end = json.find('\n', at);
        json.erase(at, end == std::string::npos ? std::string::npos : end - at + 1);
    }
    if (!WriteText(to + "/style.json", json) || !WriteText(to + "/layout.js", b->layout)) {
        error = "the card couldn't be written to";
        return false;
    }
    return true;
}

void ApplyStyleColors(const Style& style) {
    for (const auto& [role, color] : style.colors) {
        if (u32* slot = ColorRole(role)) {
            *slot = color;
        }
    }
}

bool DrawStyleBackground(Canvas& c, Style& style, float time, float floor, const Image* selected_art) {
    if (style.background.empty()) {
        return false;
    }
    for (StyleLayer& l : style.background) {
        DrawLayer(c, style, l, time, floor, selected_art);
    }
    return true;
}

const Image* StyleCursor(Style& style) {
    if (style.cursor_file.empty()) {
        return nullptr;
    }
    if (!style.cursor_loaded) {
        style.cursor_loaded = true;
        Images::LoadPicture(OnCard(style.folder + "/" + style.cursor_file), style.cursor, 256);
    }
    return style.cursor.Empty() ? nullptr : &style.cursor;
}

// ---------------------------------------------------------------------------------------------- layout.js

struct StyleScript::Impl {
    JSRuntime* rt{};
    JSContext* ctx{};
    JSValue layout{JS_UNDEFINED};
    std::chrono::steady_clock::time_point deadline;
};

namespace {
int Interrupt(JSContext*, void* opaque) {
    // (the deadline of the call under way)
    return std::chrono::steady_clock::now() > *static_cast<std::chrono::steady_clock::time_point*>(opaque) ? 1 : 0;
}

std::string ExceptionText(JSContext* ctx) {
    JSValue e = JS_GetException(ctx);
    const char* s = JS_ToCString(ctx, e);
    std::string out = s ? s : "an error";
    JS_FreeCString(ctx, s);
    JSValue stack = JS_GetPropertyStr(ctx, e, "stack");
    if (JS_IsString(stack)) {
        const char* st = JS_ToCString(ctx, stack);
        if (st && *st) {
            out += " (" + std::string{st} + ")";
        }
        JS_FreeCString(ctx, st);
    }
    JS_FreeValue(ctx, stack);
    JS_FreeValue(ctx, e);
    for (char& ch : out) {
        if (ch == '\n') {
            ch = ' ';
        }
    }
    return out;
}
} // namespace

StyleScript::StyleScript() : impl(std::make_unique<Impl>()) {}
StyleScript::~StyleScript() { Unload(); }

void StyleScript::Unload() {
    if (impl->ctx) {
        JS_FreeValue(impl->ctx, impl->layout);
        JS_FreeContext(impl->ctx);
    }
    if (impl->rt) {
        JS_FreeRuntime(impl->rt);
    }
    impl->layout = JS_UNDEFINED;
    impl->ctx = nullptr;
    impl->rt = nullptr;
    loaded.clear();
}

bool StyleScript::Load(const Style& style, std::string& error) {
    Unload();
    impl->rt = JS_NewRuntime();
    JS_SetMemoryLimit(impl->rt, 32u << 20);
    JS_SetMaxStackSize(impl->rt, 256u << 10);
    JS_SetInterruptHandler(impl->rt, Interrupt, &impl->deadline);
    impl->ctx = JS_NewContext(impl->rt);
    impl->deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(500);
    const std::string name = style.builtin ? style.id + "/layout.js" : style.folder + "/" + style.layout_name;
    JSValue r = JS_Eval(impl->ctx, style.layout_source.c_str(), style.layout_source.size(), name.c_str(), JS_EVAL_TYPE_GLOBAL);
    if (JS_IsException(r)) {
        error = name + ": " + ExceptionText(impl->ctx);
        Unload();
        return false;
    }
    JS_FreeValue(impl->ctx, r);
    JSValue global = JS_GetGlobalObject(impl->ctx);
    impl->layout = JS_GetPropertyStr(impl->ctx, global, "layout");
    JS_FreeValue(impl->ctx, global);
    if (!JS_IsFunction(impl->ctx, impl->layout)) {
        error = name + " has no function layout(ctx)";
        Unload();
        return false;
    }
    loaded = style.id;
    return true;
}

bool StyleScript::Layout(const LayoutInput& in, std::vector<LayoutItem>& out, std::string& error) {
    out.clear();
    if (!impl->ctx) {
        error = "no layout is loaded";
        return false;
    }
    JSContext* ctx = impl->ctx;
    JSValue arg = JS_NewObject(ctx);
    const auto num = [&](const char* key, double v) { JS_SetPropertyStr(ctx, arg, key, JS_NewFloat64(ctx, v)); };
    num("count", in.count);
    num("position", in.position);
    num("selected", in.selected);
    num("time", in.time);
    num("flip", in.flip);
    num("x", in.x);
    num("y", in.y);
    num("width", in.w);
    num("height", in.h);
    num("centerX", in.x + in.w / 2.0);
    num("caseHeight", in.case_h);
    num("floor", in.floor);
    num("columns", in.columns);
    num("screenWidth", kPanelW);
    num("screenHeight", kPanelH);
    JS_SetPropertyStr(ctx, arg, "loop", JS_NewBool(ctx, in.loop));
    JS_SetPropertyStr(ctx, arg, "gpu", JS_NewBool(ctx, in.gpu));
    // (a frame's budget: a script that takes longer is stopped)
    impl->deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(40);
    JSValue result = JS_Call(ctx, impl->layout, JS_UNDEFINED, 1, &arg);
    JS_FreeValue(ctx, arg);
    if (JS_IsException(result)) {
        error = "layout(): " + ExceptionText(ctx);
        return false;
    }
    if (!JS_IsArray(result)) {
        JS_FreeValue(ctx, result);
        error = "layout() didn't give an array";
        return false;
    }
    int64_t n = 0;
    JS_GetLength(ctx, result, &n);
    n = std::min<int64_t>(n, 400);
    out.reserve(static_cast<std::size_t>(n));
    for (int64_t k = 0; k < n; ++k) {
        JSValue e = JS_GetPropertyUint32(ctx, result, static_cast<uint32_t>(k));
        if (JS_IsObject(e)) {
            const Reader r{ctx, e};
            LayoutItem item;
            item.place = static_cast<int>(std::lround(r.Num("place", 0)));
            item.x = static_cast<float>(r.Num("x", 0));
            item.y = static_cast<float>(r.Num("y", 0));
            item.h = static_cast<float>(r.Num("h", in.case_h));
            item.yaw = static_cast<float>(r.Num("yaw", 0));
            item.pitch = static_cast<float>(r.Num("pitch", 0));
            item.roll = static_cast<float>(r.Num("roll", 0));
            item.shade = static_cast<float>(r.Num("shade", 0));
            item.aspect = static_cast<float>(r.Num("aspect", 0.615));
            item.depth = static_cast<float>(r.Num("depth", 0.105));
            item.plain = r.Bool("plain", false);
            item.reflect = r.Bool("reflect", true);
            item.z = static_cast<float>(r.Num("z", static_cast<double>(k)));
            item.icon = r.Str("art") == "icon";
            item.gloss = static_cast<float>(r.Num("gloss", 0));
            item.outline = r.Bool("outline", false);
            if (JSValue lab = r.Get("label"); JS_IsObject(lab)) {
                const Reader lr{ctx, lab};
                item.label = true;
                item.label_dx = static_cast<float>(lr.Num("dx", 0));
                item.label_dy = static_cast<float>(lr.Num("dy", 0));
                item.label_size = std::clamp(static_cast<int>(lr.Num("size", 18)), 8, 64);
                item.label_align = lr.Str("align", "center");
                item.label_sub = lr.Bool("sub", false);
                item.label_alpha = static_cast<float>(lr.Num("alpha", 1));
                JS_FreeValue(ctx, lab);
            } else {
                JS_FreeValue(ctx, lab);
            }
            if (item.h > 1.0f && std::isfinite(item.x) && std::isfinite(item.y)) {
                out.push_back(item);
            }
        }
        JS_FreeValue(ctx, e);
    }
    JS_FreeValue(ctx, result);
    return true;
}

} // namespace Flow
