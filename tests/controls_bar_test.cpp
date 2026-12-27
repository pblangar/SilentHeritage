// The extended command bar and menus on HIST01's conn: the command bar
// styles (ORDERS in the bar, - and + around the time compression, touches
// a little above the bar), the menus closing on a click outside them, and
// the original bar and menus with the improvements off.
#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <SDL3/SDL.h>

#include <algorithm>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

#include "assets/fnt.h"
#include "core/features.h"
#include "game/command_bar.h"
#include "game/extended_config.h"
#include "game/mission_session.h"
#include "game/stations/chart.h"
#include "game_data.h"
#include "platform/display.h"
#include "sim/clock.h"
#include "stations_control_fixture.h"
#include "ui/skin.h"

namespace sh {

namespace {

// The conn's bar from the right: 1MC, then ORDERS and the compression.
constexpr int kBarY = 0x1cb;
constexpr int k1mcX = 640 - 72;
constexpr int kOrdersX = k1mcX - 73;
constexpr int kCompressionX = kOrdersX - 73;

// A HIST01 rig on the conn with `features`, the ORDERS hook recording.
struct BarRig {
  BarRig(const Install& install, Features features, int width = 640, std::optional<BarTouchMetrics> touch = {})
      : rig(install, "SCEN/HIST01.SCN", {}, width, touch) {
    rig.screen->ui_state().features = features;
    rig.screen->bar().on_orders = [this](const ui::Rect& r) { orders.push_back(r); };
    rig.frames(1);
    rig.settle();
    // The bar is built when the conn opens: again, with the hook set.
    rig.key(0x3b00);  // F1
    rig.frames(2);
  }
  GameClock& clock() { return rig.mission().sim().clock(); }

  test::ControlRig rig;
  std::vector<ui::Rect> orders;
};

Features style(CommandBarStyle s) {
  Features f;
  f.command_bar = s;
  return f;
}

}  // namespace

TEST_CASE("controls: the command bar styles", "[controls]") {
  // The classic game's: the floating button and the original bar.
  CHECK(Features::classic().command_bar == CommandBarStyle::kOrdersButton);
  CHECK(Features::classic().floating_orders());
  CHECK(Features::extended().command_bar == CommandBarStyle::kBarOrdersTime);
  const Features plain = style(CommandBarStyle::kOriginal);
  CHECK(!plain.floating_orders());
  CHECK(!plain.orders_in_bar());
  CHECK(style(CommandBarStyle::kBarOrders).orders_in_bar());
  CHECK(!style(CommandBarStyle::kBarOrders).bar_time_buttons());
  CHECK(style(CommandBarStyle::kBarOrdersTime).bar_time_buttons());
}

TEST_CASE("controls: ORDERS in the bar opens the panel above it", "[controls][stations]") {
  SH_REQUIRE_INSTALL(install);
  BarRig b(install, style(CommandBarStyle::kBarOrders));
  b.rig.click(kOrdersX + 30, kBarY + 10);
  REQUIRE(b.orders.size() == 1);
  CHECK(b.orders[0].x0 == kOrdersX);
  CHECK(b.orders[0].y0 == kBarY);
  // A touch a few pixels above the bar still takes it (where the station
  // has no hotspot).
  b.rig.click(kOrdersX + 30, kBarY - 2);
  CHECK(b.orders.size() == 2);
  // The compression button left of it still opens its menu.
  b.rig.click(kCompressionX + 30, kBarY + 10);
  b.rig.frames(2);
  CHECK(b.rig.screen->env().modals.modal_active());
}

TEST_CASE("controls: - and + around the bar's time compression", "[controls][stations]") {
  SH_REQUIRE_INSTALL(install);
  BarRig b(install, style(CommandBarStyle::kBarOrdersTime));
  b.rig.save("controls_bar_orders_time");
  const std::int32_t start = b.clock().requested_compression();
  // + on its plate, then a little right of it and above the bar.
  b.rig.click(kCompressionX + 60, kBarY + 10);
  CHECK(b.clock().requested_compression() == start * 2);
  b.rig.click(kCompressionX + 49, kBarY - 2);
  CHECK(b.clock().requested_compression() == start * 4);
  // - a little right of its plate.
  b.rig.click(kCompressionX + 22, kBarY + 10);
  CHECK(b.clock().requested_compression() == start * 2);
  CHECK(!b.rig.screen->env().modals.modal_active());
  // The middle still opens the TIME COMPRESSION box.
  b.rig.click(kCompressionX + 36, kBarY + 10);
  b.rig.frames(2);
  CHECK(b.rig.screen->env().modals.modal_active());
}

TEST_CASE("controls: off, the bar is the original", "[controls][stations][content]") {
  SH_REQUIRE_GAME_DATA(install);
  BarRig improved(install, style(CommandBarStyle::kOrdersButton));
  test::ControlRig plain(install);
  plain.frames(1);
  plain.settle();
  plain.key(0x3b00);
  plain.frames(2);
  // No ORDERS: the compression button is next to 1MC; a press above the
  // bar is not the bar's.
  const std::int32_t start = improved.clock().requested_compression();
  improved.rig.click(kOrdersX + 30, kBarY - 2);
  CHECK(improved.orders.empty());
  CHECK(!improved.rig.screen->env().modals.modal_active());
  improved.rig.click(kOrdersX + 60, kBarY + 10);
  improved.rig.frames(2);
  CHECK(improved.orders.empty());
  CHECK(improved.rig.screen->env().modals.modal_active());
  CHECK(improved.clock().requested_compression() == start);
  // The bar's pixels are the original's.
  const Image8& a = improved.rig.screen->screen();
  const Image8& p = plain.screen->screen();
  bool same = true;
  for (int y = kBarY; y < 480; ++y) {
    for (int x = 0; x < 640; ++x) {
      same = same && a.at(x, y) == p.at(x, y);
    }
  }
  CHECK(same);
}

TEST_CASE("controls: a click outside the 1MC and time compression boxes closes them", "[controls][stations]") {
  SH_REQUIRE_INSTALL(install);
  Features f;
  f.outside_click_closes = true;
  BarRig b(install, f);
  // 1MC (the bar's right button): outside its box, it closes; the game
  // runs again.
  b.rig.click(k1mcX + 30, kBarY + 10);
  b.rig.frames(2);
  REQUIRE(b.rig.screen->env().modals.modal_active());
  b.rig.click(20, 20);
  b.rig.frames(2);
  CHECK(!b.rig.screen->env().modals.modal_active());
  CHECK(b.rig.screen->in_play());
  // TIME COMPRESSION: + in the box, then outside: closed, the new
  // compression kept.
  const std::int32_t start = b.clock().requested_compression();
  b.rig.click(kOrdersX + 30, kBarY + 10);
  b.rig.frames(2);
  REQUIRE(b.rig.screen->env().modals.modal_active());
  b.rig.click(0x97 + 0xfa + 10, 0xc3 + 0x2f + 8);
  b.rig.frames(1);
  CHECK(b.clock().requested_compression() == start * 2);
  b.rig.click(600, 60);
  b.rig.frames(2);
  CHECK(!b.rig.screen->env().modals.modal_active());
  CHECK(b.clock().requested_compression() == start * 2);
}

TEST_CASE("controls: off, a click outside the 1MC box leaves it open", "[controls][stations]") {
  SH_REQUIRE_INSTALL(install);
  BarRig b(install, Features::classic());
  b.rig.click(k1mcX + 30, kBarY + 10);
  b.rig.frames(2);
  REQUIRE(b.rig.screen->env().modals.modal_active());
  b.rig.click(20, 20);
  b.rig.frames(2);
  CHECK(b.rig.screen->env().modals.modal_active());
}

}  // namespace sh

