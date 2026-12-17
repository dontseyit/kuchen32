# Units

Approved on 2026-12-17 from mockups. A reference to look up while cooking, not a calculator.

## What it does

- Three levels at most: category, ingredient, values. "Cups & spoons" leads straight to the volumes in ml.
- 38 ingredients in six categories. Each lists what its usual measures weigh: from 1 cup to 1 tsp, or from 1 tbsp to 1/4 tsp for what is only measured by the spoon.
- Lists scroll. A row is cut off at the bottom to show it. Going back finds the list where it was left.
- The title leads one level up, the clock and the battery to the launcher. BOOT goes up one level at a time.
- Metric first: 1 cup = 250 ml, 1 tbsp = 15 ml, 1 tsp = 5 ml, all level. Ounces, pounds and Fahrenheit may follow.

## Where the numbers come from

Cup weights are rounded to 5 g, and every smaller measure is derived from that number, so half a cup is always half of what the cup says.

| Source | Used for |
| --- | --- |
| Health Canada, Canadian Nutrient File 2015 (weights per 250 ml) | the cup weights; `test/test_units` compares every value with it |
| USDA FoodData Central, SR Legacy (per US cup) | second source, within 2 % except for rolled oats. Health Canada took many of its values from the USDA, so the two are not independent |
| King Arthur Baking, ingredient weight chart (per US cup) | independent: within 10 %, except cornstarch (13 % lighter) |
| Australian Women's Weekly (per 250 ml cup) | independent: most within 8 %; powders, ground almonds and raisins 11 to 28 % heavier, breadcrumbs 13 % and Parmesan 24 % lighter |
| Product labels | soda and baking powder (0.6 g per 1/8 tsp), yeast (7 g per 2 1/4 tsp), cornstarch (8 g per tbsp) |

Decisions:

- **Powders are spooned into the cup.** A cup dipped into the bag holds more, up to 150 g of white flour instead of 130 g. The page of each powder says how it was measured.
- **Rolled oats: 95 g.** The sources run from 85 g (US label) to 111 g (large flakes).
- **Baking powder 4.5 g, soda 5 g, yeast 3 g per tsp.** For yeast the label wins over the USDA's 4 g.

## Approaches considered

- **Ingredient first (chosen):** short lists, large text, all measures of one ingredient at once.
- **Measure first:** one tap less, but a list about 8 screens long with smaller text.
