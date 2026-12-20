#include <catch2/catch_test_macros.hpp>

#include <SDL3/SDL.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <optional>

#include "game/mobile_navigation.h"
#include "game/station.h"
#include "game/stations/chart.h"
#include "game_data.h"
#include "platform/bios_keys.h"
#include "stations_control_fixture.h"

namespace sh {
namespace {

constexpr OverlayViewport kViewport{{0, 0, 1040, 480}, 1.33f};

std::array<int, 2> centre(ScreenRect r) { return {r.x + r.w / 2, r.y + r.h / 2}; }

InputEvent point(EventType type, std::array<int, 2> p, std::int64_t finger = 1, bool cancelled = false) {
  return {.type = type, .x = p[0], .y = p[1], .button = MouseButton::kLeft, .finger = finger,
          .from_touch = true, .cancelled = cancelled};
}

void down(MobileNavigation& nav, std::array<int, 2> p) {
  REQUIRE(nav.input(point(EventType::kMouseDown, p)));
  REQUIRE(nav.input(point(EventType::kFingerDown, p)));
}

void up(MobileNavigation& nav, std::array<int, 2> p, bool cancelled = false) {
  REQUIRE(nav.input(point(EventType::kMouseUp, p)));
  REQUIRE(nav.input(point(EventType::kFingerUp, p, 1, cancelled)));
}

void tap(MobileNavigation& nav, std::array<int, 2> p) {
  down(nav, p);
  up(nav, p);
}

TEST_CASE("Mobile navigation layout stays in the safe area above the original bar", "[mobile-nav]") {
  for (const ScreenRect safe : {ScreenRect{0, 0, 640, 480}, ScreenRect{34, 17, 1000, 440}}) {
    const auto layout = navigation_layout({safe, 1.34f});
    CHECK(layout.tab.x == safe.x + 2);
    CHECK(layout.tab_hit.w >= 48 * 1.34f);
    CHECK(layout.tab_hit.h > layout.tab.h);
    CHECK(layout.tab_hit.x + layout.tab_hit.w < layout.buttons[0].x);
    for (std::size_t i = 0; i < layout.buttons.size(); ++i) {
      const auto r = layout.buttons[i];
      CHECK(r.h >= 48 * 1.34f);
      CHECK(r.w == 134);
      CHECK(r.y >= safe.y);
      CHECK(r.y + r.h <= kCommandBarTop);
      if (i > 0) {
        CHECK(r.y > layout.buttons[i - 1].y + layout.buttons[i - 1].h);
      }
    }
    CHECK(layout.clock.x == layout.buttons[0].x + layout.buttons[0].w + 10);
    CHECK(layout.clock.w == layout.clock.h);
    CHECK(layout.clock.w == 104);
    CHECK(layout.clock.x + layout.clock.w <= safe.x + safe.w);
  }
  CHECK(navigation_layout({{0, 450, 640, 15}, 1}).tab.w == 0);
}

TEST_CASE("Mobile navigation opens and selects exactly once on real release", "[mobile-nav]") {
  MobileNavigation nav;
  nav.configure(kViewport, true, true);
  const auto layout = navigation_layout(kViewport);
  const auto tab = centre(layout.tab);
  down(nav, tab);
  CHECK(nav.state() == MobileNavigation::State::kClosed);
  CHECK(nav.input(point(EventType::kMouseUp, tab)));
  CHECK(nav.state() == MobileNavigation::State::kClosed);
  CHECK(nav.input(point(EventType::kFingerUp, tab)));
  REQUIRE(nav.state() == MobileNavigation::State::kOpen);
  CHECK_FALSE(nav.take_action());

  static constexpr std::array actions{NavigationAction::kConn, NavigationAction::kPeriscope,
                                      NavigationAction::kChart, NavigationAction::kOrders,
                                      NavigationAction::kCrewLog};
  for (std::size_t i = 0; i < actions.size(); ++i) {
    const auto p = centre(layout.buttons[i]);
    down(nav, p);
    CHECK_FALSE(nav.take_action());
    up(nav, p);
    CHECK(nav.take_action() == actions[i]);
    CHECK_FALSE(nav.take_action());
    CHECK(nav.state() == MobileNavigation::State::kClosed);
    tap(nav, tab);
  }
  tap(nav, centre(layout.clock));
  CHECK(nav.state() == MobileNavigation::State::kOpen);
  CHECK_FALSE(nav.take_action());
  tap(nav, tab);
  CHECK(nav.state() == MobileNavigation::State::kClosed);
  CHECK_FALSE(nav.take_action());
}

TEST_CASE("Mobile navigation consumes outside and cancelled gestures through release", "[mobile-nav]") {
  MobileNavigation nav;
  nav.configure(kViewport, true, true);
  const auto layout = navigation_layout(kViewport);
  const auto tab = centre(layout.tab);
  tap(nav, tab);

  SECTION("An outside tap never becomes a click under the overlay") {
    const std::array p{800, 462};
    down(nav, p);
    CHECK(nav.state() == MobileNavigation::State::kClosed);
    up(nav, p);
    CHECK_FALSE(nav.input(point(EventType::kMouseDown, p)));
  }
  SECTION("A drag across buttons and back cancels the tap") {
    const auto p = centre(layout.buttons[1]);
    down(nav, p);
    CHECK(nav.input(point(EventType::kFingerMove, centre(layout.buttons[2]))));
    up(nav, p);
  }
  SECTION("A second finger cancels the first selection and drains both") {
    const auto p = centre(layout.buttons[3]);
    down(nav, p);
    CHECK(nav.input(point(EventType::kFingerDown, {800, 50}, 2)));
    up(nav, p);
    CHECK(nav.input(point(EventType::kFingerUp, {800, 50}, 2)));
  }
  SECTION("System cancellation cancels an action") {
    const auto p = centre(layout.buttons[4]);
    down(nav, p);
    up(nav, p, true);
    CHECK(nav.state() == MobileNavigation::State::kClosed);
  }
  SECTION("Suppression while held cancels activation and recovers closed") {
    const auto p = centre(layout.buttons[0]);
    down(nav, p);
    nav.configure(kViewport, false, true);
    REQUIRE(nav.state() == MobileNavigation::State::kSuppressed);
    up(nav, p);
    nav.configure(kViewport, true, true);
    CHECK(nav.state() == MobileNavigation::State::kClosed);
  }
  SECTION("A viewport change cancels a tap on the old geometry") {
    const auto p = centre(layout.buttons[0]);
    down(nav, p);
    nav.configure({{20, 0, 1020, 480}, 1.33f}, true, true);
    up(nav, p);
  }
  SECTION("Focus loss cannot complete a tap or leave the next one captured") {
    const auto p = centre(layout.buttons[2]);
    down(nav, p);
    CHECK_FALSE(nav.input({.type = EventType::kFocusLost}));
    CHECK(nav.input(point(EventType::kMouseUp, p)));
    CHECK_FALSE(nav.input({.type = EventType::kFocusGained}));
    nav.configure(kViewport, true, true);
    CHECK(nav.state() == MobileNavigation::State::kClosed);
    tap(nav, tab);
    CHECK(nav.state() == MobileNavigation::State::kOpen);
  }
  SECTION("Crew Log remains visibly unavailable when its feature is disabled") {
    nav.configure(kViewport, true, false);
    tap(nav, tab);
    tap(nav, centre(layout.buttons[4]));
    CHECK(nav.state() == MobileNavigation::State::kOpen);
  }
  CHECK_FALSE(nav.take_action());
}

TEST_CASE("The closed chart tab lets raw fingers pinch without clicking the map", "[mobile-nav]") {
  MobileNavigation nav;
  nav.configure(kViewport, true, true, true);
  const auto tab = centre(navigation_layout(kViewport).tab);
  CHECK(nav.input(point(EventType::kMouseDown, tab)));
  CHECK_FALSE(nav.input(point(EventType::kFingerDown, tab)));
  CHECK_FALSE(nav.input(point(EventType::kFingerDown, {250, 280}, 2)));
  CHECK(nav.input(point(EventType::kMouseUp, tab)));
  CHECK_FALSE(nav.input(point(EventType::kFingerUp, tab)));
  CHECK_FALSE(nav.input(point(EventType::kFingerUp, {250, 280}, 2)));
  CHECK(nav.state() == MobileNavigation::State::kClosed);
  CHECK_FALSE(nav.take_action());

  // With the chart touchpad active, all of its contacts pass through.
  nav.configure(kViewport, false, true);
  CHECK_FALSE(nav.input(point(EventType::kMouseDown, tab)));
  CHECK_FALSE(nav.input(point(EventType::kFingerDown, tab)));
  CHECK_FALSE(nav.input(point(EventType::kMouseUp, tab)));
  CHECK_FALSE(nav.input(point(EventType::kFingerUp, tab)));
}

TEST_CASE("Mobile navigation clock follows simulated minutes on its own layer", "[mobile-nav]") {
  GameClock time;
  time.init(12, 0, 1, 3, 0);
  CHECK(navigation_clock_hands(time).hour == std::array<int, 2>{23, 0});
  CHECK(navigation_clock_hands(time).minute == std::array<int, 2>{0, -36});
  time.init(12, 0, 1, 3, 30, 30);
  const auto before = navigation_clock_hands(time);
  CHECK(before.hour[1] > 0);
  CHECK(before.minute[0] < 0);
  CHECK(before.minute[1] > 30);
  for (int i = 0; i < 4; ++i) {
    REQUIRE(time.double_compression());
  }
  for (int i = 0; i < 400; ++i) {
    time.advance(3, i == 0);
  }
  CHECK(time.effective_compression() > 1);
  CHECK(navigation_clock_hands(time).minute != before.minute);

  SH_REQUIRE_INSTALL(install);
  test::ControlRig rig(install);
  const auto& font = rig.screen->env().assets.msg;
  MobileNavigation nav;
  nav.configure(kViewport, true, true);
  const auto view = navigation_layout(kViewport);
  const auto closed = nav.draw(font, time, false);
  REQUIRE(closed);
  CHECK(closed->image.width() == view.tab.w);
  tap(nav, centre(view.tab));
  const auto open = nav.draw(font, time, false);
  REQUIRE(open);
  CHECK(open->image.width() > view.clock.w);
  const Image8 snapshot = open->image;
  const auto red = nav.draw(font, time, true);
  REQUIRE(red);
  CHECK(red->palette.colors != open->palette.colors);
  CHECK(std::ranges::equal(snapshot.pixels(), red->image.pixels()));
  CHECK(open->image.at(view.clock.x - open->x, view.clock.y - open->y) == 0);
  tap(nav, {800, 300});
  CHECK(nav.draw(font, time, false)->image.width() == view.tab.w);
  nav.configure(kViewport, false, true);
  CHECK_FALSE(nav.draw(font, time, false));
}

class ScopeStub final : public Station {
 public:
  void open() override {}
  void event(const ui::Event&) override {}
  void process() override {}
  void update() override {}
  void close() override {}
};

TEST_CASE("Mobile navigation uses mission controls and respects their captures and modals", "[mobile-nav]") {
  SH_REQUIRE_INSTALL(install);
  test::ControlRig rig(install);
  rig.screen->install(StationId::kScope, std::make_unique<ScopeStub>());
  rig.gui.mouse().set_edges(ui::PointerEdges::kNone);
  rig.screen->ui_state().features = Features::extended();
  rig.frames(2);
  rig.settle();
  REQUIRE(rig.screen->mobile_navigation_available());

  SECTION("CONN does not reopen and CHART suppression recovers after leaving plot mode") {
    rig.screen->mobile_navigate(NavigationAction::kConn);
    CHECK_FALSE(rig.screen->stations().reopen_requested());
    rig.screen->mobile_navigate(NavigationAction::kChart);
    CHECK(rig.screen->stations().current() == StationId::kChart);
    CHECK_FALSE(rig.screen->mobile_navigation_available());
    rig.frames(1);
    rig.settle();
    auto* chart = dynamic_cast<ChartStation*>(rig.screen->loop().open_station());
    REQUIRE(chart);
    REQUIRE(rig.screen->mobile_navigation_available());
    chart->start_plotting();
    CHECK_FALSE(rig.screen->mobile_navigation_available());
    chart->exit_plotting();
    rig.frames(2);
    rig.settle();
    CHECK(rig.screen->mobile_navigation_available());
    chart->start_annotating();
    CHECK_FALSE(rig.screen->mobile_navigation_available());
  }
  SECTION("Periscope goes through the original depth and raising rules") {
    auto& player = rig.mission().player();
    auto& motion = player.motion();
    motion.position.y = -9999;
    REQUIRE_FALSE(rig.screen->bar().can_raise_periscope());
    rig.screen->mobile_navigate(NavigationAction::kPeriscope);
    CHECK(rig.screen->stations().current() == StationId::kConn);
    CHECK_FALSE(player.periscope_raised());
    motion.position.y = 0;
    REQUIRE(rig.screen->bar().can_raise_periscope());
    rig.screen->mobile_navigate(NavigationAction::kPeriscope);
    CHECK(rig.screen->stations().current() == StationId::kScope);
    CHECK(player.periscope_raised());
  }
  SECTION("Orders invokes the existing callback, log obeys its feature and opens the existing modal") {
    int calls = 0;
    rig.screen->bar().on_orders = [&](const ui::Rect& rect) {
      ++calls;
      CHECK(rect.y0 == kCommandBarTop);
    };
    rig.screen->mobile_navigate(NavigationAction::kOrders);
    CHECK(calls == 1);
    rig.screen->ui_state().features.crew_log = false;
    rig.screen->mobile_navigate(NavigationAction::kCrewLog);
    CHECK(rig.screen->mobile_navigation_available());
    rig.screen->ui_state().features.crew_log = true;
    rig.screen->mobile_navigate(NavigationAction::kCrewLog);
    CHECK_FALSE(rig.screen->mobile_navigation_available());
    rig.frames(2);
    rig.key(ui::kKeyEsc, 4);
    rig.settle();
    CHECK(rig.screen->mobile_navigation_available());
  }
}

TEST_CASE("SDL routes both edges of an overlay dismissal away from the game", "[mobile-nav]") {
  SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
  Display display("navigation test", 1, Scaling::kSharp);
  while (display.poll()) {
  }
  MobileNavigation nav;
  const auto viewport = display.overlay_viewport();
  nav.configure(viewport, true, true);
  display.set_overlay_input([&](const InputEvent& event) { return nav.input(event); });
  int count = 0;
  auto** windows = SDL_GetWindows(&count);
  REQUIRE(count == 1);
  SDL_Window* window = windows[0];
  SDL_free(windows);
  const auto window_id = SDL_GetWindowID(window);
  int width = 0;
  int height = 0;
  REQUIRE(SDL_GetWindowSize(window, &width, &height));
  REQUIRE(width == 640);
  REQUIRE(height == 480);
  const auto push_tap = [&](std::array<int, 2> p) {
    // SDL emits the emulated button edge before each real finger edge.
    for (bool press : {true, false}) {
      SDL_Event event{};
      event.type = press ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP;
      event.button.which = SDL_TOUCH_MOUSEID;
      event.button.windowID = window_id;
      event.button.button = SDL_BUTTON_LEFT;
      event.button.x = static_cast<float>(p[0]);
      event.button.y = static_cast<float>(p[1]);
      REQUIRE(SDL_PushEvent(&event));
      event = {};
      event.type = press ? SDL_EVENT_FINGER_DOWN : SDL_EVENT_FINGER_UP;
      event.tfinger.touchID = 5;
      event.tfinger.fingerID = 1;
      event.tfinger.windowID = window_id;
      event.tfinger.x = static_cast<float>(p[0]) / static_cast<float>(width);
      event.tfinger.y = static_cast<float>(p[1]) / static_cast<float>(height);
      REQUIRE(SDL_PushEvent(&event));
    }
  };
  push_tap(centre(navigation_layout(viewport).tab));
  CHECK_FALSE(display.poll());
  CHECK(nav.state() == MobileNavigation::State::kOpen);
  push_tap({400, 466});
  CHECK_FALSE(display.poll());
  CHECK(nav.state() == MobileNavigation::State::kClosed);
  CHECK_FALSE(nav.take_action());
  push_tap({400, 466});
  const auto event = display.poll();
  REQUIRE(event);
  CHECK(event->type == EventType::kMouseDown);
}

TEST_CASE("The SDL navigation layer leaves the live station pixels intact when hidden", "[mobile-nav]") {
  SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
  Display display("navigation composition", 1, Scaling::kSharp);
  Image8 scene(640, 480, 1);
  Palette station_colours;
  station_colours.colors[1] = {35, 40, 45};
  station_colours.colors[2] = {13, 122, 64};

  Image8 dock(5, 5);
  dock.fill_rect(0, 0, 2, 5, 1);
  Palette dock_colours;
  dock_colours.colors[1] = {225, 175, 90};
  const IndexedOverlay overlay{dock, dock_colours, 2, 200};

  struct Capture {
    std::filesystem::path file = std::filesystem::temp_directory_path() / "sh-mobile-navigation-layer.bmp";
    ~Capture() { std::error_code error; std::filesystem::remove(file, error); }
  } capture;
  const auto present = [&](const IndexedOverlay* layer) {
    display.capture_next(capture.file);
    display.present(scene, station_colours, layer);
    std::unique_ptr<SDL_Surface, decltype(&SDL_DestroySurface)> surface(SDL_LoadBMP(capture.file.string().c_str()),
                                                                       SDL_DestroySurface);
    REQUIRE(surface);
    return surface;
  };
  const auto pixel = [](SDL_Surface* surface, int x, int y) {
    Rgb c;
    REQUIRE(SDL_ReadSurfacePixel(surface, x, y, &c.r, &c.g, &c.b, nullptr));
    return c;
  };
  auto open = present(&overlay);
  CHECK(pixel(open.get(), 2, 200) == dock_colours.colors[1]);
  CHECK(pixel(open.get(), 6, 200) == station_colours.colors[1]);
  CHECK(pixel(open.get(), 2, kCommandBarTop) == station_colours.colors[1]);
  CHECK(scene.at(2, 200) == 1);

  scene.fill_rect(2, 200, 1, 1, 2);
  auto closed = present(nullptr);
  CHECK(pixel(closed.get(), 2, 200) == station_colours.colors[2]);
  CHECK(pixel(closed.get(), 6, 200) == station_colours.colors[1]);
}

TEST_CASE("The Android Extended Orders footer opens the existing 1MC route", "[mobile-nav]") {
  CommandPanel panel;
  CHECK_FALSE(panel.one_mc_rect());
  panel.set_one_mc_shown(true);
  panel.open_above({0, 459, 72, 20});
  const auto footer = panel.one_mc_rect();
  REQUIRE(footer);
  CHECK(panel.press(footer->x + 1, footer->y + 1).consumed);
  const auto result = panel.release(footer->x + 1, footer->y + 1);
  CHECK(result.command == PanelCommand::kOneMc);
  CHECK_FALSE(panel.is_open());
  const auto key = panel_command_key(PanelCommand::kOneMc);
  CHECK(key.key == SDLK_M);
  CHECK_FALSE(panel.release(footer->x + 1, footer->y + 1).command);
}

}  // namespace
}  // namespace sh
