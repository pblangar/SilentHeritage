#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace sh {

struct BarTouchMetrics {
  int left = 16;
  int right = 16;
  int height = 48;
  float slop = 12;  // Logical radius of the captured tap.
  int padding = 4;
  int safe_left = 12;
  int safe_right = 12;

  bool operator==(const BarTouchMetrics&) const = default;
};

// SDL's safe area and scale expressed in window coordinates. The renderer
// letterboxes the whole logical picture, including any side fill.
inline BarTouchMetrics bar_touch_metrics(int width, int height, int safe_left, int safe_right,
                                         int logical_width, int logical_height, float window_units_per_dp) {
  constexpr int kFallbackInset = BarTouchMetrics{}.left;
  constexpr int kTapHeightDp = 48;
  constexpr int kTapSlopDp = 12;
  constexpr int kTapPaddingDp = 4;
  constexpr int kMinTouchInset = BarTouchMetrics{}.safe_left;
  if (width <= 0 || height <= 0 || window_units_per_dp <= 0) {
    return {};
  }
  const float scale = std::min(static_cast<float>(width) / logical_width, static_cast<float>(height) / logical_height);
  const float edge = (width - logical_width * scale) * 0.5f;
  const int left = static_cast<int>(std::ceil((safe_left - edge) / scale));
  const int right = static_cast<int>(std::ceil((width - edge - safe_right) / scale));
  const float logical_per_dp = window_units_per_dp / scale;
  return {.left = std::max(kFallbackInset, left),
          .right = std::max(kFallbackInset, right),
          .height = static_cast<int>(std::ceil(kTapHeightDp * logical_per_dp)),
          .slop = kTapSlopDp * logical_per_dp,
          .padding = static_cast<int>(std::ceil(kTapPaddingDp * logical_per_dp)),
          .safe_left = std::max(kMinTouchInset, left),
          .safe_right = std::max(kMinTouchInset, right)};
}

struct BarTouchTarget {
  std::uint64_t id;
  float slop;
  bool over_chart = false;
};

}  // namespace sh
