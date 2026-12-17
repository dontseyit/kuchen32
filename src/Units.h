// The tables of the Units app: kitchen measures in ml, and what they weigh. No
// hardware. test/test_units compares the weights with official tables.
//
// Metric measures: 1 cup = 250 ml, 1 tbsp = 15 ml, 1 tsp = 5 ml, all level.
#pragma once

#include <stdint.h>
#include <stdio.h>

namespace Units {

struct Measure {
  const char *name;
  uint16_t centiMl;  // 1/100 ml
  bool ofFood;       // listed for foods measured by the cup
  bool ofPowder;     // listed for what is only ever measured by the spoon
};
inline constexpr Measure MEASURES[] = {
    {"1 cup", 25000, true, false},   {"3/4 cup", 18750, true, false}, {"2/3 cup", 16667, true, false}, {"1/2 cup", 12500, true, false},
    {"1/3 cup", 8333, true, false},  {"1/4 cup", 6250, true, false},  {"1 tbsp", 1500, true, true},    {"1/2 tbsp", 750, false, false},
    {"1 tsp", 500, true, true},      {"1/2 tsp", 250, false, true},   {"1/4 tsp", 125, false, true},
};

struct Food {
  const char *name;
  uint16_t cup;            // grams in 250 ml, to the nearest 5; everything smaller follows from it
  const char *note = "";   // how it goes into the cup, a sentence of its own
  uint8_t tspTenths = 0;   // instead of cup: tenths of a gram in 5 ml
};

// Cup weights: Health Canada's Canadian Nutrient File, per 250 ml; the USDA's
// FoodData Central agrees within 2 %. Powders are spooned into the cup. Dipping
// the cup into the bag packs them: Australian charts say 150 g for white flour.
constexpr char SPOONED[] = "Spooned in, not scooped. ", UNCOOKED[] = "Uncooked. ";
inline constexpr Food FLOUR[] = {
    {"White flour", 130, SPOONED}, {"Whole wheat", 125, SPOONED}, {"Rye flour", 110, SPOONED}, {"Cornstarch", 135, SPOONED},
    {"Semolina", 175},             {"Polenta", 170},              {"Breadcrumbs", 115}};
inline constexpr Food SUGAR[] = {{"White sugar", 210}, {"Brown sugar", 235, "Packed. "}, {"Powdered sugar", 125, SPOONED}, {"Honey", 360},
                                 {"Maple syrup", 335}, {"Cocoa", 90, SPOONED},           {"Chocolate chips", 180}};
// Spoon weights from product labels: 0.6 g per 1/8 tsp of soda, 7 g of yeast per 2 1/4 tsp.
inline constexpr Food BAKING[] = {{"Baking powder", 0, "", 45}, {"Baking soda", 0, "", 50}, {"Dry yeast", 0, "", 30}, {"Salt", 0, "Fine salt. ", 60}};
inline constexpr Food DAIRY[] = {{"Butter", 240}, {"Oil", 230},        {"Milk", 260},         {"Cream", 250},
                                 {"Yogurt", 260}, {"Sour cream", 245}, {"Cream cheese", 245}, {"Parmesan", 105, "Grated. "}};
// Rolled oats run from 85 g (US label, USDA) to 111 g (large flakes, Health Canada): 95 is the middle.
inline constexpr Food GRAINS[] = {{"Rolled oats", 95, UNCOOKED}, {"Rice", 195, UNCOOKED},   {"Couscous", 185, UNCOOKED},
                                  {"Bulgur", 150, UNCOOKED},     {"Quinoa", 180, UNCOOKED}, {"Lentils", 205, UNCOOKED}};
inline constexpr Food NUTS[] = {{"Almonds", 150, "Whole. "},   {"Ground almonds", 100, SPOONED}, {"Hazelnuts", 145, "Whole. "},
                                {"Walnuts", 125, "Chopped. "}, {"Raisins", 155},                 {"Peanut butter", 275}};

struct Group {
  const char *name;
  const Food *foods;
  uint8_t count;
};
template <uint8_t N>
constexpr Group group(const char *name, const Food (&foods)[N]) { return {name, foods, N}; }
inline constexpr Group GROUPS[] = {group("Flour & starch", FLOUR), group("Sugar & sweet", SUGAR),    group("Baking & salt", BAKING),
                                   group("Dairy & fats", DAIRY),   group("Grains & pulses", GRAINS), group("Nuts & fruit", NUTS)};

// "130 g", "2.5 g", "0.8 g": whole grams from 5 up, halves from 1 up, tenths below.
inline const char *grams(char (&out)[12], const Food &f, const Measure &m) {
  const uint32_t mg = f.cup != 0 ? (uint32_t)f.cup * m.centiMl / 25 : (uint32_t)f.tspTenths * m.centiMl / 5;
  const uint32_t step = mg >= 5000 ? 1000 : mg >= 1000 ? 500 : 100;
  const uint32_t tenths = (mg + step / 2) / step * step / 100;
  if (tenths % 10 == 0) snprintf(out, sizeof(out), "%u g", (unsigned)(tenths / 10));
  else snprintf(out, sizeof(out), "%u.%u g", (unsigned)(tenths / 10), (unsigned)(tenths % 10));
  return out;
}

// "188 ml", "7.5 ml", "1.25 ml": cups to the whole ml, spoons exactly.
inline const char *millilitres(char (&out)[12], const Measure &m) {
  const unsigned whole = m.centiMl / 100, part = m.centiMl % 100;
  if (whole >= 20) snprintf(out, sizeof(out), "%u ml", (m.centiMl + 50u) / 100);
  else if (part == 0) snprintf(out, sizeof(out), "%u ml", whole);
  else if (part % 10 == 0) snprintf(out, sizeof(out), "%u.%u ml", whole, part / 10);
  else snprintf(out, sizeof(out), "%u.%02u ml", whole, part);
  return out;
}

}  // namespace Units
