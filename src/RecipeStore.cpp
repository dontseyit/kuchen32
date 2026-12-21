// The recipes on the flash, and the portal's Recipes page with its API (src/recipes.html).
// One file per recipe, /recipes/<id>.txt on the FAT partition, in the form of src/Recipes.h.
// The HTTP handlers run on the async_tcp task: they check a change and hand it over,
// tick() writes it on the loop task and updates Screens::recipes.
#include <EspBase.h>
#include <FFat.h>

#include <mutex>

#include "Recipes.h"
#include "Screens.h"

using namespace espbase;

// src/recipes.html, built in by board_build.embed_txtfiles, with a 0 at the end.
extern const uint8_t RECIPES_HTML[] asm("_binary_src_recipes_html_start");
extern const uint8_t RECIPES_HTML_END[] asm("_binary_src_recipes_html_end");

// When the page last asked for something; it asks every 20 s while it is in view.
// main.cpp keeps WiFi on meanwhile, also on battery.
volatile uint32_t recipesPageSeenAt = 0;

namespace {

// NVS, 1 once the partition has mounted. Only a board without it is formatted.
constexpr const char *FFAT_OK = "ffat_ok";
constexpr const char *NO_STORAGE = "the recipe storage does not mount, see the Device tab";

String pathOf(int id) { return String("/recipes/") + id + ".txt"; }

void reply(AsyncWebServerRequest *r, int code, const char *error) {
  JsonDocument doc;
  doc["error"] = error;
  String body;
  serializeJson(doc, body);
  r->send(code, "application/json", body);
}

int idOf(AsyncWebServerRequest *r) {
  const AsyncWebParameter *p = r->getParam("id");
  return p != nullptr ? p->value().toInt() : 0;
}

// Fills name with the first line of text, cut to fit.
void nameOf(const char *text, char (&name)[Recipes::NAME_BYTES]) {
  const size_t n = strcspn(text, "\n");
  snprintf(name, sizeof(name), "%.*s", (int)n, text);
}

// For Screens: the stored text of a recipe, on the loop task.
bool load(int id, char *buf, size_t size) {
  File f = FFat.open(pathOf(id));
  if (!f) return false;
  const size_t n = f.read((uint8_t *)buf, size - 1);
  buf[n] = '\0';
  return n > 0;
}

// For the page: the stored text of a recipe, "" when it cannot be read. The caller
// holds the store's lock, so no write is under way.
String textOf(int id) {
  String text;
  File f = FFat.open(pathOf(id));
  char chunk[257];
  while (f && text.length() < Recipes::MAX_BYTES) {
    const size_t n = f.read((uint8_t *)chunk, min(sizeof(chunk) - 1, Recipes::MAX_BYTES - text.length()));
    if (n == 0) break;
    chunk[n] = '\0';
    if (!text.concat(chunk)) return String();  // no memory: nothing is better than a part
  }
  return text;
}

}  // namespace

class RecipeStore : public App {
 public:
  RecipeStore() : App({.id = "recipe_store", .name = "Recipes on the flash", .tickHz = 10, .flags = AppHidden}) {}

  void begin(EspBase &base) override {
    base.status().add("recipes", "Recipe storage");
    const char *problem = mount(base.config());
    _mounted = problem == nullptr;
    base.status().set("recipes", _mounted ? "ready" : problem);
    if (_mounted) {
      scan();
      Screens::loadRecipe = load;
    } else {
      LOG_E("recipes: the ffat partition %s", problem);
    }
    routes(base.web());  // without the storage they answer with NO_STORAGE
  }

  void tick(uint32_t) override {
    Change change;
    {
      std::lock_guard<std::mutex> hold(_lock);
      if (!_pending.waiting) return;
      change = _pending;
    }
    apply(change);
    // Free for the next change only now: until the index has this one, a new
    // recipe could get the same id, or pass the check for a full device.
    std::lock_guard<std::mutex> hold(_lock);
    _pending = Change();
  }

 private:
  // A new board is formatted, which takes a few seconds once. A partition that has
  // mounted before and now does not is left alone: formatting would erase every recipe.
  // Returns nullptr, or what is wrong.
  static const char *mount(ConfigStore &config) {
    const bool known = config.getInt(FFAT_OK, 0) != 0;
    bool ok = FFat.begin(false);
    if (!ok && !known) {
      LOG_W("recipes: no file system on the ffat partition yet, formatting it");
      ok = FFat.begin(true);
    }
    if (ok && !known) config.setInt(FFAT_OK, 1);
    if (ok) return nullptr;
    return known ? "does not mount; not formatted, the recipes may still be on it" : "does not mount and cannot be formatted";
  }

  struct Change {
    int id = 0;
    bool remove = false;
    String text;
    bool waiting = false;
  };

  void scan() {
    File dir = FFat.open("/recipes");
    if (!dir || !dir.isDirectory()) {
      FFat.mkdir("/recipes");
      LOG_I("recipes: none yet");
      return;
    }
    for (File f = dir.openNextFile(); f; f = dir.openNextFile()) {
      const int id = atoi(f.name());
      char name[Recipes::NAME_BYTES];
      name[f.readBytesUntil('\n', name, sizeof(name) - 1)] = '\0';
      if (id <= 0 || name[0] == '\0') continue;
      if (!Screens::recipes.put(id, name)) LOG_W("recipes: more than %d, %s left out", Recipes::MAX, f.name());
    }
    LOG_I("recipes: %d on the flash", Screens::recipes.count);
  }

