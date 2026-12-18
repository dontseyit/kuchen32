#include "Screens.h"

#include <stdlib.h>
#include <string.h>

#include "Units.h"
#include "ui.h"  // the screens made in LVGL Pro Editor (ui/)

Countdown Screens::timers[2];
Recipes::Index Screens::recipes;
bool (*Screens::loadRecipe)(int id, char *buf, size_t size) = nullptr;
void (*Screens::onOpenTimer)() = nullptr;
void (*Screens::onOpenUnits)() = nullptr;
void (*Screens::onOpenRecipes)() = nullptr;
void (*Screens::onOpenSettings)() = nullptr;
void (*Screens::onTestSound)() = nullptr;
void (*Screens::onHome)() = nullptr;

namespace {

using Screens::timers;

// ---- Look of the alarm and the idle screen: "Retrotronic DX" (lospec.com) on black.
// Sand is the ink. It is too weak on RED (2.9:1), so red never carries text. -----------

constexpr uint32_t BLACK = 0x000000;  // not in the palette: black pixels of an AMOLED are off
constexpr uint32_t SAND = 0xD1BFB0, SAGE = 0x7A9C96, PLUM = 0x392B35, RED = 0xBB474F;  // as in ui/globals.xml

// The screens are made in the editor (ui/); these are for the alarm and the idle screen.
constexpr int W = 410, H = 502;
constexpr int BAR_PAD = 36;  // the alarm's clock and battery keep clear of the panel's round corners
constexpr int CELL_W = 84, COLON_W = 40, DIGIT_H = 104, DIGITS_W = 4 * CELL_W + COLON_W, STROKE = 14;

constexpr int IDLE_X2 = 3;  // the idle clock's numerals, in halves of the timer's size
constexpr int IDLE_W = 2 * CELL_W * IDLE_X2 / 2, IDLE_ROW = DIGIT_H * IDLE_X2 / 2, IDLE_GAP = 14, IDLE_H = 2 * IDLE_ROW + IDLE_GAP;
// With timers running: each one's name over its time, the clock small below.
constexpr int IDLE_NAME_H = 42, IDLE_NAME_GAP = 10, IDLE_TIMER_GAP = 26, IDLE_SMALL_GAP = 34, IDLE_SMALL_H = 48;

constexpr uint32_t FLASH_MS = 500;       // one flash a second: below the 3 a second that can trigger seizures

enum class View : uint8_t { None, Launcher, Timer, Units, Recipes, Settings };
View view = View::None;
int selected = 0;
int alarmOf = -1;  // timer shown by the open alarm
// Where the units are: -1 = the list itself is shown. Category 0 is the volumes, the others are Units::GROUPS.
int category = -1, food = -1;
Screens::Status status;

// Objects of the visible screen, null when it has none.
lv_obj_t *digits, *drain;  // of the timer screen
lv_obj_t *alarmBox, *alarmDigits, *alarmClock, *alarmBattery;
lv_obj_t *idleBox, *idleClock, *idleSmall, *idleDigits[2];

// ---- Drawing -------------------------------------------------------------------

struct Pen {
  lv_layer_t *layer;
  int x, y;
  lv_color_t ink;
  int x2 = 2;  // scale in halves: 2 = as given, 3 = one and a half times as large
  int at(int v) const { return v * x2 / 2; }
  // Even when enlarged: an odd width leaves bumps where two strokes meet.
  int wide(int v) const { return x2 == 2 ? v : at(v) & ~1; }
};

void line(const Pen &p, int x1, int y1, int x2, int y2, int width = STROKE) {
  lv_draw_line_dsc_t d;
  lv_draw_line_dsc_init(&d);
  d.p1 = {p.x + p.at(x1), p.y + p.at(y1)};
  d.p2 = {p.x + p.at(x2), p.y + p.at(y2)};
  d.color = p.ink;
  d.width = p.wide(width);
  d.round_start = d.round_end = 1;
  lv_draw_line(p.layer, &d);
}

// Degrees clockwise from 3 o'clock; r is the middle of the stroke.
void arc(const Pen &p, int cx, int cy, int r, int from, int to, int width = STROKE) {
  lv_draw_arc_dsc_t d;
  lv_draw_arc_dsc_init(&d);
  d.center = {p.x + p.at(cx), p.y + p.at(cy)};
  d.radius = (uint16_t)(p.at(r) + p.wide(width) / 2);
  d.width = p.wide(width);
  d.start_angle = from;
  d.end_angle = to;
  d.color = p.ink;
  d.rounded = width == STROKE;
  lv_draw_arc(p.layer, &d);
}

void rect(const Pen &p, int x, int y, int w, int h, int radius = 0) {
  lv_draw_rect_dsc_t d;
  lv_draw_rect_dsc_init(&d);
  d.bg_color = p.ink;
  d.radius = radius;
  const lv_area_t a = {p.x + p.at(x), p.y + p.at(y), p.x + p.at(x) + p.at(w) - 1, p.y + p.at(y) + p.at(h) - 1};
  lv_draw_rect(p.layer, &d, &a);
}

// Numerals from circles and straight strokes, in a cell of CELL_W x DIGIT_H. No
// built-in font is this large (about 8 mm). Every digit has the same width, so
// the time does not jump.
void numeral(const Pen &p, char c) {
  switch (c) {
    case '0':
      arc(p, 42, 33, 26, 180, 360);
      arc(p, 42, 71, 26, 0, 180);
      line(p, 16, 33, 16, 71);
      line(p, 68, 33, 68, 71);
      break;
    case '1':
      line(p, 48, 7, 48, 97);
      line(p, 48, 7, 26, 23);
      break;
    case '2':
      arc(p, 42, 33, 26, 190, 404);
      line(p, 61, 51, 16, 97);
      line(p, 16, 97, 68, 97);
      break;
    case '3':
      arc(p, 42, 29, 22, 205, 450);
      arc(p, 42, 74, 23, 270, 515);
      break;
    case '4':
      line(p, 54, 7, 14, 73);
      line(p, 14, 73, 72, 73);
      line(p, 54, 7, 54, 97);
      break;
    case '5':
      line(p, 62, 7, 25, 7);
      line(p, 25, 7, 21, 48);
      arc(p, 40, 69, 28, 228, 510);
      break;
    case '6':
      line(p, 54, 7, 20, 52);
      arc(p, 42, 69, 28, 0, 360);
      break;
    case '7':
      line(p, 16, 7, 68, 7);
      line(p, 68, 7, 34, 97);
      break;
    case '8':
      arc(p, 42, 29, 22, 0, 360);
      arc(p, 42, 74, 23, 0, 360);
      break;
    case '9':
      line(p, 30, 97, 64, 52);
      arc(p, 42, 35, 28, 0, 360);
      break;
    case '-':  // the time is not known yet
      line(p, 24, 52, 60, 52);
      break;
    case ':':
      rect(p, 12, 28, 16, 16, LV_RADIUS_CIRCLE);
      rect(p, 12, 64, 16, 16, LV_RADIUS_CIRCLE);
      break;
  }
}

Pen penFor(lv_event_t *e) {
  lv_obj_t *o = (lv_obj_t *)lv_event_get_target(e);
  lv_area_t a;
  lv_obj_get_coords(o, &a);
  return {lv_event_get_layer(e), (int)a.x1, (int)a.y1, lv_obj_get_style_text_color(o, LV_PART_MAIN)};
}

void drawDigits(lv_event_t *e) {
  Pen p = penFor(e);
  for (const char *c = (const char *)lv_event_get_user_data(e); *c != '\0'; ++c) {
    numeral(p, *c);
    p.x += *c == ':' ? COLON_W : CELL_W;
  }
}

// Hours over minutes.
void drawIdle(lv_event_t *e) {
  Pen p = penFor(e);
  const int left = p.x, top = p.y;
  p.x2 = IDLE_X2;
  for (int i = 0; i < 4; ++i) {
    p.x = left + (i % 2) * p.at(CELL_W);
    p.y = top + (i / 2) * (IDLE_ROW + IDLE_GAP);
    p.ink = lv_color_hex(i < 2 ? SAND : SAGE);
    numeral(p, status.clock[i < 2 ? i : i + 1]);
  }
}

// ---- Building blocks -------------------------------------------------------------

// A plain area without any theme styling. Children inherit its ink.
lv_obj_t *area(lv_obj_t *parent, int x, int y, int w, int h) {
  lv_obj_t *o = lv_obj_create(parent);
  lv_obj_remove_style_all(o);
  lv_obj_set_scrollable(o, false);
  lv_obj_set_clickable(o, false);
  lv_obj_set_pos(o, x, y);
  lv_obj_set_size(o, w, h);
  return o;
}

void paint(lv_obj_t *o, uint32_t fill, uint32_t ink, int radius) {
  lv_obj_set_style_bg_opa(o, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_set_style_bg_color(o, lv_color_hex(fill), LV_PART_MAIN);
  lv_obj_set_style_text_color(o, lv_color_hex(ink), LV_PART_MAIN);
  lv_obj_set_style_radius(o, radius, LV_PART_MAIN);
}

// Children side by side or stacked, centred.
void flow(lv_obj_t *o, lv_flex_flow_t direction, int gap) {
  lv_obj_set_flex_flow(o, direction);
  lv_obj_set_flex_align(o, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_gap(o, gap, LV_PART_MAIN);
}

lv_obj_t *label(lv_obj_t *parent, const lv_font_t *font, const char *text) {
  lv_obj_t *o = lv_label_create(parent);
  lv_obj_set_style_text_font(o, font, LV_PART_MAIN);
  lv_label_set_text(o, text);
  return o;
}

lv_obj_t *digitRow(lv_obj_t *parent, int x, int y, char *text) {
  lv_obj_t *o = area(parent, x, y, DIGITS_W, DIGIT_H);
  lv_obj_add_event_cb(o, drawDigits, LV_EVENT_DRAW_MAIN, text);
  return o;
}

// Both redraw only on a change: every redraw sends full-width rows to the panel.
void setText(lv_obj_t *o, const char *text) {
  if (o != nullptr && strcmp(lv_label_get_text(o), text) != 0) lv_label_set_text(o, text);
}
void setDigits(lv_obj_t *o, char (&shown)[6], uint32_t seconds) {
  char text[6];
  if (strcmp(shown, mmss(text, seconds)) == 0) return;
  strcpy(shown, text);
  lv_obj_invalidate(o);
}

// ---- Screens ----------------------------------------------------------------------

char digitText[6] = "", alarmText[6] = "";

void refresh();
void refreshSoon() {
  // Not from inside an event: a rebuild deletes the button that sent it.
  lv_async_call([](void *) { refresh(); }, nullptr);
}

// Shows a new screen and deletes the one before, with everything that pointed into it.
void forgetScreen() { digits = drain = nullptr; }
void loadScreen(lv_obj_t *screen) {
  forgetScreen();
  lv_screen_load_anim(screen, LV_SCREEN_LOAD_ANIM_NONE, 0, 0, true);
}

// The values the editor's screens bind to. Written only on a change: each write redraws.
void setSubject(lv_subject_t *subject, const char *text) {
  if (strcmp(lv_subject_get_string(subject), text) != 0) lv_subject_copy_string(subject, text);
}
void setSubject(lv_subject_t *subject, int value) {
  if (lv_subject_get_int(subject) != value) lv_subject_set_int(subject, value);
}

void batteryTextOf(char (&out)[12]) {
  if (status.battery < 0) lv_snprintf(out, sizeof(out), "USB");
  else lv_snprintf(out, sizeof(out), "%s%d%%", status.charging ? LV_SYMBOL_CHARGE " " : "", status.battery);
}

void refreshBar() {
  setSubject(subject_clock, status.clock);
  char percent[8];
  if (status.battery < 0) lv_snprintf(percent, sizeof(percent), "USB");
  else lv_snprintf(percent, sizeof(percent), "%d%%", status.battery);
  setSubject(subject_battery, percent);
  setSubject(subject_charging, status.battery >= 0 && status.charging);
  setSubject(subject_wifi_connected, status.wifi);
  setSubject(subject_wifi_network, status.wifi ? status.network : "Not connected");
  setSubject(subject_wifi_address, status.wifi ? status.address : "-");
  setSubject(subject_battery_details, status.device);
  setSubject(subject_battery_voltage, status.voltage);
  setSubject(subject_uptime, status.uptime);
  setSubject(subject_firmware, status.firmware);
}

void refreshLauncher() {
  char text[16] = "", one[6];
  int running = 0;
  for (const Countdown &t : timers) {
    if (t.empty()) continue;
    if (running++ > 0) strcat(text, "\n");
    strcat(text, mmss(one, t.seconds(lv_tick_get())));
  }
  setSubject(subject_timer_times, text);
  setSubject(subject_timers_running, running);
}

// A screen made in the editor. The old screen is emptied first: two large screens
// at once would not fit in LVGL's memory.
void showMade(lv_obj_t *(*create)(void)) {
  forgetScreen();
  lv_obj_clean(lv_screen_active());
  loadScreen(create());
}

// The launcher is made in the editor: ui/screens/launcher.xml.
void buildLauncher() { showMade(launcher_create); }

// ---- Settings: ui/screens/settings.xml. Its steppers write the subjects, the
// firmware keeps the settings of the same meaning equal to them. --------------------

struct Bound {
  const char *key;
  lv_subject_t **subject;  // created by ui_init()
};
const Bound SETTINGS[] = {
    {"alarm_vol", &subject_volume}, {"bright", &subject_brightness}, {"dim", &subject_dimmed},
    {"clock_min", &subject_clock_min}, {"off_min", &subject_off_min}};
void (*storeSetting)(const char *key, int value) = nullptr;

// ---- Timer: ui/screens/timer.xml. The firmware draws the numerals into "digits" and
// moves the edge of "disc"; everything else follows the subjects. ------------------------

void refreshTimer() {
  const uint32_t now = lv_tick_get();
  const Countdown &t = timers[selected];
  setSubject(subject_timer_running, t.running);
  setSubject(subject_timer_empty, t.empty());
  setSubject(subject_timer_other_number, selected == 0 ? "2" : "1");
  char text[6];
  setSubject(subject_timer_other_time, mmss(text, timers[1 - selected].seconds(now)));
  setDigits(digits, digitText, t.seconds(now));
  // Both gradient stops at one height make a hard edge: the disc drains. Stopped, it is all plum.
  const uint8_t edge = t.running ? 255 - t.level(now) : 255;
  if (lv_obj_get_style_bg_main_stop(drain, LV_PART_MAIN) == edge) return;
  lv_obj_set_style_bg_main_stop(drain, edge, LV_PART_MAIN);
  lv_obj_set_style_bg_grad_stop(drain, edge, LV_PART_MAIN);
}

void buildTimer() {
  showMade(timer_create);
  lv_obj_t *screen = lv_screen_active();
  drain = lv_obj_find_by_name(screen, "disc");
  digits = lv_obj_find_by_name(screen, "digits");
  lv_obj_clean(digits);  // anything placed there in the editor
  digitText[0] = '\0';
  lv_obj_add_event_cb(digits, drawDigits, LV_EVENT_DRAW_MAIN, digitText);
  refreshTimer();
}

// ---- Units: category, food, values ----------------------------------------------------

constexpr int UNITS_TOP = -1, UNITS_VOLUMES = 0;
int builtUnits = INT32_MIN;
int scrolledTo[2] = {};  // of the categories and of the foods, so going back finds the same rows

int unitsPage() { return (category + 1) * 100 + food + 1; }
int unitsDepth() { return category == UNITS_TOP ? 0 : category == UNITS_VOLUMES || food >= 0 ? 2 : 1; }

// A card of rows, iOS style (style_ios_card in ui/globals.xml).
lv_obj_t *iosCard(lv_obj_t *list) {
  lv_obj_t *card = lv_obj_create(list);
  lv_obj_add_style(card, &style_ios_card, LV_PART_MAIN);
  lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_scrollable(card, false);
  lv_obj_set_clickable(card, false);
  return card;
}

lv_obj_t *iosText(lv_obj_t *list, lv_style_t *style, const char *text) {
  lv_obj_t *o = lv_label_create(list);
  lv_obj_add_style(o, style, LV_PART_MAIN);
  lv_label_set_text(o, text);
  return o;
}

// A row of a card that leads on. index goes to onClick as user data.
void linkRow(lv_obj_t *card, const char *name, bool last, int index, lv_event_cb_t onClick) {
  lv_obj_t *row = info_row_create(card, name, "", !last, true);
  lv_obj_add_event_cb(row, onClick, LV_EVENT_CLICKED, (void *)(intptr_t)index);
}

// The list the row's card is in.
lv_obj_t *listOf(lv_event_t *e) { return lv_obj_get_parent(lv_obj_get_parent((lv_obj_t *)lv_event_get_target(e))); }

// The screen is made in the editor (ui/screens/units.xml); its list is filled here.
void buildUnits() {
  builtUnits = unitsPage();
  const Units::Group *group = category > UNITS_VOLUMES ? &Units::GROUPS[category - 1] : nullptr;
  const Units::Food *item = group != nullptr && food >= 0 ? &group->foods[food] : nullptr;
  setSubject(subject_units_title, item != nullptr ? item->name : group != nullptr ? group->name : category == UNITS_VOLUMES ? "Cups & Spoons" : "Units");
  showMade(units_create);
  lv_obj_t *list = lv_obj_find_by_name(lv_screen_active(), "list");
  lv_obj_clean(list);  // anything placed there in the editor
  // Centre the column too, not only the cards in it: a list with nothing as wide
  // as the screen would otherwise sit at the left. units.xml says the same.
  lv_obj_set_style_flex_track_place(list, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN);

  if (unitsDepth() == 2) {
    lv_obj_t *card = iosCard(list);
    lv_obj_set_style_margin_top(card, 16, LV_PART_MAIN);
    const Units::Measure *shown[sizeof(Units::MEASURES) / sizeof(Units::MEASURES[0])];
    size_t count = 0;
    for (const Units::Measure &m : Units::MEASURES) {
      if (item == nullptr || (item->cup != 0 ? m.ofFood : m.ofPowder)) shown[count++] = &m;
    }
    char value[12];
    for (size_t i = 0; i < count; ++i) {
      info_row_create(card, shown[i]->name, item == nullptr ? Units::millilitres(value, *shown[i]) : Units::grams(value, *item, *shown[i]),
                      i + 1 < count, false);
    }
    char note[160];
    lv_snprintf(note, sizeof(note), "%sLevel cups and spoons. 1 cup = 250 ml, 1 tbsp = 15 ml, 1 tsp = 5 ml.", item != nullptr ? item->note : "");
    iosText(list, &style_ios_footer, note);
    return;
  }

  if (group != nullptr) {
    lv_obj_t *card = iosCard(list);
    lv_obj_set_style_margin_top(card, 16, LV_PART_MAIN);
    for (int i = 0; i < group->count; ++i) {
      linkRow(card, group->foods[i].name, i + 1 == group->count, i, [](lv_event_t *e) {
        scrolledTo[1] = lv_obj_get_scroll_y(listOf(e));
        food = (int)(intptr_t)lv_event_get_user_data(e);
        refreshSoon();
      });
    }
  } else {
    const auto open = [](lv_event_t *e) {
      scrolledTo[0] = lv_obj_get_scroll_y(listOf(e));
      scrolledTo[1] = 0;
      category = (int)(intptr_t)lv_event_get_user_data(e);
      refreshSoon();
    };
    lv_obj_t *volumes = iosCard(list);
    lv_obj_set_style_margin_top(volumes, 16, LV_PART_MAIN);
    linkRow(volumes, "Cups & Spoons", true, UNITS_VOLUMES, open);
    iosText(list, &style_ios_header, "INGREDIENTS");
    lv_obj_t *groups = iosCard(list);
    int i = 0;
    for (const Units::Group &g : Units::GROUPS) {
      ++i;
      linkRow(groups, g.name, i == (int)(sizeof(Units::GROUPS) / sizeof(Units::GROUPS[0])), i, open);
    }
  }
  // Back from a deeper level finds the list where it was left.
  lv_obj_update_layout(list);
  lv_obj_scroll_to_y(list, scrolledTo[unitsDepth()], LV_ANIM_OFF);
}

// ---- Recipes: the list, then one recipe ---------------------------------------------------
// In the Units screen (units.xml): the same bar, title and list.

int recipe = 0;            // id of the open recipe, 0 = the list
int builtRecipe = -1;      // what the screen shows, -1 = no recipe page
bool recipesStale = false;  // the portal changed what is shown
int recipesScrolled = 0;   // of the list, so going back finds the same rows

// The rows are link_row and ingredient_row (ui/components), not info_row: 40 info_rows,
// each with a bindable value, do not fit in LVGL's memory.
void buildRecipes() {
  static char text[Recipes::MAX_BYTES + 1];  // labels copy what they show, so one buffer does
  Recipes::Line lines[Recipes::MAX_LINES];
  const char *title = "Recipes";
  int count = 0;
  if (recipe != 0) {
    if (Screens::loadRecipe != nullptr && Screens::loadRecipe(recipe, text, sizeof(text))) {
      count = Recipes::split(text, &title, lines, Recipes::MAX_LINES);
    } else {
      recipe = 0;  // deleted in the portal meanwhile
    }
  }
  // The list built again in place stays where it was scrolled to.
  if (recipe == 0 && builtRecipe == 0) recipesScrolled = lv_obj_get_scroll_y(lv_obj_find_by_name(lv_screen_active(), "list"));
  builtRecipe = recipe;
  recipesStale = false;

  setSubject(subject_units_title, title);
  showMade(units_create);
  lv_obj_t *list = lv_obj_find_by_name(lv_screen_active(), "list");
  lv_obj_clean(list);
  lv_obj_set_style_flex_track_place(list, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN);
  lv_obj_t *card = iosCard(list);
  lv_obj_set_style_margin_top(card, 16, LV_PART_MAIN);

  if (recipe != 0) {
    for (int i = 0; i < count; ++i) ingredient_row_create(card, lines[i].name, lines[i].amount, i + 1 < count);
    return;
  }
  if (Screens::recipes.count == 0) {
    info_row_create(card, "No recipes yet", "", false, false);
    char note[112];
    lv_snprintf(note, sizeof(note), "Add one from a phone or computer on the same WiFi: open %s/app/ in the browser.",
                status.wifi ? status.address : "192.168.4.1");
    iosText(list, &style_ios_footer, note);
    return;
  }
  for (int i = 0; i < Screens::recipes.count; ++i) {
    const Recipes::Entry &r = Screens::recipes.entries[i];
    lv_obj_t *row = link_row_create(card, r.name, i + 1 < Screens::recipes.count);
    lv_obj_add_event_cb(row, [](lv_event_t *e) {
      recipesScrolled = lv_obj_get_scroll_y(listOf(e));
      recipe = (int)(intptr_t)lv_event_get_user_data(e);
      refreshSoon();
    }, LV_EVENT_CLICKED, (void *)(intptr_t)r.id);
  }
  lv_obj_update_layout(list);
  lv_obj_scroll_to_y(list, recipesScrolled, LV_ANIM_OFF);
}

// ---- Alarm: covers whatever is open ---------------------------------------------------

void closeAlarm() {
  if (alarmBox != nullptr) lv_obj_delete(alarmBox);
  alarmBox = alarmDigits = alarmClock = alarmBattery = nullptr;
  alarmOf = -1;
}

void openAlarm(int timer) {
  closeAlarm();
  alarmOf = timer;
  alarmBox = area(lv_layer_top(), 0, 0, W, H);
  paint(alarmBox, SAND, PLUM, 0);
  lv_obj_set_clickable(alarmBox, true);
  lv_obj_add_event_cb(alarmBox, [](lv_event_t *) {
    lv_indev_wait_release(lv_indev_active());  // or the same touch would press the button underneath
    Screens::dismiss();
  }, LV_EVENT_PRESSED, nullptr);

  alarmClock = label(alarmBox, &lv_font_montserrat_28, "");
  lv_obj_set_pos(alarmClock, BAR_PAD, 13);
  alarmBattery = label(alarmBox, &lv_font_montserrat_28, "");
  lv_obj_align(alarmBattery, LV_ALIGN_TOP_RIGHT, -BAR_PAD, 13);
  lv_obj_align(label(alarmBox, &lv_font_montserrat_48, timer == 0 ? "Timer 1" : "Timer 2"), LV_ALIGN_TOP_MID, 0, 96);
  alarmText[0] = '\0';
  alarmDigits = digitRow(alarmBox, (W - DIGITS_W) / 2, 184, alarmText);
  lv_obj_align(label(alarmBox, &lv_font_montserrat_32, "since it finished"), LV_ALIGN_TOP_MID, 0, 316);
  lv_obj_align(label(alarmBox, &lv_font_montserrat_40, "Touch to stop"), LV_ALIGN_TOP_MID, 0, 408);
}

void refreshAlarm() {
  const uint32_t now = lv_tick_get();
  const bool lit = ((uint32_t)-timers[alarmOf].remaining(now) / FLASH_MS) % 2 == 0;
  const lv_color_t fill = lv_color_hex(lit ? SAND : BLACK);
  if (!lv_color_eq(lv_obj_get_style_bg_color(alarmBox, LV_PART_MAIN), fill)) {
    lv_obj_set_style_bg_color(alarmBox, fill, LV_PART_MAIN);
    lv_obj_set_style_text_color(alarmBox, lv_color_hex(lit ? PLUM : SAND), LV_PART_MAIN);
  }
  setText(alarmClock, status.clock);
  char text[12];
  batteryTextOf(text);
  setText(alarmBattery, text);
  setDigits(alarmDigits, alarmText, timers[alarmOf].seconds(now));
}

// ---- Idle clock: covers whatever is open, under an alarm --------------------------------
// Running timers come first. Without one, hours over minutes in large numerals.

char idleDrawn[6] = "", idleText[2][6];
int idleMode = -1;  // bit i set: timer i runs

int idleRunning() {
  int mode = 0;
  for (int i = 0; i < 2; ++i) mode |= timers[i].running ? 1 << i : 0;
  return mode;
}

void buildIdle(int mode) {
  lv_obj_clean(idleBox);
  idleClock = idleSmall = idleDigits[0] = idleDigits[1] = nullptr;
  idleMode = mode;
  idleDrawn[0] = '\0';
  if (mode == 0) {
    idleClock = area(idleBox, (W - IDLE_W) / 2, (H - IDLE_H) / 2, IDLE_W, IDLE_H);
    lv_obj_add_event_cb(idleClock, drawIdle, LV_EVENT_DRAW_MAIN, nullptr);
    return;
  }
  const int count = (mode & 1) + (mode >> 1 & 1);
  const int height = count * (IDLE_NAME_H + IDLE_NAME_GAP + DIGIT_H) + (count - 1) * IDLE_TIMER_GAP + IDLE_SMALL_GAP + IDLE_SMALL_H;
  int y = (H - height) / 2;
  for (int i = 0; i < 2; ++i) {
    if ((mode & 1 << i) == 0) continue;
    if (y > (H - height) / 2) y += IDLE_TIMER_GAP;
    lv_obj_t *name = area(idleBox, 0, y, W, IDLE_NAME_H);
    flow(name, LV_FLEX_FLOW_ROW, 14);
    paint(area(name, 0, 0, 22, 22), RED, SAND, LV_RADIUS_CIRCLE);
    label(name, &lv_font_montserrat_34, i == 0 ? "Timer 1" : "Timer 2");
    y += IDLE_NAME_H + IDLE_NAME_GAP;
    idleText[i][0] = '\0';
    idleDigits[i] = digitRow(idleBox, (W - DIGITS_W) / 2, y, idleText[i]);
    y += DIGIT_H;
  }
  idleSmall = label(idleBox, &lv_font_montserrat_42, "");
  lv_obj_set_style_text_color(idleSmall, lv_color_hex(SAGE), LV_PART_MAIN);
  lv_obj_align(idleSmall, LV_ALIGN_TOP_MID, 0, y + IDLE_SMALL_GAP);
}

void refreshIdle() {
  const int mode = idleRunning();
  if (mode != idleMode) buildIdle(mode);
  if (idleClock != nullptr && strcmp(idleDrawn, status.clock) != 0) {  // a new minute
    strcpy(idleDrawn, status.clock);
    lv_obj_invalidate(idleClock);
  }
  setText(idleSmall, status.clock);
  for (int i = 0; i < 2; ++i) {
    if (idleDigits[i] != nullptr) setDigits(idleDigits[i], idleText[i], timers[i].seconds(lv_tick_get()));
  }
}

void refresh() {
  if (view == View::None) return;
  const int over = Screens::ringing();
  if (over >= 0) {
    if (over != alarmOf) openAlarm(over);
    refreshAlarm();
    return;  // the screen underneath is covered
  }
  if (alarmOf >= 0) closeAlarm();
  if (idleBox != nullptr) {
    refreshIdle();
    return;
  }

  if (view == View::Timer) refreshTimer();
  if (view == View::Units && unitsPage() != builtUnits) buildUnits();
  if (view == View::Recipes && (recipe != builtRecipe || recipesStale)) buildRecipes();
  if (view == View::Launcher) refreshLauncher();
  refreshBar();
}

}  // namespace

void Screens::begin() { ui_init(""); }

// The callbacks of the editor's screens (event_cb in ui/screens/*.xml).
extern "C" void ui_open_timer(lv_event_t *) {
  if (Screens::onOpenTimer) Screens::onOpenTimer();
}
extern "C" void ui_open_units(lv_event_t *) {
  if (Screens::onOpenUnits) Screens::onOpenUnits();
}
extern "C" void ui_open_recipes(lv_event_t *) {
  if (Screens::onOpenRecipes) Screens::onOpenRecipes();
}
extern "C" void ui_open_settings(lv_event_t *) {
  if (Screens::onOpenSettings) Screens::onOpenSettings();
}
extern "C" void ui_go_home(lv_event_t *) {
  if (Screens::onHome) Screens::onHome();
}
// The timer's taps (ui/screens/timer.xml).
extern "C" void ui_timer_add(lv_event_t *e) {
  const char *seconds = (const char *)lv_event_get_user_data(e);  // user_data in the XML
  if (seconds != nullptr) timers[selected].add((uint32_t)atoi(seconds) * 1000);
  refreshSoon();
}
extern "C" void ui_timer_reset(lv_event_t *) {
  timers[selected].reset();
  refreshSoon();
}
extern "C" void ui_timer_toggle(lv_event_t *) {
  Countdown &t = timers[selected];
  if (t.running) t.pause(lv_tick_get());
  else t.start(lv_tick_get());
  refreshSoon();
}
extern "C" void ui_timer_switch(lv_event_t *) {
  selected = 1 - selected;
  refreshSoon();
}
// The chevron of units.xml, which the recipes use too.
extern "C" void ui_units_back(lv_event_t *) {
  const bool up = view == View::Recipes ? Screens::recipesBack() : Screens::unitsBack();
  if (!up && Screens::onHome) Screens::onHome();
}
extern "C" void ui_test_sound(lv_event_t *) {
  if (Screens::onTestSound) Screens::onTestSound();
}

void Screens::showLauncher() {
  view = View::Launcher;
  buildLauncher();
}

void Screens::showTimer() {
  view = View::Timer;
  buildTimer();
}

void Screens::showSettings() {
  view = View::Settings;
  showMade(settings_create);
}

void Screens::bindSettings(int (*get)(const char *key), void (*set)(const char *key, int value)) {
  storeSetting = set;
  for (const Bound &b : SETTINGS) {
    lv_subject_set_int(*b.subject, get(b.key));
    // Called at once with the value just set: set() stores nothing then.
    lv_subject_add_observer(*b.subject, [](lv_observer_t *o, lv_subject_t *subject) {
      if (storeSetting) storeSetting((const char *)lv_observer_get_user_data(o), lv_subject_get_int(subject));
    }, (void *)b.key);
  }
}

void Screens::settingChanged(const char *key, int value) {
  for (const Bound &b : SETTINGS) {
    if (strcmp(b.key, key) == 0) setSubject(*b.subject, value);
  }
}

void Screens::showUnits() {
  view = View::Units;
  category = food = -1;
  scrolledTo[0] = scrolledTo[1] = 0;
  buildUnits();
}

bool Screens::unitsBack() {
  if (category < 0) return false;
  if (food >= 0) food = -1;
  else category = -1;
  refreshSoon();
  return true;
}

void Screens::showRecipes() {
  view = View::Recipes;
  recipe = recipesScrolled = 0;
  builtRecipe = -1;
  buildRecipes();
}

bool Screens::recipesBack() {
  if (recipe == 0) return false;
  recipe = 0;
  refreshSoon();
  return true;
}

void Screens::recipesChanged(int id) {
  if (view == View::Recipes && (recipe == 0 || recipe == id)) recipesStale = true;
}

void Screens::update(const Status &now) {
  status = now;
  refresh();
}

void Screens::showIdle(bool on) {
  if (on == idleShown()) return;
  if (!on) {
    lv_obj_delete(idleBox);
    idleBox = idleClock = idleSmall = idleDigits[0] = idleDigits[1] = nullptr;
    refresh();
    return;
  }
  idleBox = area(lv_layer_top(), 0, 0, W, H);
  paint(idleBox, BLACK, SAND, 0);
  lv_obj_set_clickable(idleBox, true);
  // main.cpp takes the touch as activity and closes the clock; the finger must not press what is underneath.
  lv_obj_add_event_cb(idleBox, [](lv_event_t *) { lv_indev_wait_release(lv_indev_active()); }, LV_EVENT_PRESSED, nullptr);
  idleMode = -1;
  refreshIdle();
}

bool Screens::idleShown() { return idleBox != nullptr; }

int32_t Screens::nextAlarm() {
  int32_t next = NO_ALARM;
  for (const Countdown &t : timers) {
    if (t.running && t.remaining(lv_tick_get()) < next) next = t.remaining(lv_tick_get());
  }
  return next;
}

int Screens::ringing() {
  for (int i = 0; i < 2; ++i) {
    if (timers[i].done(lv_tick_get())) return i;
  }
  return -1;
}

void Screens::dismiss() {
  const int i = ringing();
  if (i < 0) return;
  timers[i].reset();
  refreshSoon();
}
