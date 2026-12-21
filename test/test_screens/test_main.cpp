// Runs src/Screens.cpp on the host with a fake clock and a fake finger, and taps
// the buttons where they are on the panel: pio test -e screens
// With SCREENS_OUT=<folder> set, each screen is saved there as a BMP.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unity.h>

#include <initializer_list>
#include <string>

#include "Screens.h"
#include "ui.h"  // the editor's fonts and subjects

void setUp() {}
void tearDown() {}

static constexpr int W = 410, H = 502;
static uint16_t frame[H][W];
static uint16_t strip[W * 20];
static uint32_t nowMs = 5000;
static bool down = false;
static lv_point_t finger;
static Screens::Status status;

static void run(uint32_t ms) {
  for (const uint32_t end = nowMs + ms; nowMs < end; nowMs += 10) {
    if (nowMs % 100 == 0) Screens::update(status);
    lv_timer_handler();
  }
}

static void press(int x, int y) {
  finger = {x, y};
  down = true;
  run(60);
}
static void tap(int x, int y) {
  press(x, y);
  down = false;
  run(60);
}

static void save(const char *name) {
  run(50);
  const char *dir = getenv("SCREENS_OUT");
  if (dir == nullptr) return;
  char path[512];
  snprintf(path, sizeof(path), "%s/%s.bmp", dir, name);
  FILE *f = fopen(path, "wb");
  TEST_ASSERT_NOT_NULL(f);
  const uint32_t row = (W * 3 + 3) / 4 * 4;
  uint8_t head[54] = {'B', 'M'};
  const auto put = [&](int at, uint32_t v) { memcpy(head + at, &v, 4); };
  put(2, 54 + row * H);
  put(10, 54);
  put(14, 40);
  put(18, W);
  put(22, H);
  head[26] = 1;
  head[28] = 24;
  fwrite(head, 1, 54, f);
  for (int y = H - 1; y >= 0; --y) {
    uint8_t line[W * 3 + 3] = {};
    for (int x = 0; x < W; ++x) {
      const uint16_t c = frame[y][x];
      line[x * 3] = (uint8_t)((c & 31) * 255 / 31);
      line[x * 3 + 1] = (uint8_t)((c >> 5 & 63) * 255 / 63);
      line[x * 3 + 2] = (uint8_t)((c >> 11) * 255 / 31);
    }
    fwrite(line, 1, row, f);
  }
  fclose(f);
}

static uint32_t left(int i) { return Screens::timers[i].seconds(nowMs); }

// The + buttons are the quarters of the middle of the screen; these are their centres.
static constexpr int L = 102, R = 307;
static void add10() { tap(L, 143); }
static void add5() { tap(R, 143); }
static void add1() { tap(L, 305); }
static void add30s() { tap(R, 305); }
static void reset() { tap(64, 441); }
static void go() { tap(256, 441); }
static void home() { tap(60, 30); }  // the clock; the battery does the same
// The button under the top bar switches to the other timer.
static int shownTimer = 0;
static void show(int i) {
  if (i != shownTimer) tap(205, 88);
  shownTimer = i;
}

static void test_set_start_pause_reset() {
  save("1-launcher");
  status.wifi = false;  // the WiFi icon turns red
  run(1200);
  save("2-launcher-no-wifi");
  status.wifi = true;

  tap(205, 170);
  save("3-timer-empty");
  go();  // nothing set
  TEST_ASSERT_FALSE(Screens::timers[0].running);
  add10(); add5(); add1(); add30s();
  TEST_ASSERT_EQUAL_UINT32(990, left(0));
  TEST_ASSERT_EQUAL_UINT32(0, left(1));
  save("4-timer-set");
  go();
  TEST_ASSERT_TRUE(Screens::timers[0].running);
  add10();  // the buttons are gone while it runs
  TEST_ASSERT_UINT32_WITHIN(1, 990, left(0));
  go();
  TEST_ASSERT_FALSE(Screens::timers[0].running);
  add1();
  TEST_ASSERT_UINT32_WITHIN(1, 1050, left(0));
  reset();
  TEST_ASSERT_EQUAL_UINT32(0, left(0));
  // Every part of a quarter counts, its outer corner and the digits included.
  tap(12, 75);
  press(190, 215);
  save("5-timer-pressed");
  down = false;
  run(60);
  TEST_ASSERT_EQUAL_UINT32(1200, left(0));
  reset();
}