namespace sh {

TEST_CASE("controls: the improved bar's message letters are a pixel closer", "[controls][content]") {
  SH_REQUIRE_GAME_DATA(install);
  const Font msg = Font::load(install, "ART/MSG.FNT");
  const std::string text = "OOD: Ship spotted, bearing 093.";
  const GlyphColourTable identity = ui::GuiResources::identity_table();
  Image8 normal(400, 20, 0);
  Image8 tight(400, 20, 0);
  gui_draw_text(Viewport::full(normal), 6, 2, msg, text, &identity);
  draw_tight_text(Viewport::full(tight), 6, 2, msg, text, identity);
  const auto right = [](const Image8& im) {
    int r = -1;
    for (int y = 0; y < im.height(); ++y) {
      for (int x = 0; x < im.width(); ++x) {
        if (im.at(x, y) != 0) {
          r = std::max(r, x);
        }
      }
    }
    return r;
  };
  // The same first letter, the line shorter by a pixel a letter.
  for (int y = 0; y < 20; ++y) {
    for (int x = 0; x < 6 + msg.glyph_width('O') - 1; ++x) {
      CHECK(normal.at(x, y) == tight.at(x, y));
    }
  }
  CHECK(right(tight) == right(normal) - static_cast<int>(text.size() - 1));
}

}  // namespace sh

namespace sh {

TEST_CASE("controls: the command bar labels fit the options pages", "[controls]") {
  SH_REQUIRE_INSTALL(install);
  // The in-mission page's GUI_S.FNT labels (182 px plates) and the main
  // menu's MENU_B.FNT ones (198 px).
  const Font small = Font::load(install, "ART/GUI_S.FNT");
  const Font bold = Font::load(install, "ART/MENU_B.FNT");
  for (const CommandBarStyle s : {CommandBarStyle::kOriginal, CommandBarStyle::kOrdersButton,
                                  CommandBarStyle::kBarOrders, CommandBarStyle::kBarOrdersTime}) {
    CHECK(small.text_width(command_bar_label(s)) <= 178);
    CHECK(bold.text_width(command_bar_label(s)) <= 190);
  }
  for (const FeatureChoice& c : kDesktopCommandBarChoices) {
    CHECK(small.text_width(c.label) <= 178);
    CHECK(bold.text_width(c.label) <= 190);
  }
}

}  // namespace sh

