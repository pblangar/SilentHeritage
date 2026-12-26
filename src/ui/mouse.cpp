#include "ui/mouse.h"

#include <algorithm>

#include "gfx/sprite.h"
#include "ui/drag_gesture.h"

namespace sh::ui {

Mouse::Mouse(EventQueue& events, int width, int height) : events_(&events), width_(width), height_(height) {}

void Mouse::set_bounds(int width, int height) {
  width_ = width;
  height_ = height;
  x_ = std::clamp(x_, 0, width_ - 1);
  y_ = std::clamp(y_, 0, height_ - 1);
}

void Mouse::set_band(std::optional<ClipRect> band) {
  band_ = band;
  if (!in_band(y_)) {
    x_ = std::clamp(x_, 0, width_ - 1);
  }
}

void Mouse::set_band_rows(std::optional<std::pair<int, int>> rows) {
  band_rows_ = rows;
  if (!in_band(y_)) {
    x_ = std::clamp(x_, 0, width_ - 1);
  }
}

bool Mouse::in_band(int y) const {
  return band_ && (y >= band_->top || (band_rows_ && y >= band_rows_->first && y <= band_rows_->second));
}

bool Mouse::reaches(int x, int y) const {
  if (y < 0 || y >= height_) {
    return false;
  }
  return in_band(y) ? x >= band_->left && x <= band_->right : x >= 0 && x < width_;
}

void Mouse::update(int x, int y, std::uint8_t buttons, std::uint8_t shift, bool from_touch, bool cancelled) {
  if (pad_ && from_touch) {
    return;  // SDL also emulates a mouse with the first finger.
  }
  if (touchpad_pressed()) {
    // An external mouse cannot release the button held by CLICK.
    buttons |= kButtonLeft;
  }
  update_pointer(x, y, buttons, shift, false, from_touch, cancelled);
}

void Mouse::update_pointer(int x, int y, std::uint8_t buttons, std::uint8_t shift, bool touchpad,
                           bool from_touch, bool cancelled) {
  const std::uint8_t old_buttons = buttons_;
  buttons_ = buttons & (kButtonLeft | kButtonRight | kButtonMiddle);
  bool moved = false;
  if (frozen_ < 1) {
    pointer_x_ = x;
    pointer_y_ = y;
    const int ny = std::clamp(y, 0, height_ - 1);
    const int nx = in_band(ny) ? std::clamp(x, band_->left, band_->right) : std::clamp(x, 0, width_ - 1);
    moved = nx != x_ || ny != y_;
    x_ = nx;
    y_ = ny;
  }
  std::uint16_t flags = moved ? kEventMoved : 0;
  const auto edge = [&](std::uint8_t bit, std::uint16_t down, std::uint16_t up) {
    if ((buttons_ & bit) != (old_buttons & bit)) {
      flags |= (buttons_ & bit) != 0 ? down : up;
    }
  };
  edge(kButtonLeft, kEventLeftDown, kEventLeftUp);
  edge(kButtonRight, kEventRightDown, kEventRightUp);
  edge(kButtonMiddle, kEventMiddleDown, kEventMiddleUp);
  if (flags != 0) {
    Event e;
    e.flags = flags;
    e.touchpad = touchpad;
    e.from_touch = from_touch;
    e.cancelled = cancelled;
    e.shift = shift;
    e.buttons = buttons_;
    e.x = x_;
    e.y = y_;
    if (!events_->post(e) && touchpad) {
      // A stalled frame can fill the ring. Never leave a virtual press
      // captured when its motion or release could not be queued.
      interrupt_touch();
    }
  }
}

Event Mouse::key_event(std::uint16_t bios_word, std::uint8_t shift) const {
  Event e;
  e.flags = kEventKey;
  e.key = (bios_word & 0xff) == 0xe0 ? static_cast<std::uint16_t>(bios_word & 0xff00) : bios_word;
  e.shift = shift;
  e.buttons = static_cast<std::uint8_t>(((buttons_ & kButtonLeft) != 0 ? kKeyButtonLeft : 0) |
                                        ((buttons_ & kButtonRight) != 0 ? kKeyButtonRight : 0) |
                                        ((buttons_ & kButtonMiddle) != 0 ? kKeyButtonMiddle : 0));
  e.x = x_;
  e.y = y_;
  return e;
}

void Mouse::post_key(std::uint16_t bios_word, std::uint8_t shift) { events_->post(key_event(bios_word, shift)); }

void Mouse::post_back(std::uint8_t shift) {
  Event e = key_event(kKeyEsc, shift);
  e.back = true;
  events_->post(e);
}

void Mouse::post_wheel(int notches, std::uint8_t shift) {
  Event e;
  e.shift = shift;
  e.buttons = buttons_;
  e.x = x_;
  e.y = y_;
  e.wheel = notches;
  events_->post(e);
}

void Mouse::start_touchpad(int x, int y, TapTarget target) {
  if (pad_) {
    return;
  }
  // An absolute touch may still be down as the chart changes modes.
  buttons_ &= ~kButtonLeft;
  pad_ = Touchpad{};
  tap_target_ = std::move(target);
  touches_.clear();
  pointer_x_ = x_ = std::clamp(x, 0, width_ - 1);
  pointer_y_ = y_ = std::clamp(y, 0, height_ - 1);
}

void Mouse::stop_touchpad() {
  if (pad_) {
    events_->discard_touchpad();
    if (pad_->click) {
      buttons_ &= ~kButtonLeft;
    }
    tap_target_ = {};
    pad_.reset();
    touches_.clear();
  }
}

void Mouse::interrupt_touch() {
  if (pad_) {
    // Drop even a down/up pair still waiting in the GUI queue. A release
    // already seen by a dialog must not activate its button on cancellation.
    events_->discard_touchpad();
    if (pad_->click) {
      buttons_ &= ~kButtonLeft;
    }
    pad_ = Touchpad{};
    touches_.clear();
    Event e;
    e.flags = kEventLeftUp;
    e.touchpad = true;
    e.cancelled = true;
    e.x = x_;
    e.y = y_;
    events_->post(e);
  }
}

std::optional<std::array<Touch, 2>> Mouse::take_pinch_start() {
  return pad_ ? std::exchange(pad_->pinch_start, std::nullopt) : std::nullopt;
}

void Mouse::touch(std::int64_t id, int x, int y, bool down) {
  if (pad_ && pad_->click == id) {
    return;  // CLICK stays held wherever its owner moves.
  }
  for (Touch& t : touches_) {
    if (t.id == id) {
      // Hold small finger jitter on a button. Crossing the threshold
      // transfers the full delta, even when the finger later returns.
      if (pad_ && pad_->tap) {
        if (std::abs(x - t.x) <= kDragThreshold && std::abs(y - t.y) <= kDragThreshold) {
          return;
        }
        pad_->tap.reset();
      }
      const int dx = x - t.x;
      const int dy = y - t.y;
      t.x = x;
      t.y = y;
      if (pad_ && !pad_->navigating) {
        update_pointer(std::clamp(x_ + dx, 0, width_ - 1), std::clamp(y_ + dy, 0, height_ - 1), buttons_, 0, true);
      }
      return;
    }
  }
  if (pad_) {
    // Ignore orphan motion (e.g. after focus loss), extra fingers and
    // touches in letterboxing. A role is assigned only at contact start.
    if (!down || !reaches(x, y) || pad_->navigating) {
      return;
    }
    pad_->tap.reset();
    if (click_area().contains(x, y)) {
      if (!pad_->click && (buttons_ & kButtonLeft) == 0) {
        pad_->click = id;
        update_pointer(x_, y_, buttons_ | kButtonLeft, 0, true);
      }
      return;
    }
    if (!touches_.empty()) {
      if (pad_->click) {
        return;
      }
      pad_->navigating = true;
      pad_->pinch_start = std::array{touches_.front(), Touch{id, x, y}};
    } else if (tap_target_) {
      pad_->tap = tap_target_(x, y);
    }
  }
  touches_.push_back({id, x, y});
}

void Mouse::lift(std::int64_t id, bool cancelled, std::optional<std::array<int, 2>> at) {
  if (pad_ && pad_->click == id) {
    if (cancelled) {
      interrupt_touch();
    } else {
      pad_->click.reset();
      // Only an exit can be armed while CLICK is down. Releasing CLICK
      // before the exit finger must not finish the pending map gesture.
      update_pointer(x_, y_, buttons_ & ~kButtonLeft, 0, true, false, pad_->tap.has_value());
    }
    return;
  }
  const auto removed = std::erase_if(touches_, [id](const Touch& t) { return t.id == id; });
  if (pad_ && removed != 0) {
    if (cancelled) {
      interrupt_touch();
    } else if (touches_.empty()) {
      pad_->navigating = false;
      pad_->pinch_start.reset();
      if (const auto tap = std::exchange(pad_->tap, std::nullopt)) {
        const auto end = at.value_or(std::array{tap->x, tap->y});
        const auto target = tap_target_(end[0], end[1]);
        if (target && target->dialog == tap->dialog && target->hotspot == tap->hotspot &&
            std::abs(end[0] - tap->x) <= kDragThreshold && std::abs(end[1] - tap->y) <= kDragThreshold) {
          if (pad_->click) {
            interrupt_touch();  // A direct exit cancels any virtual press first.
          }
          events_->post(*tap);
        }
      }
    }
  }
}

void Mouse::set_cursor(const Shp& sprites, std::size_t frame) {
  sprites_ = &sprites;
  frame_ = frame;
}

void Mouse::show() {
  if (show_count_ != 0) {
    ++show_count_;
  }
}

void Mouse::hide() { --show_count_; }

std::optional<ClipRect> Mouse::cursor_rect() const {
  if (!shown() || sprites_ == nullptr) {
    return std::nullopt;
  }
  const SpriteFrame& f = sprites_->frame(frame_);
  ClipRect r{pointer_x_ + f.x0, pointer_y_ + f.y0, pointer_x_ + f.x1, pointer_y_ + f.y1};
  if (r.left > width_ - 1 || r.top > height_ - 1 || r.right < 0 || r.bottom < 0) {
    return std::nullopt;
  }
  r.left = std::max(r.left, 0);
  r.top = std::max(r.top, 0);
  r.right = std::min(r.right, width_ - 1);
  r.bottom = std::min(r.bottom, height_ - 1);
  return r;
}

bool Mouse::hidden_by_rect(const ClipRect& r) const {
  return hide_rect_ && !(r.right < hide_rect_->left || r.left > hide_rect_->right || r.bottom < hide_rect_->top ||
                         r.top > hide_rect_->bottom);
}

bool Mouse::reaches_beyond() const {
  if (!shown() || sprites_ == nullptr || !draws_cursor()) {
    return false;
  }
  const SpriteFrame& f = sprites_->frame(frame_);
  if (f.empty()) {
    return false;
  }
  if (const std::optional<ClipRect> r = cursor_rect(); r && hidden_by_rect(*r)) {
    return false;
  }
  return pointer_x_ + f.x0 < 0 || pointer_y_ + f.y0 < 0 || pointer_x_ + f.x1 >= width_ || pointer_y_ + f.y1 >= height_;
}

void Mouse::draw(Image8& frame) {
  // mouse_draw_cursor (0x590e4)
  erase(frame);
  if (cursor_beyond_) {
    cursor_beyond_(reaches_beyond() ? &sprites_->frame(frame_) : nullptr, pointer_x_, pointer_y_);
  }
  const std::optional<ClipRect> r = cursor_rect();
  if (!r || !draws_cursor() || hidden_by_rect(*r)) {
    return;
  }
  ClipRect c = *r;
  c.right = std::min(c.right, frame.width() - 1);
  c.bottom = std::min(c.bottom, frame.height() - 1);
  if (c.empty()) {
    return;
  }
  saved_rect_ = c;
  saved_.clear();
  for (int y = c.top; y <= c.bottom; ++y) {
    for (int x = c.left; x <= c.right; ++x) {
      saved_.push_back(frame.at(x, y));
    }
  }
  draw_sprite_clipped(Viewport::full(frame), sprites_->frame(frame_), pointer_x_, pointer_y_);
  drawn_ = true;
}

void Mouse::erase(Image8& frame) {
  // mouse_erase_cursor (0x592ff)
  if (!drawn_) {
    return;
  }
  std::size_t i = 0;
  for (int y = saved_rect_.top; y <= saved_rect_.bottom; ++y) {
    for (int x = saved_rect_.left; x <= saved_rect_.right; ++x) {
      frame.set(x, y, saved_[i++]);
    }
  }
  drawn_ = false;
}

}  // namespace sh::ui