static void test_two_timers_run_while_the_launcher_is_open() {
  add1(); go();
  show(1);
  add1(); add1(); go();
  run(20000);
  show(0);
  save("5-timer-running");
  home();
  run(5000);
  TEST_ASSERT_TRUE(Screens::timers[0].running && Screens::timers[1].running);
  TEST_ASSERT_UINT32_WITHIN(1, 34, left(0));
  TEST_ASSERT_UINT32_WITHIN(1, 95, left(1));
  save("6-launcher-running");
}

static void test_alarm_flashes_until_touched() {
  run(35000);
  TEST_ASSERT_EQUAL_INT(0, Screens::ringing());
  bool yellow = false, black = false;
  for (int i = 0; i < 20; ++i) {
    run(100);
    const bool lit = frame[490][200] != 0;
    if (lit && !yellow) save("7-alarm-lit");
    if (!lit && !black) save("8-alarm-dark");
    yellow |= lit;
    black |= !lit;
  }
  TEST_ASSERT_TRUE(yellow && black);

  press(205, 170);  // on the launcher's tile: must not open the timer
  TEST_ASSERT_EQUAL_INT(-1, Screens::ringing());
  run(1000);
  down = false;
  run(200);
  TEST_ASSERT_EQUAL_UINT32(0, left(0));
  TEST_ASSERT_TRUE(Screens::timers[1].running);
  save("9-launcher-after-alarm");
}

static void test_both_over_need_a_touch_each() {
  Screens::timers[0].add(1000);
  Screens::timers[0].start(nowMs);
  run(120000);
  TEST_ASSERT_EQUAL_INT(0, Screens::ringing());
  tap(205, 280);
  TEST_ASSERT_EQUAL_INT(1, Screens::ringing());
  run(300);
  tap(205, 280);
  TEST_ASSERT_EQUAL_INT(-1, Screens::ringing());
}

// Whether a label with this text is on the panel right now, not scrolled or covered away.
static bool visible(const char *text, lv_obj_t *o = lv_screen_active()) {
  if (lv_obj_check_type(o, &lv_label_class) && strcmp(lv_label_get_text(o), text) == 0 && lv_obj_is_visible(o)) return true;
  for (uint32_t i = 0; i < lv_obj_get_child_count(o); ++i) {
    if (visible(text, lv_obj_get_child(o, i))) return true;
  }
  return false;
}
static lv_obj_t *labelWith(const char *text, lv_obj_t *o = lv_screen_active()) {
  if (lv_obj_check_type(o, &lv_label_class) && strcmp(lv_label_get_text(o), text) == 0) return o;
  for (uint32_t i = 0; i < lv_obj_get_child_count(o); ++i) {
    if (lv_obj_t *found = labelWith(text, lv_obj_get_child(o, i))) return found;
  }
  return nullptr;
}

// Scrolls it into view, then taps its middle.
static void tapOn(lv_obj_t *o) {
  lv_obj_scroll_to_view_recursive(o, LV_ANIM_OFF);
  run(100);
  lv_area_t a;
  lv_obj_get_coords(o, &a);
  tap((a.x1 + a.x2) / 2, (a.y1 + a.y2) / 2);
}

// Taps the row that shows this name.
static void open(const char *name) {
  lv_obj_t *label = labelWith(name);
  TEST_ASSERT_NOT_NULL_MESSAGE(label, name);
  tapOn(lv_obj_get_parent(label));
}
static void back() { tap(48, 95); }  // the chevron in the navigation bar

static void drag(int from, int to) {
  finger = {205, from};
  down = true;
  run(60);
  for (int i = 1; i <= 10; ++i) {
    finger.y = from + (to - from) * i / 10;
    run(30);
  }
  run(200);  // held still: no throw
  down = false;
  run(600);
}