  void apply(const Change &c) {
    const String path = pathOf(c.id);
    // Held over the flash write too: the same file can be open twice (FATFS_FS_LOCK
    // is 0), and a handler that reads it meanwhile would send half of it.
    std::lock_guard<std::mutex> hold(_lock);
    if (c.remove) {
      if (!FFat.remove(path) && FFat.exists(path)) {
        LOG_E("recipes: could not delete %s", path.c_str());
        return;  // still on the flash, so it stays in the list
      }
      Screens::recipes.remove(c.id);
    } else {
      // ponytail: written in place; a power cut in these milliseconds loses this one recipe.
      File f = FFat.open(path, FILE_WRITE);
      if (!f || f.print(c.text) != c.text.length()) {
        LOG_E("recipes: could not write %s", path.c_str());
        return;
      }
      f.close();
      char name[Recipes::NAME_BYTES];
      nameOf(c.text.c_str(), name);
      Screens::recipes.put(c.id, name);  // the handler made sure there is room
    }
    LOG_I("recipes: %s %d", c.remove ? "deleted" : "saved", c.id);
    Screens::recipesChanged(c.id);
  }

  // Everything below /api/ and /app/ is behind the console's login and origin check.
  void routes(AsyncWebServer &web) {
    web.on("/app/", HTTP_GET, [](AsyncWebServerRequest *r) {
      r->send(200, "text/html; charset=utf-8", RECIPES_HTML, RECIPES_HTML_END - RECIPES_HTML - 1);
    });

    // The list, or with ?id= the stored text of one.
    web.on("/api/recipes", HTTP_GET, [this](AsyncWebServerRequest *r) {
      recipesPageSeenAt = millis();
      if (!_mounted) return reply(r, 500, NO_STORAGE);
      const int id = idOf(r);
      JsonDocument doc;
      String text;
      {
        std::lock_guard<std::mutex> hold(_lock);
        if (id != 0) {
          if (Screens::recipes.find(id) == nullptr) return reply(r, 404, "there is no such recipe");
          // Read here and sent from memory: a file streamed after this handler
          // returns could be rewritten or deleted by tick() half way.
          text = textOf(id);
        } else {
          JsonArray list = doc["recipes"].to<JsonArray>();
          for (int i = 0; i < Screens::recipes.count; ++i) {
            JsonObject o = list.add<JsonObject>();
            o["id"] = Screens::recipes.entries[i].id;
            o["name"] = Screens::recipes.entries[i].name;
          }
        }
      }
      if (id != 0) {
        if (text.isEmpty()) return reply(r, 500, "the recipe could not be read");
        return r->send(200, "text/plain; charset=utf-8", text);
      }
      doc["max"] = Recipes::MAX;
      String body;
      serializeJson(doc, body);
      r->send(200, "application/json", body);
    });

    // {"id": 0 for a new one, "text": "..."} -> {"id": n}. Written a moment later.
    web.on("/api/recipes", HTTP_POST, [this](AsyncWebServerRequest *r, JsonVariant &json) {
      recipesPageSeenAt = millis();
      const char *text = json["text"] | "";
      const int id = json["id"] | 0;
      if (!_mounted) return reply(r, 500, NO_STORAGE);
      if (const char *why = Recipes::check(text, strlen(text))) return reply(r, 400, why);
      std::lock_guard<std::mutex> hold(_lock);
      if (_pending.waiting) return reply(r, 503, "busy");
      if (id != 0 && Screens::recipes.find(id) == nullptr) return reply(r, 404, "there is no such recipe");
      if (id == 0 && Screens::recipes.count >= Recipes::MAX) return reply(r, 409, "kuchen32 is full");
      _pending = {id != 0 ? id : Screens::recipes.nextId(), false, String(text), true};
      r->send(200, "application/json", String("{\"id\":") + _pending.id + "}");
    }).setMaxContentLength(2 * Recipes::MAX_BYTES);  // room for JSON escapes

    web.on("/api/recipes", HTTP_DELETE, [this](AsyncWebServerRequest *r) {
      recipesPageSeenAt = millis();
      if (!_mounted) return reply(r, 500, NO_STORAGE);
      const int id = idOf(r);
      std::lock_guard<std::mutex> hold(_lock);
      if (_pending.waiting) return reply(r, 503, "busy");
      if (Screens::recipes.find(id) == nullptr) return reply(r, 404, "there is no such recipe");
      _pending = {id, true, String(), true};
      r->send(200, "application/json", "{}");
    });
  }

  bool _mounted = false;  // set in begin(), before the routes exist
  std::mutex _lock;  // guards _pending, and Screens::recipes and the files against the handlers' reads
  Change _pending;   // one change at a time, until tick() has applied it; another one meanwhile gets 503
};
REGISTER_APP(RecipeStore);
