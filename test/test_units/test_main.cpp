// Host tests for the Units tables: pio test -e native
// Compares every ingredient with an official table, so a typo cannot slip in.
#include <string.h>
#include <unity.h>

#include "Units.h"

void setUp() {}
void tearDown() {}

// Grams per 250 ml from Health Canada's Canadian Nutrient File (2015), which
// measures in metric cups. Where it has no entry for the food: USDA FoodData
// Central, grams per US cup x 250 / 236.588.
static const struct { const char *name; float grams; } OFFICIAL[] = {
    {"White flour", 132.1f}, {"Whole wheat", 126.8f}, {"Rye flour", 107.8f}, {"Cornstarch", 135.2f}, {"Semolina", 176.5f},
    {"Polenta", 168.0f}, {"Breadcrumbs", 114.1f},
    {"White sugar", 211.3f}, {"Brown sugar", 232.6f}, {"Powdered sugar", 126.8f}, {"Honey", 358.0f}, {"Maple syrup", 332.9f},
    {"Cocoa", 90.9f}, {"Chocolate chips", 179.6f},
    {"Butter", 239.9f}, {"Oil", 229.3f}, {"Milk", 257.8f}, {"Cream", 251.5f}, {"Yogurt", 260.2f}, {"Sour cream", 243.0f},
    {"Cream cheese", 245.1f}, {"Parmesan", 105.7f},
    {"Rice", 195.5f}, {"Couscous", 182.8f}, {"Bulgur", 147.9f}, {"Quinoa", 179.6f}, {"Lentils", 202.9f},
    {"Almonds", 150.0f}, {"Ground almonds", 100.4f}, {"Hazelnuts", 142.6f}, {"Walnuts", 123.6f}, {"Raisins", 153.2f},
    {"Peanut butter", 272.6f},
};

static const Units::Food &food(const char *name) {
  for (const Units::Group &g : Units::GROUPS) {
    for (int i = 0; i < g.count; ++i) {
      if (strcmp(g.foods[i].name, name) == 0) return g.foods[i];
    }
  }
  TEST_FAIL_MESSAGE(name);
  return Units::GROUPS[0].foods[0];
}

static const char *weight(const char *name, const char *measure) {
  static char text[12];
  for (const Units::Measure &m : Units::MEASURES) {
    if (strcmp(m.name, measure) == 0) return Units::grams(text, food(name), m);
  }
  TEST_FAIL_MESSAGE(measure);
  return "";
}

static void test_cup_weights_match_the_official_table() {
  int cups = 0;
  for (const Units::Group &g : Units::GROUPS) {
    for (int i = 0; i < g.count; ++i) cups += g.foods[i].cup > 0;
  }
  // Rolled oats are the one food without a single official weight.
  TEST_ASSERT_EQUAL_INT((int)(sizeof(OFFICIAL) / sizeof(OFFICIAL[0])) + 1, cups);
  for (const auto &o : OFFICIAL) TEST_ASSERT_FLOAT_WITHIN_MESSAGE(2.6f, o.grams, (float)food(o.name).cup, o.name);
  // 85 g (US label, USDA) to 111 g (large flakes, Health Canada).
  TEST_ASSERT_FLOAT_WITHIN(13.0f, 98.0f, (float)food("Rolled oats").cup);
}

static void test_smaller_measures_follow_from_the_cup() {
  TEST_ASSERT_EQUAL_STRING("360 g", weight("Honey", "1 cup"));
  TEST_ASSERT_EQUAL_STRING("270 g", weight("Honey", "3/4 cup"));
  TEST_ASSERT_EQUAL_STRING("240 g", weight("Honey", "2/3 cup"));
  TEST_ASSERT_EQUAL_STRING("180 g", weight("Honey", "1/2 cup"));
  TEST_ASSERT_EQUAL_STRING("120 g", weight("Honey", "1/3 cup"));
  TEST_ASSERT_EQUAL_STRING("90 g", weight("Honey", "1/4 cup"));
  TEST_ASSERT_EQUAL_STRING("22 g", weight("Honey", "1 tbsp"));
  TEST_ASSERT_EQUAL_STRING("8 g", weight("White flour", "1 tbsp"));
  TEST_ASSERT_EQUAL_STRING("2.5 g", weight("White flour", "1 tsp"));
}

static void test_what_is_measured_by_the_spoon() {
  TEST_ASSERT_EQUAL_STRING("18 g", weight("Salt", "1 tbsp"));
  TEST_ASSERT_EQUAL_STRING("6 g", weight("Salt", "1 tsp"));
  TEST_ASSERT_EQUAL_STRING("1.5 g", weight("Salt", "1/4 tsp"));
  TEST_ASSERT_EQUAL_STRING("3 g", weight("Dry yeast", "1 tsp"));  // a 7 g packet is 2 1/4 tsp
  TEST_ASSERT_EQUAL_STRING("0.8 g", weight("Dry yeast", "1/4 tsp"));
}

static void test_volumes() {
  static const char *const ML[] = {"250 ml", "188 ml", "167 ml", "125 ml", "83 ml", "63 ml", "15 ml", "7.5 ml", "5 ml", "2.5 ml", "1.25 ml"};
  TEST_ASSERT_EQUAL_INT(sizeof(ML) / sizeof(ML[0]), sizeof(Units::MEASURES) / sizeof(Units::MEASURES[0]));
  char text[12];
  for (size_t i = 0; i < sizeof(ML) / sizeof(ML[0]); ++i) TEST_ASSERT_EQUAL_STRING(ML[i], Units::millilitres(text, Units::MEASURES[i]));
}

int main(int, char **) {
  UNITY_BEGIN();
  RUN_TEST(test_cup_weights_match_the_official_table);
  RUN_TEST(test_smaller_measures_follow_from_the_cup);
  RUN_TEST(test_what_is_measured_by_the_spoon);
  RUN_TEST(test_volumes);
  return UNITY_END();
}
