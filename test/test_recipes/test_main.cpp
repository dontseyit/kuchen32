// Host tests for the recipes' text and order (src/Recipes.h): pio test -e native
#include <string.h>
#include <unity.h>

#include <string>

#include "Recipes.h"

void setUp() {}
void tearDown() {}

static void test_names_sort_in_turkish_order() {
  // Shuffled on purpose; I and İ both count as i, ı comes before it.
  const char *names[] = {"Zeytinyağlı fasulye", "Şakşuka", "çorba", "Ispanak", "Banana bread", "ıhlamur",
                         "İçli köfte", "Sütlaç", "Cacık", "Ölçü", "Omlet", "ürün", "Un helvası", "2 eggs"};
  const char *expected[] = {"2 eggs", "Banana bread", "Cacık", "çorba", "ıhlamur", "İçli köfte", "Ispanak",
                            "Omlet", "Ölçü", "Sütlaç", "Şakşuka", "Un helvası", "ürün", "Zeytinyağlı fasulye"};
  Recipes::Index index;
  int id = 0;
  for (const char *name : names) TEST_ASSERT_TRUE(index.put(++id, name));
  TEST_ASSERT_EQUAL_INT(14, index.count);
  for (int i = 0; i < index.count; ++i) TEST_ASSERT_EQUAL_STRING(expected[i], index.entries[i].name);
  TEST_ASSERT_TRUE(Recipes::compare("pilav", "Pilav") == 0);
  TEST_ASSERT_TRUE(Recipes::compare("Pide", "Pidesi") < 0);
}

static void test_index_renames_removes_and_fills_up() {
  Recipes::Index index;
  TEST_ASSERT_EQUAL_INT(1, index.nextId());
  index.put(1, "Pancakes");
  index.put(7, "Banana bread");
  TEST_ASSERT_EQUAL_INT(8, index.nextId());
  index.put(7, "Waffles");  // renamed: moves to its new place
  TEST_ASSERT_EQUAL_INT(2, index.count);
  TEST_ASSERT_EQUAL_STRING("Pancakes", index.entries[0].name);
  TEST_ASSERT_EQUAL_STRING("Waffles", index.find(7)->name);
  index.remove(1);
  TEST_ASSERT_NULL(index.find(1));
  TEST_ASSERT_EQUAL_INT(1, index.count);

  for (int i = 100; index.count < Recipes::MAX; ++i) TEST_ASSERT_TRUE(index.put(i, "Soup"));
  TEST_ASSERT_FALSE(index.put(500, "One more"));
  TEST_ASSERT_TRUE(index.put(7, "Waffles again"));  // a rename still fits
  TEST_ASSERT_EQUAL_INT(Recipes::MAX, index.count);
}

static const char *check(const std::string &text) { return Recipes::check(text.data(), text.size()); }

static void test_check_takes_only_what_the_page_writes() {
  TEST_ASSERT_NULL(check("Mercimek çorbası\n1 su bardağı\tkırmızı mercimek\n\tPul biber"));
  TEST_ASSERT_NULL(check("Toast\n2\tslices of bread\n"));  // a line end at the end
  TEST_ASSERT_EQUAL_STRING("the recipe has no name", check("\n1\tegg"));
  TEST_ASSERT_EQUAL_STRING("the recipe has no ingredients", check("Toast"));
  TEST_ASSERT_EQUAL_STRING("the recipe has no ingredients", check("Toast\n\n"));
  TEST_ASSERT_EQUAL_STRING("an ingredient has no name", check("Toast\n2 slices of bread"));
  TEST_ASSERT_EQUAL_STRING("an ingredient has no name", check("Toast\n2\t"));
  TEST_ASSERT_EQUAL_STRING("an ingredient has two tabs", check("Toast\n2\tslices\tbread"));
  TEST_ASSERT_EQUAL_STRING("the text has control characters", check("Toast\r\n2\tslices"));
  TEST_ASSERT_EQUAL_STRING("the text has control characters", check(std::string("Toast\n2\tsl\0ices", 15)));
  TEST_ASSERT_EQUAL_STRING("the name has a tab", check("To\tast\n2\tslices"));
  TEST_ASSERT_EQUAL_STRING("the name is too long", check(std::string(81, 'x') + "\n1\tegg"));
  TEST_ASSERT_NULL(check(std::string(80, 'x') + "\n1\tegg"));

  std::string forty = "Big\n", more;
  for (int i = 0; i < Recipes::MAX_LINES; ++i) forty += "1\tegg\n";
  TEST_ASSERT_NULL(check(forty));
  TEST_ASSERT_EQUAL_STRING("the recipe has too many ingredients", check(forty + "1\tegg"));
  TEST_ASSERT_EQUAL_STRING("the recipe is too long", check("Long\n\t" + std::string(Recipes::MAX_BYTES, 'x')));
}

static void test_split_finds_name_amounts_and_names() {
  char text[] = "Mercimek çorbası\n1 su bardağı\tkırmızı mercimek\n\n\tPul biber\nYarım\tlimonun suyu\n";
  const char *name;
  Recipes::Line lines[Recipes::MAX_LINES];
  TEST_ASSERT_EQUAL_INT(3, Recipes::split(text, &name, lines, Recipes::MAX_LINES));
  TEST_ASSERT_EQUAL_STRING("Mercimek çorbası", name);
  TEST_ASSERT_EQUAL_STRING("1 su bardağı", lines[0].amount);
  TEST_ASSERT_EQUAL_STRING("kırmızı mercimek", lines[0].name);
  TEST_ASSERT_EQUAL_STRING("", lines[1].amount);
  TEST_ASSERT_EQUAL_STRING("Pul biber", lines[1].name);
  TEST_ASSERT_EQUAL_STRING("limonun suyu", lines[2].name);

  char two[] = "Toast\n1\tbread\n2\tbutter\n3\tjam";
  TEST_ASSERT_EQUAL_INT(2, Recipes::split(two, &name, lines, 2));  // no more than asked for
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_names_sort_in_turkish_order);
  RUN_TEST(test_index_renames_removes_and_fills_up);
  RUN_TEST(test_check_takes_only_what_the_page_writes);
  RUN_TEST(test_split_finds_name_amounts_and_names);
  return UNITY_END();
}
