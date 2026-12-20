#include "game/mobile_navigation.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <string_view>
#include <utility>

#include "game/command_bar.h"
#include "gfx/text.h"
#include "sim/clock.h"
#include "ui/draw.h"

namespace sh {
namespace {

constexpr int kTab = 5;
constexpr int kDiameter = 104;
constexpr int kRadius = kDiameter / 2;
constexpr std::array<std::string_view, 5> kLabels{"CONN", "PERISCOPE", "CHART", "ORDERS", "CREW LOG"};

bool contains(const ScreenRect& r, int x, int y) {
  return x >= r.x && x < r.x + r.w && y >= r.y && y < r.y + r.h;
}

std::array<int, 2> radial(double turns, int length) {
  const double angle = 2 * std::numbers::pi * turns;
  return {static_cast<int>(std::lround(length * std::sin(angle))),
          static_cast<int>(std::lround(-length * std::cos(angle)))};
}

enum Ink : std::uint8_t { kRim = 1, kMetal, kLight, kFace, kPaper, kHands, kMuted };

Palette colours(bool red) {
  Palette p;
  const std::array<Rgb, 7> normal{{{30, 25, 16}, {109, 91, 56}, {163, 140, 91}, {53, 49, 37},
                                   {230, 215, 164}, {234, 195, 86}, {139, 128, 104}}};
  const std::array<Rgb, 7> dim{{{30, 11, 9}, {100, 34, 26}, {154, 59, 43}, {57, 21, 17},
                                {223, 126, 91}, {241, 161, 98}, {132, 70, 53}}};
  std::ranges::copy(red ? dim : normal, p.colors.begin() + 1);
  return p;
}

void plate(Image8& image, ScreenRect r, bool down) {
  image.fill_rect(r.x, r.y, r.w, r.h, kRim);
  image.fill_rect(r.x + 1, r.y + 1, r.w - 2, r.h - 2, down ? kMetal : kLight);
  image.fill_rect(r.x + 3, r.y + 3, r.w - 6, r.h - 6, down ? kFace : kMetal);
  image.fill_rect(r.x + 3, r.y + r.h - 3, r.w - 4, 2, kRim);
}

void label(Image8& image, const Font& font, std::string_view text, int x, int y, Ink ink, int max_width,
           int max_scale) {
  GlyphColourTable map;
  map.fill(ink);
  map[0] = map[255] = 255;
  const int w = font.text_width(text);
  if (w == 0) {
    return;
  }
  const int scale = std::clamp(max_width / w, 1, max_scale);
  const int left = x - w * scale / 2;
  const int top = y - font.height() * scale / 2;
  if (scale == 1) {
    gui_draw_text(Viewport::full(image), left, top, font, text, &map);
    return;
  }
  Image8 glyphs(w, font.height());
  gui_draw_text(Viewport::full(glyphs), 0, 0, font, text, &map);
  for (int gy = 0; gy < glyphs.height(); ++gy) {
    for (int gx = 0; gx < w; ++gx) {
      if (const auto c = glyphs.at(gx, gy); c != 0) {
        image.fill_rect(left + gx * scale, top + gy * scale, scale, scale, c);
      }
    }
  }
}

void draw_clock(Image8& image, int x, int y, const Font& font, const GameClock& time) {
  const auto vp = Viewport::full(image);
  for (int dy = -kRadius; dy < kRadius; ++dy) {
    for (int dx = -kRadius; dx < kRadius; ++dx) {
      const int rr = dx * dx + dy * dy;
      if (rr >= kRadius * kRadius) {
        continue;
      }
      const Ink ink = rr > 50 * 50 ? kRim : rr > 47 * 47 ? (dy < 0 ? kLight : kMetal)
                                                       : rr > 45 * 45 ? kRim : kFace;
      image.set(x + dx, y + dy, ink);
    }
  }
  for (int i = 0; i < 12; ++i) {
    const auto a = radial(i / 12.0, i % 3 == 0 ? 37 : 40);
    const auto b = radial(i / 12.0, 44);
    ui::draw_line(vp, x + a[0], y + a[1], x + b[0], y + b[1], kPaper);
  }
  label(image, font, "12", x, y - 28, kPaper, 20, 1);
  label(image, font, "3", x + 31, y, kPaper, 12, 1);
  label(image, font, "6", x, y + 29, kPaper, 12, 1);
  label(image, font, "9", x - 31, y, kPaper, 12, 1);
  const auto hands = navigation_clock_hands(time);
  ui::draw_line(vp, x, y, x + hands.minute[0], y + hands.minute[1], kHands);
  for (int shift = -1; shift <= 1; ++shift) {
    ui::draw_line(vp, x + shift, y, x + hands.hour[0], y + hands.hour[1], kPaper);
  }
  image.fill_rect(x - 2, y - 2, 5, 5, kLight);
  image.set(x, y, kRim);
}

}  // namespace

NavigationLayout navigation_layout(const OverlayViewport& viewport) {
  const auto& safe = viewport.safe;
  const int bottom = std::min(kCommandBarTop, safe.y + safe.h);
  const int middle = safe.y + (bottom - safe.y) / 2;
  const int target = static_cast<int>(std::ceil(48 * viewport.logical_per_dp));
  const int height = std::min(std::max(64, target), (bottom - safe.y - 36) / 5);
  constexpr int gap = 6;
  constexpr int width = 134;
  const int tab_hit = std::clamp(target, 44, 80);
  const int x = safe.x + tab_hit + 8;
  const int y = middle - (5 * height + 4 * gap) / 2;
  const int tab_x = safe.x + 2;
  NavigationLayout out{.tab = {tab_x, middle - 20, 12, 40},
                       .tab_hit = {tab_x, middle - tab_hit / 2, tab_hit, tab_hit},
                       .buttons = {},
                       .clock = {x + width + 10, middle - kRadius, kDiameter, kDiameter}};
  if (height < 28 || out.clock.x + kDiameter > safe.x + safe.w) {
    return {};
  }
  for (int row = 0; row < 5; ++row) {
    out.buttons[static_cast<std::size_t>(row)] = {x, y + row * (height + gap), width, height};
  }
  return out;
}

NavigationClockHands navigation_clock_hands(const GameClock& time) {
  const double minute = time.minute() + time.second() / 60.0;
  return {radial((time.hour() % 12 + minute / 60) / 12, 23), radial(minute / 60, 36)};
}

void MobileNavigation::configure(const OverlayViewport& viewport, bool available, bool crew_log,
                                 bool chart_pinch) {
  const NavigationLayout next = navigation_layout(viewport);
  chart_pinch_ = chart_pinch;
  if (layout_ != next || crew_log_ != crew_log) {
    close();
    layout_ = next;
    crew_log_ = crew_log;
  }
  threshold_ = std::clamp(static_cast<int>(std::ceil(8 * viewport.logical_per_dp)), 6, 14);
  if (!available || !focused_ || layout_.tab.w == 0) {
    close();
    state_ = State::kSuppressed;
  } else if (state_ == State::kSuppressed) {
    state_ = State::kClosed;
  }
}

void MobileNavigation::close() {
  if (state_ != State::kSuppressed) {
    state_ = State::kClosed;
  }
  target_ = -1;
  action_.reset();
}

int MobileNavigation::target_at(int x, int y) const {
  if (state_ == State::kOpen) {
    for (std::size_t i = 0; i < layout_.buttons.size(); ++i) {
      if (contains(layout_.buttons[i], x, y)) {
        return static_cast<int>(i);
      }
    }
  }
  return contains(layout_.tab_hit, x, y) ? kTab : -1;
}

bool MobileNavigation::begin(int x, int y) {
  if (state_ == State::kSuppressed) {
    return false;
  }
  target_ = target_at(x, y);
  if (target_ == 4 && !crew_log_) {
    target_ = -1;
    return true;
  }
  if (state_ == State::kClosed && target_ < 0 && !action_) {
    return false;
  }
  start_ = {x, y};
  const int dx = x - layout_.clock.x - kRadius;
  const int dy = y - layout_.clock.y - kRadius;
  if (target_ < 0 && state_ == State::kOpen && dx * dx + dy * dy >= kRadius * kRadius) {
    close();
  }
  return true;
}

void MobileNavigation::move(int x, int y) {
  if (std::abs(x - start_[0]) > threshold_ || std::abs(y - start_[1]) > threshold_) {
    target_ = -1;
  }
}

void MobileNavigation::release(int x, int y) {
  move(x, y);
  const int target = std::exchange(target_, -1);
  if (target < 0 || target != target_at(x, y) || state_ == State::kSuppressed || action_) {
    return;
  }
  if (target == kTab) {
    state_ = state_ == State::kOpen ? State::kClosed : State::kOpen;
  } else {
    close();
    action_ = static_cast<NavigationAction>(target);
  }
}

bool MobileNavigation::input(const InputEvent& e) {
  switch (e.type) {
    case EventType::kFocusLost:
      focused_ = false;
      close();
      state_ = State::kSuppressed;
      discard_mouse_up_ = discard_mouse_up_ || owned_;
      fingers_.clear();
      share_fingers_ = false;
      owned_ = false;
      return false;
    case EventType::kFocusGained:
      focused_ = true;
      return false;
    case EventType::kKeyDown:
      close();
      return false;
    case EventType::kMouseDown:
      if (!e.from_touch) {
        // Close before handing keyboard and mouse controls back to the game.
        if (state_ == State::kOpen || owned_) {
          physical_ = true;
          close();
          return true;
        }
        return false;
      }
      discard_mouse_up_ = false;
      if (fingers_.empty() && !owned_) {
        owned_ = begin(e.x, e.y);
        // The normal chart needs raw fingers for pinch. With the panel
        // closed it can see these without a mouse down or up on the map.
        // Another finger cancels the tab tap.
        share_fingers_ = owned_ && chart_pinch_ && state_ == State::kClosed && target_ == kTab;
      } else if (owned_) {
        target_ = -1;
      }
      return owned_;
    case EventType::kMouseMove:
      return e.from_touch ? owned_ || state_ == State::kOpen : physical_ || owned_;
    case EventType::kMouseUp:
      return e.from_touch ? owned_ || std::exchange(discard_mouse_up_, false)
                          : std::exchange(physical_, false) || owned_;
    case EventType::kFingerDown:
      if (!fingers_.empty()) {
        target_ = -1;
      }
      // A raw down normally follows SDL's emulated mouse down. If the
      // gesture was passed through, a later finger cannot claim it.
      if (std::ranges::find(fingers_, e.finger) == fingers_.end()) {
        fingers_.push_back(e.finger);
      }
      return owned_ && !share_fingers_;
    case EventType::kFingerMove:
      if (owned_) {
        move(e.x, e.y);
      }
      return owned_ && !share_fingers_;
    case EventType::kFingerUp: {
      if (std::erase(fingers_, e.finger) == 0) {
        return owned_ || discard_mouse_up_;
      }
      const bool consumed = owned_ && !share_fingers_;
      if (owned_ && e.cancelled) {
        close();
      }
      if (fingers_.empty() && std::exchange(owned_, false)) {
        if (!e.cancelled) {
          release(e.x, e.y);
        }
      }
      return consumed;
    }
    default:
      return false;
  }
}

std::optional<NavigationAction> MobileNavigation::take_action() {
  return std::exchange(action_, std::nullopt);
}

std::optional<IndexedOverlay> MobileNavigation::draw(const Font& font, const GameClock& time, bool red) {
  if (state_ == State::kSuppressed) {
    return std::nullopt;
  }
  const bool open = state_ == State::kOpen;
  const int x = layout_.tab.x;
  const int y = open ? layout_.buttons.front().y : layout_.tab.y;
  const int w = open ? layout_.clock.x + kDiameter - x : layout_.tab.w;
  const int h = open ? layout_.buttons.back().y + layout_.buttons.back().h - y : layout_.tab.h;
  if (layer_.width() != w || layer_.height() != h) {
    layer_ = Image8(w, h);
  } else {
    layer_.fill(0);
  }
  const auto local = [x, y](ScreenRect r) { return ScreenRect{r.x - x, r.y - y, r.w, r.h}; };
  const auto tab = local(layout_.tab);
  plate(layer_, tab, target_ == kTab);
  const int centre = tab.y + tab.h / 2;
  const auto vp = Viewport::full(layer_);
  const int tip = open ? 3 : 8;
  const int tail = open ? 8 : 3;
  ui::draw_line(vp, tail, centre - 4, tip, centre, kPaper);
  ui::draw_line(vp, tip, centre, tail, centre + 4, kPaper);
  if (open) {
    for (std::size_t i = 0; i < kLabels.size(); ++i) {
      const auto r = local(layout_.buttons[i]);
      const bool down = target_ == static_cast<int>(i);
      plate(layer_, r, down);
      label(layer_, font, kLabels[i], r.x + r.w / 2 + down, r.y + r.h / 2 + down,
            i == 4 && !crew_log_ ? kMuted : kPaper, r.w - 18, 2);
    }
    draw_clock(layer_, layout_.clock.x - x + kRadius, layout_.clock.y - y + kRadius, font, time);
  }
  return IndexedOverlay{.image = layer_, .palette = colours(red), .x = x, .y = y};
}

}  // namespace sh
