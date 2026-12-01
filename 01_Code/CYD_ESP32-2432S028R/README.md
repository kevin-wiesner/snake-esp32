# Firmware für das Fertigboard ESP32-2432S028R

Fassung von `../Final_ESP32/` für das Board ESP32-2432S028R („Cheap Yellow Display“), November 2026. Spiellogik, Menü und der Aufbau in vier Klassen sind unverändert; geändert ist nur, was das Board anders macht.

## Bauen und Flashen

- **Arduino IDE:** `SnakeESP32_CYD.ino` öffnen, Board „ESP32 Dev Module“, Boardpaket 2.0.17 oder 3.x; `../User_Setup.h` in den TFT_eSPI-Bibliotheksordner kopieren. Bibliotheken: TFT_eSPI 2.5.x, XPT2046_Touchscreen 1.4.
- **PlatformIO:** `pio run -e cyd` (Board mit nur Micro-USB) bzw. `pio run -e cyd2usb` (Board mit Micro-USB und USB-C, Display-Controller ST7789, Farben sonst invertiert). Die Display-Pins stehen in `platformio.ini`, eine Bibliotheksdatei ist nicht nötig.
- **Hochladen:** BOOT-Taste gedrückt halten, bis esptool verbunden ist. Der automatische Reset in den Download-Modus funktioniert bei diesem Board nicht (geprüft mit esptool 5.6 und mehreren Reset-Sequenzen); die USB-C-Buchse der 2-USB-Variante braucht ein USB-A-auf-C-Kabel.

## Bedienung

Startbild → Tippen startet das Spiel. Lenken: Tippen ins obere oder untere Drittel (hoch/runter) bzw. in die linke oder rechte Hälfte. BOOT-Taste = Pause und Menü. Im Menü: Einträge links antippen, rechts die Schieber ziehen oder zum Umschalten tippen, „Resume“ tippen. Game Over: Tippen = neues Spiel. Lautsprecher (4–8 Ω) an die Buchse „SPEAK“.

## Änderungen gegenüber `Final_ESP32`

| Datei | Änderung | Grund |
|---|---|---|
| `SnakeESP32_CYD.ino` | Richtungstaster entfernt, nur BOOT bleibt · Buzzer-Pin 4 → 26 · SD-Initialisierung entfernt · Startbild mit Bestwert · RGB-LED (4/16/17): grün beim Apfel, rot bei Game Over · Touch-Abfrage auch während der Schrittpause · nach „Resume“ auf Loslassen warten · Compiler-Schalter `CYD_INVERT` · drei Töne beim Einschalten | Das Board hat keine Taster; GPIO 26 ist der Verstärker, 4/16/17 die LED; Bedienbarkeit und Reaktion |
| `Buzzer.cpp`, `Buzzer.h` | Sinus aus dem Kosinus-Generator des ESP32-DAC (Pin 25/26), sonst weiter PWM · Lautstärke 0–255 → vier Amplitudenstufen · Fressen 2 kHz/60 ms, Game Over 400 Hz/150 ms, Startfolge · läuft mit Boardpaket 2.x und 3.x | Ein PWM-Rechteck kam am Verstärker des Boards nur als Knacken an |
| `highscore.cpp`, `highscore.h` | Speicherung in Preferences (NVS) statt in einer SD-Datei, gleiche Schnittstelle | SD-Karte und Touch teilen sich den VSPI-Bus (Haupt-README, Bekannte Fehler, Punkt 8) |
| `Menu.cpp` | Tipp nur bei neuer Berührung (Schieber reagieren weiter beim Ziehen) · Trefferzone der Einträge auf den Text zentriert · Hinweistexte ohne Taster, „Tap or BOOT“ bei Resume | ein Antippen schaltete mehrfach weiter; ein Tipp auf die obere Hälfte eines Eintrags traf den Eintrag darüber |
| `SnakeGame.cpp`, `SnakeGame.h` | volles Spielfeld = „YOU WIN“ statt Endlosschleife in `spawnFood()` · Game-Over-Texte ohne Taster · Schwanzende zählt ohne Fressen nicht als Selbstbiss · zwei Richtungswechsel pro Schritt werden gemerkt | Haupt-README, Bekannte Fehler, Punkte 2 bis 4 |

Vorlage, Spiellogik und Aufbau stammen aus dem Ausbildungsprojekt (siehe Haupt-README).