// --- The MISSION menu (`Features::mission_menu`) ------------------------------

namespace sh {

namespace {

// The GAME OPTIONS dialog's rectangle (cmd_game_options' dialog 0x1200c8).
constexpr ui::Rect kGameOptionsBox{0x9d, 0x1c, 0x9d + 0x141 - 1, 0x1c + 0x19c - 1};

// A HIST01 rig on the conn, the mission menu set to `on`, counting the
// saves its `on_save` runs (none when `can_save` is false).
struct MenuRig {
  MenuRig(const Install& install, bool on, bool can_save = true) : rig(install) {
    Features f = Features::for_build();
    f.mission_menu = on;
    rig.screen->ui_state().features = f;
    if (can_save) {
      rig.screen->bar().on_save = [this] { ++saves; };
    }
    rig.frames(1);
    rig.settle();
    rig.frames(2);
  }
  bool menu_open() { return rig.screen->env().modals.modal_active(); }
  std::vector<std::uint8_t> pixels(const ui::Rect& r) const {
    std::vector<std::uint8_t> out;
    for (int y = r.y0; y <= r.y1; ++y) {
      for (int x = r.x0; x <= r.x1; ++x) {
        out.push_back(rig.screen_image.at(x, y));
      }
    }
    return out;
  }

  test::ControlRig rig;
  int saves = 0;
};

constexpr std::uint16_t kEsc = 0x011b;
constexpr std::uint16_t kDown = 0x5000;
constexpr std::uint16_t kEnter = 0x1c0d;

}  // namespace

TEST_CASE("mission menu: Game Options opens Alt-O's page, then the game", "[controls][stations]") {
  SH_REQUIRE_INSTALL(install);
  MenuRig esc(install, true);
  esc.rig.key(kEsc);
  REQUIRE(esc.menu_open());
  esc.rig.save("mission_menu");
  esc.rig.key(0x2267);  // 'g'
  esc.rig.frames(2);
  REQUIRE(esc.menu_open());
  MenuRig alt(install, true);
  alt.rig.key(0x1800);  // Alt-O
  alt.rig.frames(2);
  REQUIRE(alt.menu_open());
  CHECK((esc.pixels(kGameOptionsBox) == alt.pixels(kGameOptionsBox)));
  // Closing it goes back to the game, not to the menu.
  esc.rig.key(kEsc);
  esc.rig.frames(2);
  CHECK(!esc.menu_open());
  CHECK(esc.rig.screen->in_play());
}

TEST_CASE("mission menu: Save Mission runs GAME OPTIONS' save, then the game", "[controls][stations]") {
  SH_REQUIRE_INSTALL(install);
  MenuRig m(install, true);
  m.rig.key(kEsc);
  m.rig.key(0x1f73);  // 's'
  m.rig.frames(2);
  CHECK(m.saves == 1);
  CHECK(!m.menu_open());
  CHECK(m.rig.screen->in_play());
  // The arrows go down the column: Cancel, Game Options, Save Mission.
  m.rig.key(kEsc);
  m.rig.key(kDown);
  m.rig.key(kDown);
  m.rig.key(kEnter);
  m.rig.frames(2);
  CHECK(m.saves == 2);
  CHECK(m.rig.screen->in_play());
}

TEST_CASE("mission menu: Save Mission is disabled when saving is not allowed", "[controls][stations]") {
  SH_REQUIRE_INSTALL(install);
  MenuRig m(install, true, false);
  m.rig.key(kEsc);
  m.rig.key(0x1f73);  // 's': nothing
  m.rig.frames(2);
  CHECK(m.menu_open());
  // Down from Game Options skips it to Abort, which asks.
  m.rig.key(kDown);
  m.rig.key(kDown);
  m.rig.key(kEnter);
  m.rig.frames(2);
  REQUIRE(m.menu_open());
  m.rig.key(0x1579);  // 'y': YES
  CHECK(m.rig.mission().end_code() == 1);
}

TEST_CASE("mission menu: Abort and Return To Base act as END MISSION?'s, in its places", "[controls][stations]") {
  SH_REQUIRE_INSTALL(install);
  // END MISSION?'s rows on the screen (box at y 0xb3, cells at 0x4d and
  // 0x65).
  constexpr int kAbortY = 0xb3 + 0x4d + 8;
  constexpr int kReturnY = 0xb3 + 0x65 + 8;
  for (const bool on : {false, true}) {
    MenuRig m(install, on);
    m.rig.key(kEsc);
    m.rig.click(320, kAbortY);
    m.rig.frames(2);
    CHECK(m.rig.mission().end_code() == 0);
    REQUIRE(m.menu_open());
    m.rig.key(0x1579);  // 'y': YES
    CHECK(m.rig.mission().end_code() == 1);
  }
  // Return To Base: the same answer with the menu as without.
  MenuRig plain(install, false);
  MenuRig menu(install, true);
  for (MenuRig* m : {&plain, &menu}) {
    m->rig.key(kEsc);
    m->rig.click(320, kReturnY);
    m->rig.frames(2);
  }
  CHECK(menu.rig.mission().end_code() == plain.rig.mission().end_code());
  CHECK(menu.menu_open() == plain.menu_open());
  CHECK((menu.pixels(kGameOptionsBox) == plain.pixels(kGameOptionsBox)));
}

TEST_CASE("mission menu: off, END MISSION? has no options or save", "[controls][stations]") {
  SH_REQUIRE_INSTALL(install);
  MenuRig m(install, false);
  MenuRig menu(install, true);
  m.rig.key(kEsc);
  menu.rig.key(kEsc);
  // The original box: from y 0xb3, the menu's two rows taller above.
  const ui::Rect above{0xc9, 0xb3 - 0x30, 0xc9 + 0xef - 1, 0xb3 - 1};
  MenuRig closed(install, false);
  CHECK((m.pixels(above) == closed.pixels(above)));
  CHECK((menu.pixels(above) != closed.pixels(above)));
  m.rig.key(0x2267);  // 'g'
  m.rig.key(0x1f73);  // 's'
  m.rig.frames(2);
  CHECK(m.saves == 0);
  m.rig.key(kEsc);
  m.rig.frames(2);
  CHECK(!m.menu_open());
  CHECK(m.rig.screen->in_play());
}

}  // namespace sh

