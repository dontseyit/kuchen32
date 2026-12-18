// The recipes: what the portal stores and the device shows. No Arduino and no
// LVGL, so test/test_recipes runs it on the host.
//
// A recipe is a text file: its name on the first line, then one ingredient per
// line, the amount and the name split by a tab ("250 g\tflour", "\tSalt").
// The portal page (src/recipes.html) writes it in this form.
#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

namespace Recipes {

constexpr int MAX = 40;             // recipes on the device
constexpr int MAX_LINES = 40;       // ingredients of one
constexpr size_t MAX_BYTES = 4096;  // the text of one
constexpr size_t NAME_BYTES = 81;   // 40 characters of up to 2 bytes in UTF-8, and the 0

// ---- Order: Turkish alphabet, case ignored ---------------------------------------
// a b c ç d e f g ğ h ı i j k l m n o ö p q r s ş t u ü v w x y z. ASCII I counts as i,
// as in English. Digits and punctuation come first, other letters after z.

inline uint32_t nextCodepoint(const char *&s) {
  const uint8_t lead = (uint8_t)*s++;
  int more = lead >= 0xF0 ? 3 : lead >= 0xE0 ? 2 : lead >= 0xC0 ? 1 : 0;
  uint32_t cp = more == 0 ? lead : lead & (0x3F >> more);
  for (; more > 0 && ((uint8_t)*s & 0xC0) == 0x80; --more) cp = cp << 6 | ((uint8_t)*s++ & 0x3F);
  return cp;
}

inline uint32_t sortKey(uint32_t cp) {
  static const uint16_t ALPHABET[] = {'a', 'b', 'c', 0xE7, 'd', 'e', 'f', 'g', 0x11F, 'h', 0x131, 'i', 'j', 'k', 'l', 'm',
                                      'n', 'o', 0xF6, 'p', 'q', 'r', 's', 0x15F, 't', 'u', 0xFC, 'v', 'w', 'x', 'y', 'z'};
  static const uint16_t UPPER[][2] = {{0xC7, 0xE7}, {0x11E, 0x11F}, {0x130, 'i'}, {0xD6, 0xF6}, {0x15E, 0x15F}, {0xDC, 0xFC}};
  if (cp >= 'A' && cp <= 'Z') cp += 'a' - 'A';
  for (const auto &u : UPPER) {
    if (cp == u[0]) cp = u[1];
  }
  for (uint32_t i = 0; i < sizeof(ALPHABET) / sizeof(ALPHABET[0]); ++i) {
    if (cp == ALPHABET[i]) return 0x80 + i;
  }
  return cp < 0x80 ? cp : 0x100 + cp;
}

// < 0, 0 or > 0, like strcmp.
inline int compare(const char *a, const char *b) {
  while (*a != '\0' && *b != '\0') {
    const uint32_t x = sortKey(nextCodepoint(a)), y = sortKey(nextCodepoint(b));
    if (x != y) return x < y ? -1 : 1;
  }
  return (*a != '\0') - (*b != '\0');
}

// ---- The recipes on the device, sorted by name -------------------------------------

struct Entry {
  int id;  // the file is /recipes/<id>.txt
  char name[NAME_BYTES];
};

struct Index {
  Entry entries[MAX];
  int count = 0;

  const Entry *find(int id) const {
    for (int i = 0; i < count; ++i) {
      if (entries[i].id == id) return &entries[i];
    }
    return nullptr;
  }

  void remove(int id) {
    for (int i = 0; i < count; ++i) {
      if (entries[i].id != id) continue;
      memmove(&entries[i], &entries[i + 1], (count - i - 1) * sizeof(Entry));
      --count;
      return;
    }
  }

  // Adds a recipe or renames it. false = no room for another.
  bool put(int id, const char *name) {
    remove(id);
    if (count == MAX) return false;
    int at = 0;
    while (at < count && compare(entries[at].name, name) <= 0) ++at;
    memmove(&entries[at + 1], &entries[at], (count - at) * sizeof(Entry));
    entries[at].id = id;
    snprintf(entries[at].name, sizeof(entries[at].name), "%s", name);
    ++count;
    return true;
  }

  int nextId() const {
    int id = 0;
    for (int i = 0; i < count; ++i) {
      if (entries[i].id > id) id = entries[i].id;
    }
    return id + 1;
  }
};

// ---- The text of one recipe -----------------------------------------------------------

// Why the portal's text cannot be stored, or nullptr when it can.
inline const char *check(const char *text, size_t len) {
  if (len > MAX_BYTES) return "the recipe is too long";
  for (size_t i = 0; i < len; ++i) {
    if ((uint8_t)text[i] < 0x20 && text[i] != '\t' && text[i] != '\n') return "the text has control characters";
  }
  const char *end = text + len;
  const char *line = text;
  const char *eol = (const char *)memchr(line, '\n', end - line);
  const size_t nameLen = (eol != nullptr ? eol : end) - line;
  if (nameLen == 0) return "the recipe has no name";
  if (nameLen >= NAME_BYTES) return "the name is too long";
  if (memchr(line, '\t', nameLen) != nullptr) return "the name has a tab";
  int lines = 0;
  while (eol != nullptr) {
    line = eol + 1;
    eol = (const char *)memchr(line, '\n', end - line);
    const size_t n = (eol != nullptr ? eol : end) - line;
    if (n == 0) continue;
    const char *tab = (const char *)memchr(line, '\t', n);
    if (tab == nullptr || tab == line + n - 1) return "an ingredient has no name";
    if (memchr(tab + 1, '\t', line + n - tab - 1) != nullptr) return "an ingredient has two tabs";
    if (++lines > MAX_LINES) return "the recipe has too many ingredients";
  }
  return lines == 0 ? "the recipe has no ingredients" : nullptr;
}

struct Line {
  const char *amount;  // "" when the line has none
  const char *name;
};

inline char *takeLine(char *&rest) {
  char *line = rest;
  char *end = strchr(rest, '\n');
  if (end != nullptr) *end = '\0';
  rest = end != nullptr ? end + 1 : nullptr;
  return line;
}

// Splits stored text in place: tabs and line ends become 0. *name points to the
// recipe's name. Returns the number of ingredients, at most max.
inline int split(char *text, const char **name, Line *lines, int max) {
  char *rest = text;
  *name = takeLine(rest);
  int n = 0;
  while (rest != nullptr && n < max) {
    char *line = takeLine(rest);
    if (*line == '\0') continue;
    char *tab = strchr(line, '\t');
    if (tab != nullptr) *tab = '\0';
    lines[n++] = tab != nullptr ? Line{line, tab + 1} : Line{"", line};
  }
  return n;
}

}  // namespace Recipes
