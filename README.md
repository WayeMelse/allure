# Allure

A workout app for the **Pebble Time 2** (platform `emery`): walk, run or train
with your heart rate shown live in five colour-coded effort zones.

Français : [README.fr.md](README.fr.md)

## Features

- Three activities: walk, run, workout, with a 3-second countdown shown as
  a ring that empties in the activity colour.
- Live heart rate. The top half of the screen changes colour with your effort
  zone (five zones, as a percentage of your estimated maximum heart rate).
- Duration, steps, distance, pace and speed. Press the down button to switch.
  When a session goal is set on the phone (steps or distance), a bar on the
  matching screen fills toward it and turns green once it is reached.
- Pause or automatic suspension stripes the clock band, so the state is
  visible at a glance.
- Heart-rate graph with a selectable window: 15 min, 30 min, 1 h or the
  whole session (Unlimited, the default). Windows use active time, excluding
  pauses. Before the selected duration is reached, the available session
  history fills the graph. Pale zone colours sit behind the curve, and the
  curve is averaged over 60 columns so long sessions stay readable.
- A chronological history of up to eight heart-rate-zone passages replaces
  the pace graph. Columns share the available width, grow with passage
  duration and use the zone colours. The vertical scale adjusts in 1-minute
  increments; a new passage beyond the eighth removes the oldest column.
- Music screen (optional, Android phones): shows the track playing on the
  phone. On this screen the middle button plays or pauses and a long press
  on Down skips to the next track.
- Automatic suspension (optional): walking and running pause after 15 seconds
  without steps; workouts pause when the wrist is still and the heart rate
  drops, or after a minute back in the blue zone. The session resumes on its
  own when you move again or your heart rate rises.
- Effort check-in at the end of a session (relaxed to exhausting), each
  answer with the colour of its intensity level.
- Session summary: the activity icon in a ring of the intensity colour, four
  tiles (duration, distance or maximum heart rate, average heart rate,
  calories), time spent in each zone, the heart-rate curve of the whole
  session, then effort, intensity and pace details.
- End-of-session timeline with perceived effort, an achievement when earned,
  zone passages, distance and calorie milestones, and start/end times. A
  line in the side bar links the markers, and zone changes are coloured.
  The timeline can be turned off on the phone.
- A Journal holding up to seven saved sessions, with detailed metrics and
  time per zone. Each entry uses the summary layout and adds a ribbon of the
  zones in chronological order. The top of the Journal shows the sessions
  and distance of the last 7 days, with a bar toward the weekly goal. Saving
  when full asks for confirmation before replacing the oldest session.
- Settings on the phone: units (metric or imperial), clock (12-hour with
  optional AM/PM, or 24-hour with or without the leading zero), alerts
  (vibration and sound), sex, age, height and weight, plus an optional
  custom step length for walking and for running.
- The language follows the watch language: English, French, German, Spanish,
  Italian and Portuguese.

## How the numbers are computed

- Maximum heart rate: Tanaka formula (208 - 0.7 x age) for men, Gulati formula
  (206 - 0.88 x age) for women.
- Zones (run and workout): below 60 %, 60-70 %, 70-80 %, 80-90 % and 90 % or
  more of that maximum. Walking uses lower limits (53, 64, 75 and 86 %),
  because a brisk walk stays well below the effort of a run.
- Optional resting heart rate: when enabled and usable, zone thresholds use
  Allure's heart-rate-reserve calibration (Karvonen-based), instead of the
  percentage-of-maximum thresholds above.
- Alerts (optional, set on the phone): vibration and/or a beep at each
  kilometer or mile (walk and run), and when the heart-rate zone changes
  (at least 20 seconds apart). The beep stays silent if the watch is muted.
- Calories: Keytel formula, from average heart rate, weight, age and sex.
- Distance: steps multiplied by a stride length (estimated from your height, or the step length you set
  on the phone).
  There is no GPS, so distance, pace and speed are estimates.

### Zone passages and totals

The first valid heart-rate zone starts a passage immediately. A different
zone must persist for 120 consecutive active seconds to start a new passage.
Shorter excursions are absorbed into the last confirmed zone, including in
its total time. At confirmation, the 120 seconds are reassigned to the new
zone and its start time is backdated to the beginning of that stay.

A pause or missing heart-rate reading cancels a pending change without
splitting the confirmed passage. Pause time and time without a usable
heart-rate reading are not added to zone totals.

This rule applies to the timeline, zone columns and zone totals, not to the
live heart-rate colour or zone alerts. The effort score and continuous
high-zone achievement keep their measurement-based calculations.

## Requirements

- A Pebble Time 2 (heart rate sensor required).
- The Pebble SDK, with the `emery` platform.

## Build and install

```bash
pebble package install @rebble/clay   # settings page (first time only)
pebble build
pebble install --emulator emery       # emulator
pebble install --phone <phone-ip>     # real watch, developer connection on
```

## Settings

Open the app in the Pebble mobile app and tap the gear icon. Values are stored
on your phone and on your watch. Until you save them once, defaults are used
(male, 35 years, 175 cm, 75 kg).

With imperial units, height is entered in feet and inches, weight in pounds
and step length in inches. A custom step length is switched on separately
for walking and for running; a value that is unrealistic for your height is
ignored.

The clock shows 24-hour time by default. Switch on the 12-hour clock to show,
for example, 7:14 instead of 07:14, with an optional small AM or PM under the
time. In 24-hour mode, you can also hide the leading zero of the hour
to show 8:05 instead of 08:05.

In the Graphs section, choose the heart-rate time window. The choice is saved
on the watch and can change during a session without clearing its history.
Recent windows retain a point every 30 active seconds; the Unlimited view
reduces its resolution during long sessions. Graph histories are held in RAM
for the current session, not reloaded from saved Journal entries.

## Status and limitations

- Tested on a Pebble Time 2 and in the emulator.
- Saving requires at least 2 active minutes and a total duration of at most
  18 hours, pauses included. A longer session is not stopped automatically;
  ending it shows a warning and it cannot be saved to the Journal.
- Distance, pace and speed are shown in kilometres or miles, depending on
  the units setting.
- The German, Spanish, Italian and Portuguese texts were written with
  assistance and have not been reviewed by native speakers: corrections are
  welcome.
- Chinese is not supported yet; a Chinese watch falls back to English.

## Licenses

The source code is released under the [MIT License](LICENSE).
The fonts in `resources/fonts/` keep their own licenses (SIL Open Font
License 1.1): see [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md).

Author: WayeM