static void test_units_lead_to_the_values() {
  home();
  save("10-launcher");
  // Charging: a bolt on the left of the percentage.
  TEST_ASSERT_TRUE(visible("82%"));
  TEST_ASSERT_FALSE(visible(LV_SYMBOL_CHARGE));
  status.charging = true;
  run(200);
  TEST_ASSERT_TRUE(visible(LV_SYMBOL_CHARGE) && visible("82%"));  // the editor's bar: the bolt is a label of its own
  save("10-launcher-charging");
  status.charging = false;
  run(200);

  tap(112, 336);  // the Units tile, left under the Timer
  TEST_ASSERT_TRUE(visible("Units") && visible("Cups & Spoons") && visible("INGREDIENTS"));
  save("11-units");
  open("Cups & Spoons");
  TEST_ASSERT_TRUE(visible("250 ml"));
  save("12-units-volumes");
  back();
  TEST_ASSERT_TRUE(visible("Flour & Starch"));
  open("Flour & Starch");
  open("White flour");
  drag(450, 130);
  drag(450, 130);
  TEST_ASSERT_TRUE(visible("Spooned in, not scooped. Level cups and spoons. 1 cup = 250 ml, 1 tbsp = 15 ml, 1 tsp = 5 ml."));
  save("17-units-note");
  back();
  back();
  open("Sugar & Sweet");
  save("13-units-foods");
  {  // the card is centred, also when nothing in the list is as wide as the screen
    lv_area_t card;
    lv_obj_get_coords(lv_obj_get_child(lv_obj_find_by_name(lv_screen_active(), "list"), 0), &card);
    TEST_ASSERT_EQUAL_INT(16, card.x1);
  }
  open("Honey");
  TEST_ASSERT_TRUE(visible("Honey") && visible("360 g") && visible("3/4 cup"));
  save("14-units-values");

  TEST_ASSERT_FALSE(visible("1 tsp"));
  drag(450, 130);
  TEST_ASSERT_TRUE(visible("1 tsp") && visible("7 g"));
  save("15-units-scrolled");

  TEST_ASSERT_TRUE(Screens::unitsBack());
  run(200);
  TEST_ASSERT_TRUE(visible("White sugar"));
  TEST_ASSERT_TRUE(Screens::unitsBack());
  run(200);
  TEST_ASSERT_FALSE(Screens::unitsBack());  // the app framework takes over
}

static void test_units_scrolling() {
  drag(450, 150);  // starts on a row, which must not open
  TEST_ASSERT_TRUE(visible("Units") && visible("Nuts & Fruit"));  // still at the top level, scrolled down
  TEST_ASSERT_FALSE(visible("Cups & Spoons"));
  save("16-units-end-of-list");
  open("Nuts & Fruit");
  TEST_ASSERT_TRUE(visible("Almonds"));
  back();
  TEST_ASSERT_TRUE(visible("Nuts & Fruit"));  // the list is where it was left
  TEST_ASSERT_FALSE(visible("Cups & Spoons"));
  home();
  TEST_ASSERT_TRUE(visible("Timer"));
  tap(112, 336);
  TEST_ASSERT_TRUE(visible("Cups & Spoons"));  // a new visit starts at the top
  back();  // at the top, back leads to the launcher
  TEST_ASSERT_TRUE(visible("Timer"));
}

// The recipes as RecipeStore.cpp keeps them on the flash: the stored text by id.
static std::string flash[5];
static bool readFlash(int id, char *buf, size_t size) {
  if (id < 1 || id >= 5 || flash[id].empty()) return false;
  snprintf(buf, size, "%s", flash[id].c_str());
  return true;
}
// What RecipeStore.cpp does when the portal saves or deletes one.
static void portalSaves(int id, const std::string &text) {
  flash[id] = text;
  Screens::recipes.put(id, text.substr(0, text.find('\n')).c_str());
  Screens::recipesChanged(id);
}
static void portalDeletes(int id) {
  flash[id].clear();
  Screens::recipes.remove(id);
  Screens::recipesChanged(id);
}