namespace sh {

TEST_CASE("mobile bottom bar: window safe area is projected into the logical picture", "[bottom-bar]") {
  CHECK(bar_touch_metrics(2340, 1080, 45, 2304, 1040, 480, 3) == BarTouchMetrics{20, 16, 64, 16, 6, 20, 16});
  // Here the unsafe pixels are already in the letterbox.
  CHECK(bar_touch_metrics(2340, 1080, 45, 2304, 640, 480, 3) == BarTouchMetrics{16, 16, 64, 16, 6, 12, 12});
  CHECK(bar_touch_metrics(0, 0, 0, 0, 640, 480, 0) == BarTouchMetrics{});
}

TEST_CASE("mobile bottom bar: graphics, spacing and targeting follow the station layout", "[bottom-bar][stations]") {
  SH_REQUIRE_INSTALL(install);
  Features f = style(CommandBarStyle::kBarOrdersTime);
  f.crew_log = true;
  f.wide_screen = true;
  const int width = GENERATE(640, 960);
  BarRig b(install, f, width, BarTouchMetrics{18, 19, 62, 10});
  auto& screen = *b.rig.screen;
  auto& bar = screen.bar();
  auto& gui = b.rig.gui;
  const int offset = screen.ui_state().bar_offset;
  REQUIRE(offset == (width - 640) / 2);
  const int right = width - offset - 19 - 72;
  const int left = right - 2 * 73;
  const int top = kBarY - (62 - 20);
  // Pressing a visible pixel always selects its own button. The single
  // logical pixel between adjacent sprites belongs to neither button.
  for (int i = 0; i < 3; ++i) {
    const int x = right - i * 73;
    const auto visible = bar.mobile_tap(x, kBarY);
    REQUIRE(visible);
    const auto edge = bar.mobile_tap(x + 71, kBarY + 19);
    REQUIRE(edge);
    const auto& spot = gui.hotspots()[visible->event.hotspot];
    CHECK(spot.x0 == x);
    CHECK(spot.x1 == x + 71);
    CHECK(spot.y0 == kCommandBarTop);
    CHECK(spot.y1 == kCommandBarTop + 19);
    const auto centre = bar.mobile_tap(x + 36, kBarY + 10);
    REQUIRE(centre);
    CHECK(centre->event.hotspot == visible->event.hotspot);
    const auto bottom = bar.mobile_tap(x + 36, kBarY + 20);
    REQUIRE(bottom);
    CHECK(bottom->target.id == centre->target.id);
    CHECK_FALSE(bar.mobile_tap(x + 36, kBarY + 21));
    if (i < 2) {
      CHECK_FALSE(bar.mobile_tap(x - 1, kBarY + 10)); // Equidistant gap.
    }
    if (i > 0) {
      CHECK_FALSE(bar.mobile_tap(x + 72, kBarY + 10));
    }
  }

  // Inspect the actual bar strip, and the same Crew Log area a mouse uses.
  const Image8& pixels = offset ? screen.ui_state().bar_strip : screen.screen();
  const int row = offset ? 2 : kBarY + 2;
  for (int x = 0; x < 18; ++x) {
    CHECK(pixels.at(x, row) == 0);
  }
  const int log = gui.hotspots().hit_test(110 - offset, kBarY + 5);
  REQUIRE(log >= 0);
  CHECK(gui.hotspots()[log].x0 >= 18 + 4 + 0x45 - offset);
  CHECK(gui.hotspots()[log].x1 < left);
  CHECK_FALSE(bar.mobile_tap(110 - offset, kBarY + 5));
  const auto right_padding = bar.mobile_tap(right + 75, top);
  REQUIRE(right_padding);
  CHECK(right_padding->target.id == bar.mobile_tap(right + 71, kBarY + 10)->target.id);
  CHECK_FALSE(bar.mobile_tap(right + 76, top));

  // If SDL reports an unsafe right margin, padding must stop at it even
  // when the sprite uses the entire available width up to that edge.
  screen.ui_state().bar_touch->safe_right = 19;
  CHECK_FALSE(bar.mobile_tap(right + 72, kBarY + 10));
  screen.ui_state().bar_touch->safe_right = 12;

  const int orders = right - 73;
  // A station hotspot may occupy part of the expansion. Find a point that
  // is genuinely free near ORDERS and pass it through the real mission loop.
  std::optional<ControlBar::MobileTap> upper;
  for (int y = top; y < kBarY && !upper; ++y) {
    for (int x = orders; x < orders + 72 && !upper; ++x) {
      upper = bar.mobile_tap(x, y);
    }
  }
  REQUIRE(upper);
  CHECK_FALSE(bar.mobile_tap(upper->event.x, top - 1));
  CHECK_FALSE(bar.mobile_tap(orders - 1, upper->event.y));
  gui.events().post(upper->event);
  b.rig.frames(2);
  REQUIRE(b.orders.size() == 1);
  CHECK(b.orders.front().x0 == orders);
  CHECK(b.orders.front().y0 == kCommandBarTop);

  const int compression = b.clock().requested_compression();
  const auto faster = bar.mobile_tap(left + 60, kBarY + 10);
  REQUIRE(faster);
  gui.events().post(faster->event);
  b.rig.frames(2);
  CHECK(b.clock().requested_compression() == compression * 2);
  const auto slower = bar.mobile_tap(left + 10, kBarY + 10);
  REQUIRE(slower);
  CHECK(slower->target.id != faster->target.id);
  gui.events().post(slower->event);
  b.rig.frames(2);
  CHECK(b.clock().requested_compression() == compression);

  // Reopening, including after a viewport change, invalidates a queued tap.
  screen.stations().request_reopen();
  b.rig.frames(2);
  gui.events().post(upper->event);
  b.rig.frames(2);
  CHECK(b.orders.size() == 1);

  const auto centre = bar.mobile_tap(left + 36, kBarY + 10);
  REQUIRE(centre);
  const auto minus = bar.mobile_tap(left + 10, kBarY + 10);
  const auto plus = bar.mobile_tap(left + 60, kBarY + 10);
  REQUIRE(minus);
  REQUIRE(plus);
  CHECK(centre->target.id != plus->target.id);
  CHECK(centre->target.id != minus->target.id);
  const auto minus_edge = bar.mobile_tap(left + 23, kBarY + 10);
  const auto centre_left = bar.mobile_tap(left + 24, kBarY + 10);
  const auto centre_right = bar.mobile_tap(left + 47, kBarY + 10);
  const auto plus_edge = bar.mobile_tap(left + 48, kBarY + 10);
  REQUIRE(minus_edge);
  REQUIRE(centre_left);
  REQUIRE(centre_right);
  REQUIRE(plus_edge);
  CHECK(minus_edge->target.id == minus->target.id);
  CHECK(centre_left->target.id == centre->target.id);
  CHECK(centre_right->target.id == centre->target.id);
  CHECK(plus_edge->target.id == plus->target.id);
  gui.events().post(centre->event);
  b.rig.frames(2);
  CHECK(screen.env().modals.modal_active());
  CHECK_FALSE(bar.mobile_tap(left + 36, kBarY + 10));
  CHECK(b.clock().requested_compression() == compression);
}

TEST_CASE("mobile bottom bar: only actual view gestures reserve space above the bar", "[bottom-bar][stations]") {
  SH_REQUIRE_INSTALL(install);
  test::ControlRig rig(install);
  rig.screen.reset();
  const SaveDir saves(std::filesystem::temp_directory_path());
  const int width = GENERATE(640, 960);
  MissionSession session({.install = install, .paths = rig.paths, .exe = rig.exe, .tables = rig.tables,
                          .gui = rig.gui, .options = rig.options, .detail = rig.detail,
                          .features = Features::extended(), .screen_width = [width] { return width; },
                          .bar_touch = [](int) { return BarTouchMetrics{.height = 64}; }},
                         Mission::load(install, rig.tables, "SCEN/HIST01.SCN", {}), saves);
  auto& screen = session.screen();
  screen.bar().on_orders = [](const ui::Rect&) {};
  auto context = screen.mission().sim().context();
  screen.mission().player().toggle_periscope(context);
  const auto select = [&](StationId id) {
    screen.stations().select(id);
    for (int i = 0; i < 25; ++i) {
      rig.tick += 5;
      REQUIRE(screen.frame(5));
    }
    REQUIRE(screen.stations().current() == id);
  };

  select(StationId::kBridge);
  const int right = width - 16 - 36;
  REQUIRE(screen.stations().get(StationId::kBridge)->view_drag_at(right, 100));
  CHECK_FALSE(screen.bar().mobile_tap(right, 100));
  const auto free = screen.bar().mobile_tap(right, 420);
  REQUIRE(free);
  REQUIRE(screen.bar().mobile_tap(right, 469));
  CHECK(free->target.id == screen.bar().mobile_tap(right, 469)->target.id);

  select(StationId::kScope);
  REQUIRE(screen.stations().get(StationId::kScope)->view_drag_at(600, 420));
  REQUIRE(screen.bar().mobile_tap(600, 469));
  CHECK_FALSE(screen.bar().mobile_tap(600, 420));
  const int orders = width - screen.ui_state().bar_offset - 16 - 36 - 3 * 73;
  REQUIRE(screen.bar().mobile_tap(orders, 469));
  CHECK(screen.bar().mobile_tap(orders - 24, 420));

  select(StationId::kChart);
  const auto visible = screen.bar().mobile_tap(right, 469);
  const auto above = screen.bar().mobile_tap(right, 415);
  REQUIRE(visible);
  REQUIRE(above);
  CHECK(above->target.over_chart);
  CHECK(above->target.id == visible->target.id);
  CHECK_FALSE(screen.bar().mobile_tap(right, 414));
  CHECK_FALSE(screen.bar().mobile_tap(width - 16 - 73, 440));

  // Sharing the map's backdrop does not bypass a real hotspot or the
  // magnifier's placement click.
  ui::Dialog priority(rig.gui, right - 5, 430, 10, 15, 0, &rig.gui.screen());
  priority.emplace<ui::Area>(0, 0, 9, 14, nullptr, nullptr);
  priority.open();
  CHECK_FALSE(screen.bar().mobile_tap(right, 435));
  priority.close();
  auto& chart = dynamic_cast<ChartStation&>(*screen.stations().get(StationId::kChart));
  chart.zoom_box_grow();
  REQUIRE(chart.zoom_box() != 0);
  CHECK_FALSE(screen.bar().mobile_tap(right, 440));
}

TEST_CASE("mobile bottom bar: SDL consumes one touch and emits only a valid tap", "[bottom-bar]") {
  SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
  Display display("test", 1, Scaling::kSharp, true, 1920, 960);
  const Palette palette;
  const int frame = GENERATE(640, 960);
  display.present(Image8(frame, kScreenHeight), palette);
  while (display.poll()) {
  }
  int count = 0;
  SDL_Window** windows = SDL_GetWindows(&count);
  REQUIRE(count == 1);
  const SDL_WindowID window = SDL_GetWindowID(windows[0]);
  SDL_free(windows);
  const int offset = (960 - frame) / 2;
  // At this renderer scale 2 window units per dp gives one logical px per dp.
  const float slop = bar_touch_metrics(1920, 960, 0, 1920, 960, 480, 2).slop;
  bool original_available = true;
  display.set_bar_touch_target([&, offset](int x, int y) -> std::optional<BarTouchTarget> {
    const int column = x + offset;
    if (!original_available || column < 800 || column > 944 || column == 872 || y < 420 || y >= 479) {
      return std::nullopt;
    }
    return BarTouchTarget{column < 872 ? 1u : 2u, slop};
  });

  const auto emulated = [window](Uint32 type, int x, int y) {
    SDL_Event e{};
    e.type = type;
    e.button.windowID = window;
    e.button.which = SDL_TOUCH_MOUSEID;
    e.button.button = SDL_BUTTON_LEFT;
    e.button.x = 2 * (x + 0.25f);
    e.button.y = 2 * (y + 0.25f);
    REQUIRE(SDL_PushEvent(&e));
  };
  const auto finger = [window](Uint32 type, int x, int y, Sint64 id = 1) {
    SDL_Event e{};
    e.type = type;
    e.tfinger.windowID = window;
    e.tfinger.touchID = 1;
    e.tfinger.fingerID = id;
    e.tfinger.x = (x + 0.25f) / 960;
    e.tfinger.y = (y + 0.25f) / 480;
    REQUIRE(SDL_PushEvent(&e));
  };

  const int x = 870;
  const int y = 425;
  emulated(SDL_EVENT_MOUSE_BUTTON_DOWN, x, y);
  finger(SDL_EVENT_FINGER_DOWN, x, y);
  CHECK_FALSE(display.poll());

  SECTION("a stationary lift becomes exactly one bar activation") {
    emulated(SDL_EVENT_MOUSE_BUTTON_UP, x, y);
    finger(SDL_EVENT_FINGER_UP, x, y);
    const auto event = display.poll();
    REQUIRE(event);
    CHECK(event->type == EventType::kBarTap);
    CHECK(event->bar_target == 1);
    CHECK(event->x == x - offset);
    CHECK(event->y == y);
  }
  SECTION("a drag that returns to the start cannot commit") {
    finger(SDL_EVENT_FINGER_MOTION, x, y - 15);
    emulated(SDL_EVENT_MOUSE_BUTTON_UP, x, y);
    finger(SDL_EVENT_FINGER_UP, x, y);
  }
  SECTION("small movement retains the original target even across a gap or another target") {
    const int dx = GENERATE(2, 5, 10, 12);  // gap, neighbor, natural motion, and the inclusive limit
    finger(SDL_EVENT_FINGER_MOTION, x + dx, y);
    emulated(SDL_EVENT_MOUSE_BUTTON_UP, x + dx, y);
    finger(SDL_EVENT_FINGER_UP, x + dx, y);
    const auto event = display.poll();
    REQUIRE(event);
    CHECK(event->type == EventType::kBarTap);
    CHECK(event->bar_target == 1);
    CHECK(event->x == x - offset);
  }
  SECTION("a lift just outside the original hitbox still commits") {
    emulated(SDL_EVENT_MOUSE_BUTTON_UP, x, y - 10);
    finger(SDL_EVENT_FINGER_UP, x, y - 10);
    const auto event = display.poll();
    REQUIRE(event);
    CHECK(event->type == EventType::kBarTap);
    CHECK(event->bar_target == 1);
  }
  SECTION("movement beyond the radius, including diagonal motion, cannot commit") {
    const int dy = GENERATE(13, 15, 9);
    const int dx = dy == 9 ? 9 : 0;
    emulated(SDL_EVENT_MOUSE_BUTTON_UP, x + dx, y + dy);
    finger(SDL_EVENT_FINGER_UP, x + dx, y + dy);
  }
  SECTION("a small lift cannot commit if the original target became unavailable") {
    original_available = false;
    emulated(SDL_EVENT_MOUSE_BUTTON_UP, x, y);
    finger(SDL_EVENT_FINGER_UP, x, y);
  }
  SECTION("a cancelled finger cannot commit") {
    emulated(SDL_EVENT_MOUSE_BUTTON_UP, x, y);
    finger(SDL_EVENT_FINGER_CANCELED, x, y);
  }
  SECTION("focus loss cancels the tap") {
    SDL_Event e{};
    e.type = SDL_EVENT_WINDOW_FOCUS_LOST;
    e.window.windowID = window;
    REQUIRE(SDL_PushEvent(&e));
    emulated(SDL_EVENT_MOUSE_BUTTON_UP, x, y);
    finger(SDL_EVENT_FINGER_UP, x, y);
    const auto focus = display.poll();
    REQUIRE(focus);
    CHECK(focus->type == EventType::kFocusLost);
  }
  SECTION("a two-finger gesture cannot commit as a single tap") {
    finger(SDL_EVENT_FINGER_DOWN, x - 5, y, 2);
    emulated(SDL_EVENT_MOUSE_BUTTON_UP, x, y);
    finger(SDL_EVENT_FINGER_UP, x, y);
    finger(SDL_EVENT_FINGER_UP, x - 5, y, 2);
  }
  CHECK_FALSE(display.poll());
}

TEST_CASE("mobile bottom bar: Chart strip distinguishes taps, pan and pinch", "[bottom-bar][precision]") {
  SH_REQUIRE_INSTALL(install);
  BarRig b(install, Features::extended(), 960, BarTouchMetrics{.height = 64});
  auto& screen = *b.rig.screen;
  auto& gui = b.rig.gui;
  gui.mouse().set_edges(ui::PointerEdges::kNone);
  b.rig.key(0x3f00);  // F5
  b.rig.settle();
  REQUIRE(screen.stations().current() == StationId::kChart);
  auto& chart = dynamic_cast<ChartStation&>(*screen.stations().get(StationId::kChart));

  SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
  Display display("test", 1, Scaling::kSharp, true, 1920, 960);
  display.present(screen.screen(), Palette{});
  while (display.poll()) {
  }
  display.set_bar_touch_target([&](int x, int y) -> std::optional<BarTouchTarget> {
    const auto tap = screen.bar().mobile_tap(x, y);
    return tap ? std::optional{tap->target} : std::nullopt;
  });
  const auto feed = [&] {
    while (const auto event = display.poll()) {
      if (event->type == EventType::kMouseDown || event->type == EventType::kMouseMove ||
          event->type == EventType::kMouseUp) {
        const auto buttons = event->type == EventType::kMouseDown ? ui::kButtonLeft
                             : event->type == EventType::kMouseUp ? 0
                                                                : gui.mouse().buttons();
        gui.mouse().update(event->x, event->y, static_cast<std::uint8_t>(buttons), 0, true, event->cancelled);
      } else if (event->type == EventType::kFingerDown || event->type == EventType::kFingerMove) {
        gui.mouse().touch(event->finger, event->x, event->y, event->type == EventType::kFingerDown);
      } else if (event->type == EventType::kFingerUp) {
        gui.mouse().lift(event->finger, event->cancelled);
      } else if (event->type == EventType::kBarTap) {
        const auto tap = screen.bar().mobile_tap(event->x, event->y);
        REQUIRE(tap);
        REQUIRE(tap->target.id == event->bar_target);
        gui.events().post(tap->event);
      }
    }
    b.rig.frames(2);
  };

  int count = 0;
  SDL_Window** windows = SDL_GetWindows(&count);
  REQUIRE(count == 1);
  const SDL_WindowID window = SDL_GetWindowID(windows[0]);
  SDL_free(windows);
  constexpr int orders = 960 - 16 - 72 - 73;
  constexpr int x = orders + 70;  // Near the edge shared with CONN.
  constexpr int y = 439;
  const auto mouse = [window](Uint32 type, int px, int py) {
    SDL_Event e{};
    e.type = type;
    e.button.windowID = window;
    e.button.which = SDL_TOUCH_MOUSEID;
    e.button.button = SDL_BUTTON_LEFT;
    e.button.x = 2 * (px + 0.25f);
    e.button.y = 2 * (py + 0.25f);
    REQUIRE(SDL_PushEvent(&e));
  };
  const auto finger = [window](Uint32 type, int px, int py, Sint64 id = 1) {
    SDL_Event e{};
    e.type = type;
    e.tfinger.windowID = window;
    e.tfinger.touchID = 1;
    e.tfinger.fingerID = id;
    e.tfinger.x = (px + 0.25f) / 960;
    e.tfinger.y = (py + 0.25f) / 480;
    REQUIRE(SDL_PushEvent(&e));
  };
  REQUIRE(screen.bar().mobile_tap(x, y));
  mouse(SDL_EVENT_MOUSE_BUTTON_DOWN, x, y);
  finger(SDL_EVENT_FINGER_DOWN, x, y);
  feed();
  CHECK(gui.mouse().buttons() == 0);
  REQUIRE(gui.mouse().touches().size() == 1);
  CHECK(b.orders.empty());

  SECTION("a short tap activates only ORDERS") {
    mouse(SDL_EVENT_MOUSE_BUTTON_UP, x + 5, y);
    finger(SDL_EVENT_FINGER_UP, x + 5, y);
    feed();
    REQUIRE(b.orders.size() == 1);
    CHECK(b.orders.front().x0 == orders);
    CHECK(screen.stations().current() == StationId::kChart);
  }
  SECTION("a drag pans instead of triggering ORDERS") {
    // The full synthetic chart fits horizontally at 1×, so give the
    // camera room to pan before measuring its position.
    chart.view().set_zoom(0x40000);
    chart.view().set_center((screen.mission().world().chart.width - 1) * 0x8000, chart.view().center_y());
    const auto centre = chart.view().center_x();
    finger(SDL_EVENT_FINGER_MOTION, x - 55, y);
    feed();
    CHECK((gui.mouse().buttons() & ui::kButtonLeft) != 0);
    CHECK(chart.view().center_x() > centre);
    mouse(SDL_EVENT_MOUSE_BUTTON_UP, x - 55, y);
    finger(SDL_EVENT_FINGER_UP, x - 55, y);
    feed();
    CHECK(b.orders.empty());
  }
  SECTION("a second finger keeps pinch available and suppresses the button") {
    const auto zoom = chart.view().zoom();
    finger(SDL_EVENT_FINGER_DOWN, x - 60, y - 10, 2);
    feed();
    finger(SDL_EVENT_FINGER_MOTION, x - 135, y - 20, 2);
    feed();
    CHECK(chart.view().zoom() > zoom);
    mouse(SDL_EVENT_MOUSE_BUTTON_UP, x, y);
    finger(SDL_EVENT_FINGER_UP, x, y);
    finger(SDL_EVENT_FINGER_UP, x - 135, y - 20, 2);
    feed();
    CHECK(b.orders.empty());
  }
  CHECK(gui.mouse().buttons() == 0);
  CHECK(gui.mouse().touches().empty());
}

}  // namespace sh
