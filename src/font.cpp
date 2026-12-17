#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"
#include "cdroid/font.hpp"

#include <fstream>
#include <iterator>
#include <stdexcept>
#include <utility>

namespace cdroid {
std::vector<std::uint32_t> decode_utf8(std::string_view text) {
    std::vector<std::uint32_t> out;
    for (std::size_t i = 0; i < text.size();) {
        const auto c = static_cast<unsigned char>(text[i++]);
        if (c < 0x80) { out.push_back(c); continue; }
        int count = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : c >= 0xC2 ? 1 : 0;
        if (count == 0 || i + count > text.size()) { out.push_back(0xFFFD); continue; }
        std::uint32_t cp = c & (count == 1 ? 0x1F : count == 2 ? 0x0F : 0x07);
        bool valid = true;
        for (int j = 0; j < count; ++j) {
            const auto tail = static_cast<unsigned char>(text[i++]);
            if ((tail & 0xC0) != 0x80) { valid = false; break; }
            cp = (cp << 6) | (tail & 0x3F);
        }
        out.push_back(valid ? cp : 0xFFFD);
    }
    return out;
}

struct Font::Impl { std::vector<std::uint8_t> bytes; stbtt_fontinfo info{}; };

Font::Font(const char* path) : Font([&] {
    if (!path) throw std::invalid_argument("font path is null");
    std::ifstream stream(path, std::ios::binary);
    if (!stream) throw std::runtime_error("unable to open font file");
    return std::vector<std::uint8_t>(std::istreambuf_iterator<char>(stream), {});
}()) {}

Font::Font(std::vector<std::uint8_t> data) : impl_(new Impl{std::move(data), {}}) {
    if (impl_->bytes.empty() || !stbtt_InitFont(&impl_->info, impl_->bytes.data(), 0)) {
        delete impl_;
        impl_ = nullptr;
        throw std::runtime_error("invalid TrueType/OpenType font");
    }
}
Font::~Font() { delete impl_; }
Font::Font(Font&& other) noexcept : impl_(std::exchange(other.impl_, nullptr)) {}
Font& Font::operator=(Font&& other) noexcept {
    if (this != &other) { delete impl_; impl_ = std::exchange(other.impl_, nullptr); }
    return *this;
}

GlyphBitmap Font::rasterize(std::uint32_t cp, float height) const {
    if (!impl_ || height <= 0) return {};
    int w = 0, h = 0, xoff = 0, yoff = 0, advance = 0, bearing = 0;
    const float scale = stbtt_ScaleForPixelHeight(&impl_->info, height);
    unsigned char* bitmap = stbtt_GetCodepointBitmap(&impl_->info, scale, scale,
        static_cast<int>(cp), &w, &h, &xoff, &yoff);
    stbtt_GetCodepointHMetrics(&impl_->info, static_cast<int>(cp), &advance, &bearing);
    GlyphBitmap result{w, h, xoff, yoff, static_cast<int>(advance * scale), {}};
    if (bitmap && w > 0 && h > 0) result.alpha.assign(bitmap, bitmap + static_cast<std::size_t>(w) * h);
    stbtt_FreeBitmap(bitmap, nullptr);
    return result;
}

int Font::measure_text(std::string_view text, float height) const {
    if (!impl_ || height <= 0) return 0;
    const float scale = stbtt_ScaleForPixelHeight(&impl_->info, height);
    int previous = 0, width = 0;
    for (auto cp : decode_utf8(text)) {
        int advance = 0, bearing = 0;
        const int glyph = stbtt_FindGlyphIndex(&impl_->info, static_cast<int>(cp));
        stbtt_GetGlyphHMetrics(&impl_->info, glyph, &advance, &bearing);
        if (previous) width += static_cast<int>(stbtt_GetGlyphKernAdvance(&impl_->info, previous, glyph) * scale);
        width += static_cast<int>(advance * scale);
        previous = glyph;
    }
    return width;
}

int Font::line_height(float height) const {
    if (!impl_ || height <= 0) return 0;
    int ascent = 0, descent = 0, gap = 0;
    stbtt_GetFontVMetrics(&impl_->info, &ascent, &descent, &gap);
    return static_cast<int>((ascent - descent + gap) * stbtt_ScaleForPixelHeight(&impl_->info, height));
}

} // namespace cdroid