// The fonts of the recipes have every Turkish letter the Recipes page lets through
// (src/recipes.html). A missing glyph draws as a box, which no label text shows.
static void test_fonts_have_the_turkish_letters() {
  const char *const NAMES[] = {"font_ios_body", "font_ios_detail", "font_ios_title"};
  const lv_font_t *const FONTS[] = {font_ios_body, font_ios_detail, font_ios_title};
  for (int f = 0; f < 3; ++f) {
    for (const uint32_t letter : {0xE7, 0xC7, 0x11F, 0x11E, 0x131, 0x130, 0xF6, 0xD6, 0x15F, 0x15E, 0xFC, 0xDC}) {
      lv_font_glyph_dsc_t glyph;
      char what[48];
      snprintf(what, sizeof(what), "%s lacks U+%04X", NAMES[f], (unsigned)letter);
      TEST_ASSERT_TRUE_MESSAGE(lv_font_get_glyph_dsc(FONTS[f], &glyph, letter, 0), what);
    }
  }
}

static void test_recipes() {
  home();
  tap(298, 336);  // the Recipes tile, right under the Timer
  TEST_ASSERT_TRUE(visible("Recipes") && visible("No recipes yet"));
  TEST_ASSERT_TRUE(visible("Add one from a phone or computer on the same WiFi: open 192.168.1.23/app/ in the browser."));
  save("40-recipes-empty");

  portalSaves(1, "Mercimek çorbası\n1 su bardağı\tkırmızı mercimek\n1 adet\tkuru soğan\n1\thavuç\n1 yemek kaşığı\tun\n"
                 "1 yemek kaşığı\tdomates salçası\n3 yemek kaşığı\tzeytinyağı\n6 su bardağı\tsıcak su\n1 çay kaşığı\ttuz\n"
                 "1 çay kaşığı\tkimyon\n\tPul biber\nYarım\tlimonun suyu");
  portalSaves(2, "Banana bread\n3\tripe bananas\n75 g\tbutter, melted\n150 g\tlight brown sugar\n1\tegg, beaten\n"
                 "1 tsp\tvanilla extract\nA pinch\tsalt\n1 1/2 cups\tplain flour");
  portalSaves(3, "Zeytinyağlı taze fasulye, annemin\n500 g\ttaze fasulye\n2 silme yemek kaşığı\tun");
  run(200);  // the portal's changes show without a touch
  TEST_ASSERT_TRUE(visible("Banana bread") && visible("Mercimek çorbası"));
  TEST_ASSERT_FALSE(visible("No recipes yet"));
  save("41-recipes-list");

  open("Mercimek çorbası");
  TEST_ASSERT_EQUAL_STRING("Mercimek çorbası", lv_subject_get_string(subject_units_title));  // shown cut: "Mercimek çorb..."
  TEST_ASSERT_TRUE(visible("kırmızı mercimek") && visible("1 su bardağı"));
  save("42-recipe");
  drag(450, 130);
  drag(450, 130);
  TEST_ASSERT_TRUE(visible("limonun suyu") && visible("Pul biber"));
  save("43-recipe-end");
  portalSaves(1, "Mercimek çorbası\n2 su bardağı\tkırmızı mercimek");  // edited while open: shown at once
  run(200);
  TEST_ASSERT_TRUE(visible("2 su bardağı"));

  TEST_ASSERT_TRUE(Screens::recipesBack());  // BOOT
  run(200);
  TEST_ASSERT_TRUE(visible("Banana bread"));
  TEST_ASSERT_FALSE(Screens::recipesBack());  // the app framework takes over

  open("Banana bread");
  TEST_ASSERT_TRUE(visible("ripe bananas") && visible("75 g"));
  portalDeletes(2);  // deleted while open: back to the list
  run(200);
  TEST_ASSERT_TRUE(visible("Mercimek çorbası"));
  TEST_ASSERT_FALSE(visible("Banana bread"));

  // The largest recipe the portal takes: 40 ingredients that wrap.
  std::string big = "Fındıklı kurabiye";
  for (int i = 1; i <= Recipes::MAX_LINES; ++i) {
    big += "\n" + std::to_string(i) + " yemek kaşığı\tince çekilmiş fındık içi, kavrulmuş " + std::to_string(i);
  }
  portalSaves(4, big);
  run(200);
  open("Fındıklı kurabiye");
  TEST_ASSERT_TRUE(visible("1 yemek kaşığı"));
  save("44-recipe-long");
  back();  // the chevron: to the list
  TEST_ASSERT_TRUE(visible("Fındıklı kurabiye"));

  // A full device: 40 names, the last ones reached by scrolling. They stay for
  // test_no_memory_is_lost, which builds this list again and again.
  for (int id = 10; Screens::recipes.count < Recipes::MAX; ++id) {
    char name[16];
    snprintf(name, sizeof(name), "Recipe %d", id);
    Screens::recipes.put(id, name);
  }
  Screens::recipesChanged(0);
  run(200);
  for (int i = 0; i < 10; ++i) drag(450, 130);
  TEST_ASSERT_TRUE(visible("Recipe 46"));
  save("45-recipes-full");
  back();  // on the list: to the launcher
  TEST_ASSERT_TRUE(visible("Timer"));
}

