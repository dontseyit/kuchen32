#include "Screens.h"

#include <string.h>

#include "Units.h"

Countdown Screens::timers[2];
void (*Screens::onOpenTimer)() = nullptr;
void (*Screens::onOpenUnits)() = nullptr;
void (*Screens::onHome)() = nullptr;

namespace {

using Screens::timers;

// ---- Look: solid shapes on black. Colours: "Retrotronic DX" (lospec.com). Sand
// is the ink. It is too weak on RED (2.9:1), so red never carries text. ----------

constexpr uint32_t BLACK = 0x000000;  // not in the palette: black pixels of an AMOLED are off
constexpr uint32_t SAND = 0xD1BFB0, SAGE = 0x7A9C96, STEEL = 0x486B7F, SLATE = 0x444760;
constexpr uint32_t PLUM = 0x392B35, WINE = 0x713F52, RED = 0xBB474F;

constexpr int W = 410, H = 502, PAD = 8;
constexpr int BAR_H = 56, BAR_PAD = 36;  // the texts keep clear of the panel's round corners
constexpr int TILE_Y = 60, TILE_H = 213, TILE_GAP = 8;
// Units: a title that leads back, above a list. A row is cut off at the bottom, which shows that the list scrolls.
constexpr int TITLE_H = 62, ROW_H = 84, ROW_PAD = 28;
// Timer screen: a quarter of the middle is one + button, behind the disc and the digits.
constexpr int QUARTER_Y = 62, QUARTER_W = W / 2, QUARTER_H = 162;
constexpr int DISC = 230, DISC_Y = 109, DIGITS_Y = 172;
constexpr int GO_Y = 402, GO_H = 78, RESET_X = 20, RESET_W = 88, GO_X = 122, GO_W = 268;
constexpr int CORNER = 10;
constexpr int CELL_W = 84, COLON_W = 40, DIGIT_H = 104, DIGITS_W = 4 * CELL_W + COLON_W, STROKE = 14;

constexpr int IDLE_X2 = 3;  // the idle clock's numerals, in halves of the timer's size
constexpr int IDLE_W = 2 * CELL_W * IDLE_X2 / 2, IDLE_ROW = DIGIT_H * IDLE_X2 / 2, IDLE_GAP = 14, IDLE_H = 2 * IDLE_ROW + IDLE_GAP;
// With timers running: each one's name over its time, the clock small below.
constexpr int IDLE_NAME_H = 42, IDLE_NAME_GAP = 10, IDLE_TIMER_GAP = 26, IDLE_SMALL_GAP = 34, IDLE_SMALL_H = 48;

constexpr uint32_t FLASH_MS = 500;       // one flash a second: below the 3 a second that can trigger seizures

enum class View : uint8_t { None, Launcher, Timer, Units };
View view = View::None;
int selected = 0;
int alarmOf = -1;  // timer shown by the open alarm
// Where the units are: -1 = the list itself is shown. Category 0 is the volumes, the others are Units::GROUPS.
int category = -1, food = -1;
Screens::Status status;

// Objects of the visible screen, null when it has none.
lv_obj_t *root, *clockLabel, *batteryLabel;
lv_obj_t *launcherTimes, *launcherNotice;
lv_obj_t *otherTime, *digits, *drain;  // drain: the disc, only while it drains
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

void triangle(const Pen &p, int x1, int y1, int x2, int y2, int x3, int y3) {
  lv_draw_triangle_dsc_t d;
  lv_draw_triangle_dsc_init(&d);
  d.p[0] = {p.x + x1, p.y + y1};
  d.p[1] = {p.x + x2, p.y + y2};
  d.p[2] = {p.x + x3, p.y + y3};
  d.color = p.ink;
  lv_draw_triangle(p.layer, &d);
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

enum class Shape : intptr_t { Play, Pause, Square, Dial, Cup, Back, Next };

void drawShape(lv_event_t *e) {
  Pen p = penFor(e);
  switch ((Shape)(intptr_t)lv_event_get_user_data(e)) {
    case Shape::Play: triangle(p, 0, 0, 28, 16, 0, 32); break;
    case Shape::Pause:
      rect(p, 2, 2, 9, 28);
      rect(p, 17, 2, 9, 28);
      break;
    case Shape::Square: rect(p, 0, 2, 28, 28); break;
    case Shape::Dial:
      rect(p, 0, 0, 116, 116, LV_RADIUS_CIRCLE);
      p.ink = lv_color_hex(RED);
      arc(p, 58, 58, 29, 270, 360, 58);
      p.ink = lv_color_hex(PLUM);
      rect(p, 50, 50, 16, 16, LV_RADIUS_CIRCLE);
      break;
    case Shape::Cup:  // a measuring cup, half full
      p.ink = lv_color_hex(PLUM);
      arc(p, 84, 52, 22, 0, 360, 12);
      rect(p, 4, 8, 80, 100);
      p.ink = lv_color_hex(SAND);
      rect(p, 14, 56, 60, 42);
      rect(p, 50, 22, 24, 6);
      rect(p, 50, 38, 24, 6);
      break;
    case Shape::Back:
      line(p, 13, 3, 3, 13, 5);
      line(p, 3, 13, 13, 23, 5);
      break;
    case Shape::Next:
      line(p, 3, 3, 13, 13, 5);
      line(p, 13, 13, 3, 23, 5);
      break;
  }
}

// ---- Building blocks -------------------------------------------------------------

// A plain area without any theme styling. Children inherit its ink.
lv_obj_t *area(lv_obj_t *parent, int x, int y, int w, int h) {
  lv_obj_t *o = lv_obj_create(parent);
  lv_obj_remove_style_all(o);
  lv_obj_remove_flag(o, (lv_obj_flag_t)(LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE));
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

lv_obj_t *button(lv_obj_t *parent, int x, int y, int w, int h, uint32_t fill, uint32_t ink, int radius, lv_event_cb_t onClick,
                 intptr_t arg = 0) {
  lv_obj_t *o = area(parent, x, y, w, h);
  paint(o, fill, ink, radius);
  lv_obj_set_style_bg_color(o, lv_color_mix(lv_color_hex(0x808080), lv_color_hex(fill), LV_OPA_50), LV_STATE_PRESSED);
  flow(o, LV_FLEX_FLOW_ROW, 14);
  lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE);
  if (onClick != nullptr) lv_obj_add_event_cb(o, onClick, LV_EVENT_CLICKED, (void *)arg);
  return o;
}

lv_obj_t *label(lv_obj_t *parent, const lv_font_t *font, const char *text) {
  lv_obj_t *o = lv_label_create(parent);
  lv_obj_set_style_text_font(o, font, LV_PART_MAIN);
  lv_label_set_text(o, text);
  return o;
}

lv_obj_t *shape(lv_obj_t *parent, Shape kind, int w, int h) {
  lv_obj_t *o = area(parent, 0, 0, w, h);
  lv_obj_add_event_cb(o, drawShape, LV_EVENT_DRAW_MAIN, (void *)kind);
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

void clear() {
  lv_obj_clean(root);
  clockLabel = batteryLabel = nullptr;
  launcherTimes = launcherNotice = nullptr;
  otherTime = digits = drain = nullptr;
}

void batteryTextOf(char (&out)[12]) {
  if (status.battery < 0) lv_snprintf(out, sizeof(out), "USB");
  else lv_snprintf(out, sizeof(out), "%s%d%%", status.charging ? LV_SYMBOL_CHARGE " " : "", status.battery);
}

void refreshBar() {
  setText(clockLabel, status.clock);
  char text[12];
  batteryTextOf(text);
  setText(batteryLabel, text);
}

// Clock and battery; in an app a tap on them leads back to the launcher.
void buildBar(bool inApp) {
  lv_obj_t *bar = button(root, 0, 0, W, BAR_H, BLACK, SAND, CORNER, [](lv_event_t *) { if (Screens::onHome) Screens::onHome(); });
  lv_obj_set_style_pad_hor(bar, BAR_PAD, LV_PART_MAIN);
  if (!inApp) lv_obj_remove_flag(bar, LV_OBJ_FLAG_CLICKABLE);
  clockLabel = label(bar, &lv_font_montserrat_28, "");
  lv_obj_set_flex_grow(clockLabel, 1);
  batteryLabel = label(bar, &lv_font_montserrat_28, "");
  refreshBar();
}

void refreshLauncher() {
  char text[16] = "", one[6];
  for (const Countdown &t : timers) {
    if (t.empty()) continue;
    if (text[0] != '\0') strcat(text, "\n");
    strcat(text, mmss(one, t.seconds(lv_tick_get())));
  }
  setText(launcherTimes, text);
  lv_obj_set_flag(launcherTimes, LV_OBJ_FLAG_HIDDEN, text[0] == '\0');
  setText(launcherNotice, status.notice);
}

// Icon on the left; the returned column on the right holds the name and whatever the app adds.
lv_obj_t *buildTile(int index, uint32_t fill, uint32_t ink, Shape icon, const char *name, lv_event_cb_t onClick) {
  lv_obj_t *tile = button(root, PAD, TILE_Y + index * (TILE_H + TILE_GAP), W - 2 * PAD, TILE_H, fill, ink, CORNER, onClick);
  lv_obj_set_flex_align(tile, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_left(tile, 26, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(tile, 28, LV_PART_MAIN);
  shape(tile, icon, 116, 116);
  lv_obj_t *texts = area(tile, 0, 0, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
  flow(texts, LV_FLEX_FLOW_COLUMN, 6);
  lv_obj_set_flex_align(texts, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
  label(texts, &lv_font_montserrat_42, name);
  return texts;
}

void buildLauncher() {
  clear();
  buildBar(false);
  launcherNotice = label(root, &lv_font_montserrat_20, "");
  lv_obj_set_style_text_align(launcherNotice, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
  lv_obj_align(launcherNotice, LV_ALIGN_TOP_MID, 0, 6);
  // ponytail: two tiles fill the screen. A third and fourth app need half-width tiles.
  lv_obj_t *timer = buildTile(0, SLATE, SAND, Shape::Dial, "Timer", [](lv_event_t *) { if (Screens::onOpenTimer) Screens::onOpenTimer(); });
  launcherTimes = label(timer, &lv_font_montserrat_36, "");
  buildTile(1, SAGE, BLACK, Shape::Cup, "Units", [](lv_event_t *) { if (Screens::onOpenUnits) Screens::onOpenUnits(); });
  refreshLauncher();
}

// What decides the timer screen's layout; a change rebuilds it.
int timerLayout() {
  const Countdown &t = timers[selected];
  return selected * 4 + (t.running ? 2 : 0) + (t.empty() ? 1 : 0);
}
int builtLayout = -1;

void refreshTimer() {
  const uint32_t now = lv_tick_get();
  char text[6];
  setText(otherTime, mmss(text, timers[1 - selected].seconds(now)));
  setDigits(digits, digitText, timers[selected].seconds(now));
  if (drain == nullptr) return;
  // Both gradient stops at the same height make a hard edge: the disc drains.
  const uint8_t edge = 255 - timers[selected].level(now);
  if (lv_obj_get_style_bg_main_stop(drain, LV_PART_MAIN) == edge) return;
  lv_obj_set_style_bg_main_stop(drain, edge, LV_PART_MAIN);
  lv_obj_set_style_bg_grad_stop(drain, edge, LV_PART_MAIN);
}

void buildTimer() {
  clear();
  builtLayout = timerLayout();
  const bool running = timers[selected].running, empty = timers[selected].empty();
  buildBar(true);

  // The other timer: its time, and a tap switches to it.
  lv_obj_t *other = button(root, (W - 144) / 2, 6, 144, 48, PLUM, SAND, CORNER, [](lv_event_t *) {
    selected = 1 - selected;
    refreshSoon();
  });
  flow(other, LV_FLEX_FLOW_ROW, 10);
  lv_obj_t *number = area(other, 0, 0, 30, 30);
  paint(number, SAND, PLUM, LV_RADIUS_CIRCLE);
  lv_obj_center(label(number, &lv_font_montserrat_20, selected == 0 ? "2" : "1"));
  otherTime = label(other, &lv_font_montserrat_28, "");
  lv_obj_set_width(otherTime, 86);  // fixed, like the launcher's times

  if (!running) {
    static const struct { const char *number, *unit; uint32_t ms; } ADD[] = {
        {"+10", "min", 600000}, {"+5", "min", 300000}, {"+1", "min", 60000}, {"+30", "sec", 30000}};
    for (int i = 0; i < 4; ++i) {
      const bool right = i % 2 != 0, low = i >= 2;
      // Black on black: only a press shows the quarter. It is made before the disc, so it lights up behind it.
      lv_obj_t *b = button(root, right ? W - QUARTER_W : 0, QUARTER_Y + (low ? QUARTER_H : 0), QUARTER_W, QUARTER_H, BLACK, SAND, CORNER,
                           [](lv_event_t *e) {
        timers[selected].add((uint32_t)(intptr_t)lv_event_get_user_data(e));
        refreshSoon();
      }, (intptr_t)ADD[i].ms);
      lv_obj_set_style_bg_color(b, lv_color_hex(SLATE), LV_STATE_PRESSED);
      flow(b, LV_FLEX_FLOW_COLUMN, 0);
      const lv_flex_align_t side = right ? LV_FLEX_ALIGN_END : LV_FLEX_ALIGN_START;
      lv_obj_set_flex_align(b, low ? LV_FLEX_ALIGN_END : LV_FLEX_ALIGN_START, side, side);
      lv_obj_set_style_pad_hor(b, 30, LV_PART_MAIN);
      lv_obj_set_style_pad_ver(b, 10, LV_PART_MAIN);
      label(b, &lv_font_montserrat_42, ADD[i].number);
      label(b, &lv_font_montserrat_22, ADD[i].unit);
    }
  }

  lv_obj_t *disc = area(root, (W - DISC) / 2, DISC_Y, DISC, DISC);
  paint(disc, PLUM, SAND, LV_RADIUS_CIRCLE);
  if (running) {
    lv_obj_set_style_bg_grad_color(disc, lv_color_hex(STEEL), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_dir(disc, LV_GRAD_DIR_VER, LV_PART_MAIN);
    drain = disc;
  }
  digitText[0] = '\0';
  digits = digitRow(root, (W - DIGITS_W) / 2, DIGITS_Y, digitText);

  if (!empty) {
    lv_obj_t *reset = button(root, RESET_X, GO_Y, RESET_W, GO_H, WINE, SAND, CORNER, [](lv_event_t *) {
      timers[selected].reset();
      refreshSoon();
    });
    shape(reset, Shape::Square, 28, 32);

    lv_obj_t *go = button(root, GO_X, GO_Y, GO_W, GO_H, SAGE, BLACK, CORNER, [](lv_event_t *) {
      Countdown &t = timers[selected];
      if (t.running) t.pause(lv_tick_get());
      else t.start(lv_tick_get());
      refreshSoon();
    });
    shape(go, running ? Shape::Pause : Shape::Play, 28, 32);
    label(go, &lv_font_montserrat_34, running ? "Pause" : "Start");
  }
  refreshTimer();
}

// ---- Units: category, food, values ----------------------------------------------------

constexpr int UNITS_TOP = -1, UNITS_VOLUMES = 0;
int builtUnits = INT32_MIN;
int scrolledTo[2] = {};  // of the categories and of the foods, so going back finds the same rows

int unitsPage() { return (category + 1) * 100 + food + 1; }
int unitsDepth() { return category == UNITS_TOP ? 0 : category == UNITS_VOLUMES || food >= 0 ? 2 : 1; }

lv_obj_t *row(lv_obj_t *list, const char *name) {
  lv_obj_t *o = area(list, 0, 0, W, ROW_H);
  lv_obj_set_style_border_side(o, LV_BORDER_SIDE_BOTTOM, LV_PART_MAIN);
  lv_obj_set_style_border_width(o, 2, LV_PART_MAIN);
  lv_obj_set_style_border_color(o, lv_color_hex(PLUM), LV_PART_MAIN);
  lv_obj_set_style_border_opa(o, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_align(label(o, &lv_font_montserrat_34, name), LV_ALIGN_LEFT_MID, ROW_PAD, 0);
  return o;
}

void valueRow(lv_obj_t *list, const char *name, const char *value) {
  lv_obj_align(label(row(list, name), &lv_font_montserrat_42, value), LV_ALIGN_RIGHT_MID, -ROW_PAD, 0);
}

void linkRow(lv_obj_t *list, const char *name, int index, lv_event_cb_t onClick) {
  lv_obj_t *o = row(list, name);
  lv_obj_set_style_bg_color(o, lv_color_hex(SLATE), LV_STATE_PRESSED);
  lv_obj_set_style_bg_opa(o, LV_OPA_COVER, LV_STATE_PRESSED);
  lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(o, onClick, LV_EVENT_CLICKED, (void *)(intptr_t)index);
  lv_obj_t *next = shape(o, Shape::Next, 16, 26);
  lv_obj_set_style_text_color(next, lv_color_hex(SAGE), LV_PART_MAIN);
  lv_obj_align(next, LV_ALIGN_RIGHT_MID, -ROW_PAD, 0);
}

void buildUnits() {
  clear();
  builtUnits = unitsPage();
  buildBar(true);
  const Units::Group *group = category > UNITS_VOLUMES ? &Units::GROUPS[category - 1] : nullptr;
  const Units::Food *item = group != nullptr && food >= 0 ? &group->foods[food] : nullptr;

  lv_obj_t *title = button(root, 0, BAR_H, W, TITLE_H, BLACK, SAGE, CORNER, [](lv_event_t *) {
    if (Screens::unitsBack()) return;
    if (Screens::onHome) Screens::onHome();
  });
  lv_obj_set_flex_align(title, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_left(title, ROW_PAD, LV_PART_MAIN);
  shape(title, Shape::Back, 16, 26);
  label(title, &lv_font_montserrat_34, item != nullptr ? item->name : group != nullptr ? group->name : category == UNITS_VOLUMES ? "Cups & spoons" : "Units");

  lv_obj_t *list = area(root, 0, BAR_H + TITLE_H, W, H - BAR_H - TITLE_H);
  lv_obj_add_flag(list, (lv_obj_flag_t)(LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE));  // clickable: values can be dragged too
  lv_obj_set_scroll_dir(list, LV_DIR_VER);
  lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);

  if (unitsDepth() == 2) {
    char text[12];
    for (const Units::Measure &m : Units::MEASURES) {
      if (item == nullptr) valueRow(list, m.name, Units::millilitres(text, m));
      else if (item->cup != 0 ? m.ofFood : m.ofPowder) valueRow(list, m.name, Units::grams(text, *item, m));
    }
    lv_obj_t *note = label(list, &lv_font_montserrat_24, "");
    lv_label_set_text_fmt(note, "%sLevel cups and spoons. 1 cup = 250 ml, 1 tbsp = 15 ml, 1 tsp = 5 ml.", item != nullptr ? item->note : "");
    lv_obj_set_width(note, W);
    lv_obj_set_style_text_color(note, lv_color_hex(SAGE), LV_PART_MAIN);
    lv_obj_set_style_pad_hor(note, ROW_PAD, LV_PART_MAIN);
    lv_obj_set_style_pad_top(note, 22, LV_PART_MAIN);
    lv_obj_set_style_pad_bottom(note, 60, LV_PART_MAIN);  // the last line clears the round corners
  } else if (group != nullptr) {
    for (int i = 0; i < group->count; ++i) {
      linkRow(list, group->foods[i].name, i, [](lv_event_t *e) {
        scrolledTo[1] = lv_obj_get_scroll_y(lv_obj_get_parent((lv_obj_t *)lv_event_get_target(e)));
        food = (int)(intptr_t)lv_event_get_user_data(e);
        refreshSoon();
      });
    }
  } else {
    const auto open = [](lv_event_t *e) {
      scrolledTo[0] = lv_obj_get_scroll_y(lv_obj_get_parent((lv_obj_t *)lv_event_get_target(e)));
      scrolledTo[1] = 0;
      category = (int)(intptr_t)lv_event_get_user_data(e);
      refreshSoon();
    };
    linkRow(list, "Cups & spoons", UNITS_VOLUMES, open);
    int i = UNITS_VOLUMES;
    for (const Units::Group &g : Units::GROUPS) linkRow(list, g.name, ++i, open);
  }
  if (unitsDepth() < 2) {
    // The last row can be pulled clear of the round corners.
    lv_obj_set_style_pad_bottom(list, 40, LV_PART_MAIN);
    lv_obj_update_layout(list);
    lv_obj_scroll_to_y(list, scrolledTo[unitsDepth()], LV_ANIM_OFF);
  }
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
  lv_obj_add_flag(alarmBox, LV_OBJ_FLAG_CLICKABLE);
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
  if (root == nullptr) return;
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

  if (view == View::Timer && timerLayout() != builtLayout) buildTimer();
  if (view == View::Timer) refreshTimer();
  if (view == View::Units && unitsPage() != builtUnits) buildUnits();
  if (view == View::Launcher) refreshLauncher();
  refreshBar();
}

}  // namespace

void Screens::begin() {
  lv_obj_t *screen = lv_screen_active();
  lv_obj_remove_style_all(screen);
  lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);
  paint(screen, BLACK, SAND, 0);
  root = area(screen, 0, 0, W, H);
}

void Screens::showLauncher() {
  view = View::Launcher;
  buildLauncher();
}

void Screens::showTimer() {
  view = View::Timer;
  buildTimer();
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
  lv_obj_add_flag(idleBox, LV_OBJ_FLAG_CLICKABLE);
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
