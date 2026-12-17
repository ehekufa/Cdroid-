#pragma once

#include <cstdint>
#include <string_view>
#include <vector>

namespace cdroid {

std::vector<std::uint32_t> decode_utf8(std::string_view text);

struct GlyphBitmap {
    int width{0}, height{0}, offset_x{0}, offset_y{0}, advance{0};
    std::vector<std::uint8_t> alpha;
};

// Loads TrueType/OpenType fonts via stb_truetype. Font data is owned by this object.
class Font {
public:
    explicit Font(const char* file_path);
    explicit Font(std::vector<std::uint8_t> data);
    ~Font();
    Font(Font&&) noexcept;
    Font& operator=(Font&&) noexcept;
    Font(const Font&) = delete;
    Font& operator=(const Font&) = delete;

    GlyphBitmap rasterize(std::uint32_t codepoint, float pixel_height) const;
    int measure_text(std::string_view utf8, float pixel_height) const;
    int line_height(float pixel_height) const;
private:
    struct Impl;
    Impl* impl_;
};

} // namespace cdroid
