# Images for the workshop site

The site is already wired to use these images the moment you drop them into
this folder (`assets/images/`) with these EXACT filenames. Until a file
exists, that spot shows a dashed placeholder — nothing breaks.

Generate these with ChatGPT (DALL-E) using the prompts below, then either:
  (a) save them here yourself with the exact filename, or
  (b) send them to me and I'll drop them in and do a final pass.

Keep every prompt's aspect ratio close to what's listed — that's the shape
each slot expects. "Realistic photo" style throughout, not illustration —
matches the site's real-hardware tone.

---

## 1. hero-hands-on.jpg  (Home page, wide banner ~21:9)
Prompt:
"Realistic photo, top-down angle, of a person's hands wiring an Arduino Uno
on a breadboard with colorful jumper wires, an HC-SR04 ultrasonic sensor and
a small servo motor visible nearby, warm desk lamp lighting, shallow depth
of field, clean workspace, no text or logos in frame, 21:9 wide crop"

## 2. arduino-uno.jpg  (Arduino Basics, square ~1:1, component grid)
Prompt:
"Realistic close-up product photo of an Arduino Uno R3 board on a dark
matte surface, pins and USB port clearly visible, soft studio lighting,
shallow depth of field, centered, square crop, no hands, no background
clutter"

## 2b. arduino-io-labeled.jpg  (Arduino Basics, "What is Arduino" section, ~4:3)
Prompt:
"Realistic photo of an Arduino Uno board photographed top-down on a dark
desk mat, sharp focus, even lighting, pins along both long edges clearly
visible, 4:3 crop, no hands, no text overlays — this will have pin labels
added digitally afterward, so keep the board itself uncluttered"

## 3. hc-sr04.jpg  (Arduino Basics, square ~1:1)
Prompt:
"Realistic close-up product photo of an HC-SR04 ultrasonic distance sensor
module with its two round transducers, on a plain dark background, soft
studio lighting, centered, square crop, no watermark"

## 4. servo-sg90.jpg  (Arduino Basics, square ~1:1)
Prompt:
"Realistic close-up product photo of a small blue SG90 micro servo motor
with its attached white horn and wires, plain dark background, soft studio
lighting, centered, square crop"

## 5. esp32-devkit.jpg  (Arduino Basics, square ~1:1)
Prompt:
"Realistic close-up product photo of an ESP32 DevKitC development board,
top-down, pins visible along both edges, on a dark matte surface, soft
studio lighting, centered, square crop"

## 6. esp32-board-real.jpg  (ESP32 Deep Dive, extra-wide ~21:9)
Prompt:
"Realistic photo of an ESP32 DevKit board photographed top-down and
centered on a dark desk mat, even studio lighting, sharp focus across the
whole board, wide 21:9 crop, no hands, no text overlays"

## 6b. wifi-demo.jpg  (ESP32 Deep Dive, "Wi-Fi & Bluetooth" section, ~16:9)
Prompt:
"Realistic photo of an ESP32 development board connected to a small
antenna module on a desk, next to a laptop screen showing a terminal
window with scrolling Wi-Fi network scan results, dim moody lighting with
a blue glow, shallow depth of field, 16:9 crop, no visible brand names or
logos"

## 7. build1-setup.jpg  (Build: Sensing page, ~16:9)
Prompt:
"Realistic photo of an HC-SR04 ultrasonic sensor mounted on a small stand
directly above a clear plastic bottle partially filled with water, an
Arduino Uno and breadboard with jumper wires visible beside it on a lab
desk, natural daylight, shallow depth of field, no people, no text
overlays, 16:9 crop"

## 8. final-project-hardware.jpg  (Final Project page, ~16:9)
Prompt:
"Realistic photo of an ESP32 board wired on a breadboard together with an
ultrasonic sensor and a small servo motor, sitting on a desk next to an
open laptop showing a dark-themed data chart (laptop screen can be
slightly blurred/out of focus), natural workshop lighting, shallow depth
of field, no visible brand logos, 16:9 crop"

---

## Already real (no AI needed)
`dashboard-screenshot.png` is already in this folder — it's an actual
screenshot of `water_level_dashboard.py` running, not generated art.

## A note on photos with people
If you'd rather use real photos of the actual workshop (students,
president, professor) instead of AI images for some of these — that's
usually the better call once you have them, since AI-generated "students
in a lab" images tend to look obviously synthetic up close. These
prompts are meant to get you a polished site *before* the event; swapping
in real event photos afterward (same filenames) is a nice follow-up.
