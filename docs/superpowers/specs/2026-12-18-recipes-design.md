# Recipes

Approved on 2026-12-18 from mockups. Ingredient lists to check while cooking, not full recipes: no instructions, no ticking off, no scaling.

## What it does

- **Portal page** at `/app/` (the console's tab bar links it as "Recipes"). Paste an ingredient list, give it a name, save. A copy of the device screen beside the text box shows, while you type, how kuchen32 will show it. Saved recipes are listed below with Edit and Delete.
- **On the device:** a Recipes tile on the launcher, a list of names (Turkish A to Z), and one recipe as a card of rows: the ingredient on the left, the amount in grey on the right, as in Units. Read-only. The chevron and BOOT go back to the list, then to the launcher.
- English and Turkish. The device fonts (Inter body, details, title) have ASCII and the 12 Turkish letters ç ğ ı İ ö ş ü and their capitals. The page turns everything else into ASCII before saving: ½ to 1/2, typographic quotes and dashes to plain ones, é to e.
- Limits: 40 recipes, 40 ingredients each, a name of 40 characters, 4096 bytes per recipe.

## The format the page understands

One ingredient per line, the amount first: `250 g flour`, `2 su bardağı un`, `1½ cups milk`, `A pinch of salt`, `2-3 yemek kaşığı zeytinyağı`. The page splits off a number, a range or a word (yarım, bir, iki, half, a/an before a unit) and a unit from its list (English and Turkish, `y.k.` style abbreviations too). A line it cannot split stays whole, as the name. Bullets, numbering, empty lines and the headings "Ingredients" and "Malzemeler" are dropped. `node test/recipes_page.js` checks the rules.

## Storage

One file per recipe on the FAT partition, `/recipes/<id>.txt`: the name on the first line, then `amount<TAB>name` per line (`src/Recipes.h`).

| Route | Does |
| --- | --- |
| `GET /api/recipes` | `{"recipes":[{"id","name"}], "max":40}`, sorted |
| `GET /api/recipes?id=n` | the stored text |
| `POST /api/recipes` | `{"id": 0 for a new one, "text"}` → `{"id"}`; checked at once, written by the loop task a moment later |
| `DELETE /api/recipes?id=n` | deletes it |

Behind the console login like every route under `/api/` and `/app/`. One change waits at a time; another one meanwhile gets 503 and the page says to try again. The page asks for the list every 20 s while it is in view, and the device keeps WiFi on for 30 s after each request, so a phone on the page keeps a battery-powered kuchen32 reachable.

## Decisions

- **One file per recipe** (chosen over one file for all): small requests, and the device only ever reads the recipe that is open. The device sorts the names itself, in Turkish alphabetical order.
- **Launcher:** Timer keeps its large tile; Units and Recipes are two square tiles below it (chosen over three stacked tiles, which shrank every tile and icon).
- **Recipe rows:** name left, amount right (chosen over amount first as written): names line up in one column and it matches Units.
- **The Units screen (`units.xml`) shows the recipes too:** same bar, title and list. A screen of its own when the two need to differ.
- **Rows of their own** (`link_row`, `ingredient_row`), not `info_row`: each `info_row` owns a string subject with two 256-byte buffers, and a list of 40 overflowed LVGL's pool in the host test.
- **Written in place:** a power cut during the few milliseconds of a write loses that recipe. The device does not sleep while the page is open, which is when writes happen.
- Same name twice is refused by the page; rename one or edit the other.
