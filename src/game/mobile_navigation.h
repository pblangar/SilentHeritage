#pragma once

#include <array>
#include <optional>
#include <vector>

#include "platform/display.h"

namespace sh {

class Font;
class GameClock;

enum class NavigationAction { kConn, kPeriscope, kChart, kOrders, kCrewLog };

struct NavigationLayout {
  ScreenRect tab;
  ScreenRect tab_hit;
  std::array<ScreenRect, 5> buttons;
  ScreenRect clock;
  bool operator==(const NavigationLayout&) const = default;
};

NavigationLayout navigation_layout(const OverlayViewport& viewport);

struct NavigationClockHands {
  std::array<int, 2> hour;
  std::array<int, 2> minute;
};

NavigationClockHands navigation_clock_hands(const GameClock& time);

// Owns a touch from its emulated press until the last real finger lifts.
// Only real finger releases can select a target. Suppression cancels the
// action while draining an already owned gesture.
class MobileNavigation {
 public:
  enum class State { kSuppressed, kClosed, kOpen };

  void configure(const OverlayViewport& viewport, bool available, bool crew_log, bool chart_pinch = false);
  void close();
  bool input(const InputEvent& event);
  std::optional<NavigationAction> take_action();
  std::optional<IndexedOverlay> draw(const Font& font, const GameClock& time, bool red);
  State state() const { return state_; }

 private:
  int target_at(int x, int y) const;
  bool begin(int x, int y);
  void move(int x, int y);
  void release(int x, int y);

  NavigationLayout layout_{};
  State state_ = State::kSuppressed;
  bool focused_ = true;
  bool crew_log_ = false;
  bool owned_ = false;
  bool chart_pinch_ = false;
  bool share_fingers_ = false;
  bool discard_mouse_up_ = false;
  bool physical_ = false;
  int target_ = -1;
  int threshold_ = 8;
  std::array<int, 2> start_{};
  std::vector<std::int64_t> fingers_;
  std::optional<NavigationAction> action_;
  Image8 layer_;
};

}  // namespace sh
