# Going to sleep

Approved on 2026-12-17. On battery the device gets quieter in steps, down to fully off, and a button brings it back.

## Stages

| Stage | After | What happens | What ends it |
| --- | --- | --- | --- |
| Awake | | full brightness | |
| Dimmed | 1 min without touch | lower brightness | touch, button |
| Idle clock | 2 min (`clock_min`) | dimmed clock or running timers, WiFi off, the chip naps until the picture changes | touch, button, alarm |
| Screen off | 10 min (`off_min`), a timer is running | panel off, the chip naps until the timer is over | button, alarm |
| Off | 10 min (`off_min`), no timer is running | the power chip cuts all power except the RTC's, about 40 uA | PWR, USB |

- On USB power it stops at the idle clock and keeps WiFi on. Unplugging USB starts the ten minutes. USB counts as plugged in whenever the power chip sees good USB voltage (changed on 2026-12-21: before, it could miss USB while charging and switch off).
- While somebody has the portal open, or a phone is on the device's access point, it stops at the idle clock and keeps WiFi on, so setup and updates are never cut off.
- Switching off clears a paused timer. A running timer is never switched off.
- The touch or press that wakes the idle clock does nothing else.
- Both times are settings in the portal.

## Idle clock

Changed on 2026-12-18: a running timer matters more than the time of day.

- **No timer running:** hours over minutes in the timer's numerals at 1.5 times their size, sand and sage on black.
- **Timers running:** each running timer's name with a red dot, over its time left in the timer's numerals, counting by the second. The clock stands small below. The chip naps between the seconds.

Everything stays centred and in place (changed on 2026-12-18; it used to move a little against burn-in).

## Approaches considered

- **Light sleep, then power off (chosen).**
- **Deep sleep of the ESP32-C6:** 7 uA for the chip, but no button and no touch is on a pin that can end it (GPIO 0 to 7), and the rest of the board stays powered. Switching off saves more and has a button.
- **Power off with a timer running:** nothing can turn the board on at a set time, because the RTC's alarm output is not connected.
- **Other idle clocks:** a dial (least light, a wedge for the timer) and small digits.

## To measure on the board

Start-up time (the log says `started in ... ms`), the drain per hour in the idle clock and with the screen off, and how exact a timer is that runs through many naps.
