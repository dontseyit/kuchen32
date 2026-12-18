// Checks the parser of the portal's Recipes page (src/recipes.html): node test/recipes_page.js
// Runs the page's own <script id="parser">, so it tests what ships.
const assert = require('assert');
const fs = require('fs');
const path = require('path');

const html = fs.readFileSync(path.join(__dirname, '../src/recipes.html'), 'utf8');
const code = html.match(/<script id="parser">([\s\S]*?)<\/script>/)[1];
const {parse, stored, editable, clean} = new Function(code + '\nreturn {parse, stored, editable, clean};')();

const cases = [
  ['• 1 su bardağı kırmızı mercimek', '1 su bardağı', 'kırmızı mercimek'],
  ['1½ cups plain flour', '1 1/2 cups', 'plain flour'],
  ['150g light brown sugar', '150 g', 'light brown sugar'],
  ['A pinch of salt', 'A pinch', 'salt'],
  ['An onion', '', 'An onion'],
  ['Yarım limonun suyu', 'Yarım', 'limonun suyu'],
  ['2 large eggs', '2', 'large eggs'],
  ['1 limon', '1', 'limon'],
  ['1. 250 g flour', '250 g', 'flour'],
  ['1.5 kg potatoes', '1.5 kg', 'potatoes'],
  ['1,5 su bardağı süt', '1,5 su bardağı', 'süt'],
  ['2-3 yemek kaşığı zeytinyağı', '2-3 yemek kaşığı', 'zeytinyağı'],
  ['2 silme yemek kaşığı un', '2 silme yemek kaşığı', 'un'],
  ['İki yumurta', 'İki', 'yumurta'],
  ['3 l milk', '3 l', 'milk'],
  ['2 tbsp. olive oil', '2 tbsp', 'olive oil'],
  ['1 cup of milk', '1 cup', 'milk'],
  ['Crème fraîche – 2 tbsp', '', 'Creme fraiche - 2 tbsp'],
  ['- Salt and pepper', '', 'Salt and pepper'],
  // An amount alone stays whole.
  ['250', '', '250'],
  ['1/2', '', '1/2'],
  ['2-3', '', '2-3'],
  ['250 g', '', '250 g'],
  ['2 cups', '', '2 cups'],
  ['A pinch', '', 'A pinch'],
];
for (const [line, amount, name] of cases) assert.deepStrictEqual(parse(line), [{amount, name}], line);

// Headings, empty lines and bullets go; tabs and odd spaces become one space.
assert.deepStrictEqual(parse('Malzemeler\n\n  Ingredients:  \n*\t3\u00a0eggs'), [{amount: '3', name: 'eggs'}]);
// Only ASCII and the Turkish letters reach the device.
assert.strictEqual(clean('Çiğ köfte, “acılı” ½ ×2 ★'), 'Çiğ köfte, "acılı" 1/2 x2');

// Stored and edited again, a recipe reads the same.
const text = 'Ingredients\n3 ripe bananas\n1½ cups plain flour\nA pinch of salt\n2 silme yemek kaşığı un\nTuz, karabiber';
const rows = parse(text);
const saved = stored('Banana bread', rows);
assert.strictEqual(saved.split('\n')[1], '3\tripe bananas');
const back = editable(saved);
assert.strictEqual(back.name, 'Banana bread');
assert.deepStrictEqual(parse(back.text), rows);

console.log('recipes page parser: ' + cases.length + ' lines and the round trip are fine');