// The most LVGL memory a cook can need at once: the 40-ingredient recipe open, both
// timers running, the idle clock over it, and the alarm over that. The peak check
// of test_no_memory_is_lost covers it.
static void test_worst_case() {
  home();
  tap(298, 336);
  open("Fındıklı kurabiye");
  TEST_ASSERT_TRUE(visible("1 yemek kaşığı"));
  Screens::timers[0].add(30000);
  Screens::timers[0].start(nowMs);
  Screens::timers[1].add(10 * 60000);
  Screens::timers[1].start(nowMs);
  Screens::showIdle(true);
  run(200);
  TEST_ASSERT_TRUE(visible("Timer 1", lv_layer_top()) && visible("Timer 2", lv_layer_top()));
  run(31000);
  TEST_ASSERT_EQUAL_INT(0, Screens::ringing());
  TEST_ASSERT_TRUE(Screens::idleShown());  // main.cpp closes it a moment later
  TEST_ASSERT_TRUE(visible("Touch to stop", lv_layer_top()));

  Screens::showIdle(false);
  tap(205, 280);
  TEST_ASSERT_EQUAL_INT(-1, Screens::ringing());
  Screens::timers[1].reset();
  run(200);
  TEST_ASSERT_FALSE(visible("Touch to stop", lv_layer_top()));
  TEST_ASSERT_TRUE(visible("1 yemek kaşığı"));  // the recipe is still there
  home();
  TEST_ASSERT_TRUE(visible("Timer"));
}

static void test_idle_clock() {
  home();
  run(200);
  Screens::showIdle(true);
  run(200);
  TEST_ASSERT_TRUE(Screens::idleShown());
  save("20-idle");
  strcpy(status.clock, "09:57");
  run(200);
  save("21-idle-other-time");
  strcpy(status.clock, "--:--");
  run(200);
  save("22-idle-no-time");
  strcpy(status.clock, "14:32");
  Screens::showIdle(false);
  run(200);

  tap(205, 170);
  show(0);
  add5(); add1();
  go();
  TEST_ASSERT_EQUAL_INT(1, Screens::nextAlarm() > 0);
  run(30000);
  // A running timer comes first, the clock goes small.
  Screens::showIdle(true);
  run(200);
  TEST_ASSERT_TRUE(visible("Timer 1", lv_layer_top()) && visible("14:32", lv_layer_top()));
  TEST_ASSERT_FALSE(visible("Timer 2", lv_layer_top()));
  save("23-idle-timer");
  Screens::showIdle(false);
  run(200);
  show(1);
  add10();
  go();
  Screens::showIdle(true);
  run(200);
  TEST_ASSERT_TRUE(visible("Timer 1", lv_layer_top()) && visible("Timer 2", lv_layer_top()));
  save("24-idle-two-timers");
  Screens::showIdle(false);
  reset();  // timer 2 again
  TEST_ASSERT_FALSE(Screens::timers[1].running);
  Screens::showIdle(true);
  run(200);
  TEST_ASSERT_FALSE(visible("Timer 2", lv_layer_top()));
  Screens::showIdle(false);
  show(0);
  Screens::showIdle(true);
  run(200);

  // The touch that wakes it must not press Reset underneath.
  press(64, 441);
  Screens::showIdle(false);
  run(500);
  down = false;
  run(200);
  TEST_ASSERT_TRUE(Screens::timers[0].running);

  // An alarm shows over the idle clock.
  Screens::showIdle(true);
  run(6 * 60000);
  TEST_ASSERT_EQUAL_INT(0, Screens::ringing());
  TEST_ASSERT_TRUE(visible("Touch to stop", lv_layer_top()));
  Screens::showIdle(false);
  tap(205, 280);
  TEST_ASSERT_EQUAL_INT(-1, Screens::ringing());
  TEST_ASSERT_EQUAL_INT(Screens::NO_ALARM, Screens::nextAlarm());
}

