# Testaufbau nachbauen

Der Aufbau, auf dem die Software entwickelt wurde: ESP32-DevKit auf dem Steckbrett, Display-Modul, fünf Taster, Buzzer. Eine gefertigte Platine gibt es nicht.

Gilt für `01_Code/Final_ESP32/`. Pinquelle: `01_Code/User_Setup.h` und `SnakeESP32_Final.ino`.

---

## Material

- ESP32-DevKit (30- oder 38-polig)
- Display-Modul ILI9341, 240 × 320, mit Touch-Controller XPT2046
- 5 Taster
- passiver Piezo-Buzzer (**kein aktiver Summer**, sonst funktioniert die Lautstärkeregelung nicht)
- Steckbrett und Drahtbrücken

Widerstände für die Taster sind nicht nötig, die internen Pull-ups des ESP32 werden im Code aktiviert.

---

## Display (9 Leitungen)

| Modul | ESP32 |
|---|---|
| VCC | 3,3 V |
| GND | GND |
| CS | GPIO 15 |
| RESET | **EN** (nicht an einen GPIO) |
| DC / RS | GPIO 2 |
| SDI / MOSI | GPIO 13 |
| SCK | GPIO 14 |
| SDO / MISO | GPIO 12 |
| LED | GPIO 21 |

`RESET` gehört an `EN`, weil in `User_Setup.h` `TFT_RST -1` steht. Der Code steuert den Display-Reset nicht selbst, das Display wird zusammen mit dem ESP32 zurückgesetzt.

**LED-Pin prüfen.** Wenn das Modul die Hintergrundbeleuchtung ohne Vorwiderstand herausführt, zieht sie mehr Strom, als ein GPIO liefern darf (40 mA Grenze). Zum kurzen Testen an GPIO 21 in Ordnung, für Dauerbetrieb gehört ein Transistor davor. Im Schaltplan übernehmen das Q1 und Q2.

---

## Touch (5 Leitungen)

Eigener SPI-Bus, nicht mit dem Display zusammenlegen.

| Modul | ESP32 |
|---|---|
| T_CLK | GPIO 25 |
| T_CS | GPIO 33 |
| T_DIN | GPIO 32 |
| T_DO | GPIO 39 |
| T_IRQ | GPIO 36 |

GPIO 36 und 39 können nur lesen. Das ist hier richtig so, beide sind Eingänge.

---

## Taster

Jeder Taster von seinem GPIO gegen **GND**. Gedrückt = 0, ausgewertet wird die fallende Flanke.

| Taste | GPIO |
|---|---|
| Oben | 26 |
| Unten | 27 |
| Links | 16 |
| Rechts | 17 |
| Pause / Menü | 0 |

Der Menü-Taster ist zwingend: das Spiel startet direkt im Spielmodus, das Menü öffnet sich nur über GPIO 0. Ohne ihn sind Helligkeit, Lautstärke, Skins und Highscore nicht erreichbar.

**GPIO 0 nicht beim Einschalten gedrückt halten.** Das ist ein Strapping-Pin: Wird er beim Reset gedrückt gehalten, startet der ESP32 im Download-Modus statt im Programm. Wenn nach dem Einschalten nur ein schwarzer Bildschirm kommt: Taster loslassen, Reset drücken.

---

## Buzzer

Piezo von **GPIO 4** gegen **GND**. Angesteuert über LEDC-Kanal 1, 2 kHz, 8 Bit. Die Lautstärke wird über das Tastverhältnis gestellt, deshalb braucht es einen passiven Piezo.

---

## SD-Karte weglassen

Nicht verdrahten. Ohne Karte meldet die Firmware beim Start `SD init failed` auf der seriellen Schnittstelle und läuft normal weiter. Der Highscore wird dann nur bis zum Ausschalten geführt.

Mit Karte wäre es im jetzigen Stand ohnehin nicht zuverlässig: `SD.begin()` benutzt den VSPI-Controller mit den Standardpins 18/23/19, der Touch denselben Controller mit 25/32/39. Zwei Instanzen auf einem Controller vertragen sich nicht.

Lösungswege stehen in `Pin_belegung.md`, Abschnitt 5.

---

## Software

1. Arduino IDE, Board-Paket **esp32** installieren
2. Bibliotheken: **TFT_eSPI**, **XPT2046_Touchscreen**, **SD**
3. `01_Code/User_Setup.h` in den TFT_eSPI-Bibliotheksordner kopieren und die dortige `User_Setup.h` ersetzen, sonst stimmen die Display-Pins nicht
4. `01_Code/Final_ESP32/SnakeESP32_Final.ino` öffnen und hochladen
5. Serieller Monitor auf 115200 Baud

---

## Erwartetes Verhalten

Nach dem Start läuft direkt das Spiel. Steuerung wahlweise über die Taster oder durch Antippen des Bildschirms: oberes Drittel hoch, unteres Drittel runter, links und rechts in der Mitte. Menü-Taster öffnet das Menü, dort lassen sich Helligkeit, Lautstärke, Skin, Hintergrund und Schwierigkeitsgrad einstellen.

Auf der seriellen Schnittstelle steht `SD init failed`, weil keine SD-Karte angeschlossen ist (siehe oben).
