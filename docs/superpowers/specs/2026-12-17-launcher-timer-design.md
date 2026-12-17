# Launcher and kitchen timer

Approved on 2026-12-17 from mockups. Wall-mounted in a kitchen, used mid-task with messy hands, always on.

## What it does

- Launcher: large tiles. One app fills the screen, up to four share it. The timer's tile shows the time left.
- Two timers that run independently. `+10 min`, `+5 min`, `+1 min` and `+30 sec` add up from 0:00, to 99:59 at most. Start, Pause and Reset.
- The + buttons are the four quarters of the middle of the screen, labelled in the corners without boxes. A press lights up the whole quarter. They are only there while a timer is stopped. To add time: pause, add, start.
- Reset and Start appear once a time is set.
- One timer is shown large. The button at the top shows the other one's time and switches to it.
- The clock (HH:MM) and the battery are on every screen. Tapping them, or pressing BOOT, leads to the launcher.
- Timers keep counting whatever is on the screen. A reboot or power cut clears them.
- When a timer is over: sound, a flash once a second (3 or more a second can trigger seizures) and the time since it finished, until a touch. The touch sets that timer to 0:00. If both are over, each needs its own touch. BOOT stops the alarm too.
- After a minute without touch the screen dims but stays on. Every two minutes the picture moves by 3 pixels against burn-in.
- While the device is its own access point, the launcher shows which network to join.

## Look

Bauhaus, with form following function: solid shapes on black, corners of 10 px. The triangle starts, the square resets, the round disc is time and drains as it passes.

Colours are the "Retrotronic DX" palette (lospec.com), changed from red, yellow and blue on 2026-12-17: sand `#d1bfb0` for text and the alarm flash, slate `#444760` for the launcher tile and a pressed quarter, steel `#486b7f` for the disc, sage `#7a9c96` for Start, wine `#713f52` for Reset, plum `#392b35` for the empty part of the disc and the other timer's button, red `#bb474f` only in the launcher's dial. Text keeps at least 4.5:1 contrast; the large digits on the disc have 3.2:1. Sand on red has 2.9:1, so red never carries text. The ground is black, which is not in the palette, because black AMOLED pixels are off.

The large numerals are drawn in code from circles and straight strokes (about 8 mm high); text is LVGL's built-in Montserrat.

The panel is about 33 x 40 mm. A quarter is 16 x 13 mm.

## Approaches considered

- **One large timer, the other one small (chosen):** digits stay readable from a distance and both times stay visible.
- **Split screen:** both timers equal, but digits half the size and buttons too small.

The first layout (tabs, a 2 x 2 grid of boxed + buttons, Reset and Start always there) worked well but looked packed. Alternatives shown on 2026-12-17:

- **Corners as buttons (chosen):** the calmest, with the largest touch areas. Nothing outlines the buttons, and touching the digits adds time.
- **One row of four buttons, text tabs:** airy, but the buttons are only 7 mm wide.
- **The same grid with more space:** the least different.

## Not in this version

Custom alarm sounds, timers that survive a reboot, names for timers, the launcher grid for more apps.