// The settings the settings screen changes, as the portal would keep them.
static struct { const char *key; int value; } store[] = {
    {"alarm_vol", 75}, {"bright", 80}, {"dim", 25}, {"clock_min", 2}, {"off_min", 10}};
static int &stored(const char *key) {
  for (auto &s : store) {
    if (strcmp(s.key, key) == 0) return s.value;
  }
  TEST_FAIL_MESSAGE(key);
  return store[0].value;
}

static void test_settings() {
  home();
  tap(205, 460);  // the gear at the bottom
  TEST_ASSERT_TRUE(visible("Settings") && visible("HomeNet") && visible("192.168.1.23"));
  save("30-settings");

  // A stepper cell holds the name, the value and the buttons "minus" and "plus".
  const auto cellOf = [](const char *title) {
    lv_obj_t *name = labelWith(title);
    TEST_ASSERT_NOT_NULL_MESSAGE(name, title);
    return lv_obj_get_parent(lv_obj_get_parent(name));
  };
  lv_obj_t *volume = cellOf("Volume");
  tapOn(lv_obj_find_by_name(volume, "plus"));
  TEST_ASSERT_EQUAL_INT(80, stored("alarm_vol"));
  TEST_ASSERT_TRUE(visible("80 %"));
  save("31-settings-sound");
  Screens::settingChanged("alarm_vol", 40);  // changed in the portal
  run(100);
  TEST_ASSERT_TRUE(visible("40 %"));
  tapOn(lv_obj_find_by_name(volume, "minus"));
  TEST_ASSERT_EQUAL_INT(35, stored("alarm_vol"));

  tapOn(lv_obj_find_by_name(cellOf("Switch off"), "plus"));
  TEST_ASSERT_EQUAL_INT(15, stored("off_min"));
  TEST_ASSERT_TRUE(visible("after 15 min"));
  save("32-settings-screen");

  // A network name too long for its space scrolls round.
  strcpy(status.network, "FRITZ!Box 7590 Kitchen");
  lv_obj_t *network = labelWith("HomeNet");
  TEST_ASSERT_NOT_NULL(network);
  lv_obj_scroll_to_view_recursive(network, LV_ANIM_OFF);
  run(1500);
  TEST_ASSERT_EQUAL_STRING("FRITZ!Box 7590 Kitchen", lv_label_get_text(network));
  TEST_ASSERT_EQUAL_INT(LV_LABEL_LONG_MODE_SCROLL_CIRCULAR, lv_label_get_long_mode(network));
  save("33-settings-long-network");
  strcpy(status.network, "HomeNet");

  tap(70, 95);  // Back
  TEST_ASSERT_TRUE(visible("Timer"));
}

static void test_all_numerals() {
  home();
  tap(205, 170);
  for (const uint32_t s : {12 * 60 + 34, 56 * 60 + 48, 9 * 60 + 47}) {
    Screens::timers[0].reset();
    Screens::timers[0].add(s * 1000);
    run(200);
    char name[24];
    snprintf(name, sizeof(name), "10-numerals-%u", (unsigned)s);
    save(name);
  }
}

