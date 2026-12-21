#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace sh {

struct BarTouchMetrics {
  int left = 16;
  int right = 16;
  int height = 48;
  int slop = 8;

  bool operator==(const BarTouchMetrics&) const = default;
};

// SDL's safe area and scale expressed in window coordinates. The renderer
// letterboxes the whole logical picture, including any side fill.
inline BarTouchMetrics bar_touch_metrics(int width, int height, int safe_left, int safe_right,
                                         int logical_width, int logical_height, float window_units_per_dp) {
  constexpr int kFallbackInset = BarTouchMetrics{}.left;
  constexpr int kTapHeightDp = 48;
  constexpr int kTapSlopDp = 8;
  if (width <= 0 || height <= 0 || window_units_per_dp <= 0) {
    return {};
  }
  const float scale = std::min(static_cast<float>(width) / logical_width, static_cast<float>(height) / logical_height);
  const float edge = (width - logical_width * scale) * 0.5f;
  return {.left = std::max(kFallbackInset, static_cast<int>(std::ceil((safe_left - edge) / scale))),
          .right = std::max(kFallbackInset, static_cast<int>(std::ceil((width - edge - safe_right) / scale))),
          .height = static_cast<int>(std::ceil(kTapHeightDp * window_units_per_dp / scale)),
          .slop = static_cast<int>(std::ceil(kTapSlopDp * window_units_per_dp / scale))};
}

struct BarTouchTarget {
  std::uint64_t id;
  int slop;
};

}  // namespace sh
