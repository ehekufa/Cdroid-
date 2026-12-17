#pragma once

#include "cdroid/canvas.hpp"

namespace cdroid::material3 {
// Baseline Material 3 light color roles (purple seed palette).
inline constexpr Color primary{0x67, 0x50, 0xA4, 0xFF};
inline constexpr Color on_primary{0xFF, 0xFF, 0xFF, 0xFF};
inline constexpr Color primary_container{0xE9, 0xDD, 0xFF, 0xFF};
inline constexpr Color on_primary_container{0x21, 0x00, 0x5D, 0xFF};
inline constexpr Color surface{0xFE, 0xF7, 0xFF, 0xFF};
inline constexpr Color on_surface{0x1D, 0x1B, 0x20, 0xFF};
inline constexpr Color surface_variant{0xE7, 0xE0, 0xEC, 0xFF};
inline constexpr Color outline{0x79, 0x75, 0x7F, 0xFF};
} // namespace cdroid::material3