// Every screen is rebuilt on every visit of an always-on device. The recipes are
// the full list of 40 from test_recipes; the peak also includes test_worst_case.
static void test_no_memory_is_lost() {
  Screens::timers[0].reset();
  lv_mem_monitor_t before, after;
  for (int i = 0; i < 60; ++i) {
    if (i == 10) lv_mem_monitor(&before);
    Screens::showLauncher();
    run(100);
    Screens::showTimer();
    run(100);
    Screens::showUnits();
    run(100);
    Screens::showRecipes();
    run(100);
    Screens::showSettings();
    run(100);
    Screens::showIdle(true);
    run(100);
    Screens::showIdle(false);
  }
  lv_mem_monitor(&after);
  printf("LVGL pool: %u of %u bytes used, %u at most\n", (unsigned)(after.total_size - after.free_size), (unsigned)after.total_size,
         (unsigned)after.max_used);
  TEST_ASSERT_UINT32_WITHIN(512, before.free_size, after.free_size);
  // LVGL does not report a full pool: objects are just missing. The peak includes
  // the buffers for drawing rounded clipped corners (up to 24 KB). The host pool is
  // 128 KB for the board's 96 (8-byte pointers); the firmware shows the board's own
  // peak in the portal's Device tab.
  TEST_ASSERT_LESS_THAN_UINT32(after.total_size * 85 / 100, after.max_used);
}

int main(int, char **) {
  lv_init();
  lv_tick_set_cb([]() -> uint32_t { return nowMs; });
  lv_display_t *disp = lv_display_create(W, H);
  lv_display_set_flush_cb(disp, [](lv_display_t *d, const lv_area_t *a, uint8_t *px) {
    const int w = lv_area_get_width(a);
    for (int y = a->y1; y <= a->y2; ++y) memcpy(&frame[y][a->x1], (uint16_t *)px + (y - a->y1) * w, w * 2);
    lv_display_flush_ready(d);
  });
  lv_display_set_buffers(disp, strip, nullptr, sizeof(strip), LV_DISPLAY_RENDER_MODE_PARTIAL);
  lv_indev_t *indev = lv_indev_create();
  lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
  lv_indev_set_read_cb(indev, [](lv_indev_t *, lv_indev_data_t *data) {
    data->point = finger;
    data->state = down ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
  });

  strcpy(status.clock, "14:32");
  status.battery = 82;
  status.wifi = true;
  strcpy(status.network, "HomeNet");
  strcpy(status.address, "192.168.1.23");
  strcpy(status.device, "82 %, charging");
  strcpy(status.voltage, "4.01 V");
  strcpy(status.uptime, "3 h 12 min");
  status.firmware = "0.5.0";
  Screens::onOpenTimer = []() { lv_async_call([](void *) { Screens::showTimer(); }, nullptr); };
  Screens::onOpenUnits = []() { lv_async_call([](void *) { Screens::showUnits(); }, nullptr); };
  Screens::onOpenRecipes = []() { lv_async_call([](void *) { Screens::showRecipes(); }, nullptr); };
  Screens::loadRecipe = readFlash;
  Screens::onHome = []() { lv_async_call([](void *) { Screens::showLauncher(); }, nullptr); };
  Screens::onOpenSettings = []() { lv_async_call([](void *) { Screens::showSettings(); }, nullptr); };
  Screens::begin();
  Screens::bindSettings([](const char *key) { return stored(key); }, [](const char *key, int value) { stored(key) = value; });
  Screens::showLauncher();
  run(200);

  UNITY_BEGIN();
  RUN_TEST(test_set_start_pause_reset);
  RUN_TEST(test_two_timers_run_while_the_launcher_is_open);
  RUN_TEST(test_alarm_flashes_until_touched);
  RUN_TEST(test_both_over_need_a_touch_each);
  RUN_TEST(test_units_lead_to_the_values);
  RUN_TEST(test_units_scrolling);
  RUN_TEST(test_fonts_have_the_turkish_letters);
  RUN_TEST(test_recipes);
  RUN_TEST(test_worst_case);
  RUN_TEST(test_idle_clock);
  RUN_TEST(test_settings);
  RUN_TEST(test_all_numerals);
  RUN_TEST(test_no_memory_is_lost);
  return UNITY_END();
}
