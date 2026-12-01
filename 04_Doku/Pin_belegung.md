# Pinbelegung Snake ESP32

**Gilt für:** `01_Code/Final_ESP32/` und `01_Code/User_Setup.h`
**Stand:** Abschnitte 1 bis 5 und 7 aus dem Quellcode rekonstruiert (03.08.2026), Abschnitt 6 aus den Schaltplänen abgeglichen (05.11.2026).

> Der Code wurde auf dem Steckbrett weiterentwickelt. Keiner der beiden Schaltpläne (Stand A `snake_stand_a.sch`, Stand B `snake_stand_b.sch`) bildet diese Belegung vollständig ab, siehe Abschnitt 6.

---

## 1. Display ILI9341 (HSPI)

Quelle: `01_Code/User_Setup.h`. Diese Datei muss in die TFT_eSPI-Bibliothek kopiert werden, sonst stimmen die Pins nicht.

| Signal | GPIO | Bemerkung |
|---|---|---|
| SCLK | 14 | HSPI CLK |
| MOSI | 13 | |
| MISO | 12 | |
| CS | 15 | Display Chip Select |
| DC / RS | 2 | Daten/Befehl |
| RST | – | **nicht belegt** (`TFT_RST -1`), Display-Reset liegt am ESP32-EN |

Treiber `ILI9341_2_DRIVER`, 240 × 320, `USE_HSPI_PORT`, SPI 55 MHz.

---

## 2. Touch XPT2046 (VSPI, eigener SPI-Bus)

Quelle: `SnakeESP32_Final.ino`. Der Touch läuft **nicht** über TFT_eSPI, sondern über eine eigene `SPIClass(VSPI)`.

| Signal | GPIO | Bemerkung |
|---|---|---|
| T_CLK | 25 | |
| T_DIN (MOSI) | 32 | |
| T_DO (MISO) | 39 | nur Eingang (input-only) |
| T_CS | 33 | |
| T_IRQ | 36 | nur Eingang (input-only) |

`TOUCH_CS 33` in `User_Setup.h` wird vom aktuellen Code **nicht benutzt**. Der Touch wird über die Bibliothek `XPT2046_Touchscreen` angesprochen, nicht über TFT_eSPI. Der Eintrag ist ein Überbleibsel.

---

## 3. Taster

Alle `INPUT_PULLUP`, also **aktiv LOW**: gedrückt = 0. Ausgewertet wird die fallende Flanke.

| Funktion | GPIO | Bemerkung |
|---|---|---|
| Oben | 26 | |
| Unten | 27 | |
| Links | 16 | |
| Rechts | 17 | |
| Pause / Menü | 0 | **Boot-Pin**, siehe Warnung unten |

**Warnung GPIO 0.** GPIO 0 ist beim ESP32 ein Strapping-Pin. Wird der Taster beim Einschalten oder Reset gedrückt gehalten, startet der ESP32 im Download-Modus statt im Programm. Für einen Testaufbau tolerierbar, auf einer fertigen Platine nicht. Frei wäre im aktuellen Entwurf noch GPIO 22 (18, 19 und 23 braucht die SD-Karte).

Strapping-Pins sind auch GPIO 2, 5, 12 und 15. Sie sind hier mit Display und SD-Karte belegt. Vor allem GPIO 12 (MISO) darf beim Start nicht auf HIGH gezogen werden, sonst stellt der ESP32 die Flash-Spannung falsch ein.

---

## 4. PWM-Ausgänge (LEDC)

| Funktion | GPIO | LEDC-Kanal | Frequenz | Auflösung |
|---|---|---|---|---|
| Hintergrundbeleuchtung | 21 | 0 | 5 kHz | 8 Bit |
| Buzzer | 4 | 1 | 2 kHz (Grundton) | 8 Bit |

Helligkeit und Lautstärke werden im Menü als Wert 0–255 gestellt und direkt als PWM-Tastverhältnis ausgegeben.

---

## 5. SD-Karte

| Signal | GPIO |
|---|---|
| SD_CS | 5 |
| SCK / MOSI / MISO | Standard-VSPI: 18 / 23 / 19 |

**Achtung, ungelöster Konflikt:** `SD.begin(SD_CS)` benutzt das globale `SPI`-Objekt, das beim ESP32 auf VSPI mit 18/23/19 liegt. Der Touch belegt denselben VSPI-Controller, aber mit umgelegten Pins (25/32/39). Zwei Instanzen auf einem Bus-Controller vertragen sich nicht. Zu erwarten ist, dass eines der beiden Geräte nicht zuverlässig arbeitet: Die SD-Karte meldet `SD init failed` und der Highscore wird nicht gespeichert, oder der Touch reagiert nicht mehr. Nachgemessen ist das nicht. Einen SD-Fehler fängt der Code ab und läuft weiter.

Lösungsmöglichkeiten, falls das Projekt fortgesetzt wird:
1. SD an den HSPI-Bus des Displays hängen (12/13/14) und ihr ein eigenes CS geben. Dann teilen sich Display und SD einen Bus, das ist zulässig.
2. Touch über TFT_eSPI am Display-Bus betreiben (`TOUCH_CS 33` ist dafür schon vorbereitet) und VSPI komplett der SD-Karte überlassen.

Variante 2 ist die sauberere: Dann liegt alles, was zum Display gehört, auf einem Bus und die SD-Karte auf dem anderen.

---

## 6. Abgleich Code ↔ Schaltplan

### Stand A (`02_Hardware/Schaltplan/snake_stand_a.sch`)

ESP32, ILI9341 mit Touch, 9-V-Block. Dieser Stand kommt dem aktuellen Code am nächsten.

| Funktion | Code | Stand A | |
|---|---|---|---|
| Display CS | 15 | 15 | stimmt |
| Display DC/RS | 2 | 2 | stimmt |
| Display MOSI | 13 | 13 | stimmt |
| Display SCK | 14 | 14 | stimmt |
| Display MISO | 12 | 12 | stimmt |
| Display RESET | ESP32-EN | ESP32-EN | stimmt |
| Touch CLK | 25 | 25 | stimmt |
| Touch CS | 33 | 33 | stimmt |
| Touch DIN | 32 | 32 | stimmt |
| Touch DO | 39 | 39 | stimmt |
| Touch IRQ | 36 | 36 | stimmt |
| Taster oben | 26 | 16 | **weicht ab** |
| Taster unten | 27 | 0 | **weicht ab** |
| Taster links | 16 | 27 | **weicht ab** |
| Taster rechts | 17 | 17 | stimmt |
| Taster Menü/Pause | 0 | 4 | **weicht ab** |
| Buzzer | 4 | 26 | **weicht ab** |
| Hintergrundbeleuchtung | 21 | fest an +5 V | **fehlt im Schaltplan** |
| SD_CS | 5 | nicht verdrahtet | **fehlt im Schaltplan** |

**Ergebnis Stand A.** Display und Touch stimmen vollständig überein. Taster, Buzzer, Beleuchtung und SD-Karte stimmen nicht: Der Code wurde auf dem Steckbrett-Aufbau weiterentwickelt, der Schaltplan blieb auf einem älteren Stand stehen.

Die Beleuchtung hängt im Schaltplan über R1/Q1/Q2 fest an +5 V, es führt kein GPIO dorthin. Auf dieser Platine liesse sich die Helligkeit also gar nicht regeln, obwohl das Menü es anbietet. Die SD-Karte ist im Schaltplan überhaupt nicht angeschlossen (`SD_SCK` liegt offen).

### Stand B (`02_Hardware/Schaltplan/snake_stand_b.sch`)

Akku, Aufwärtswandler, ILI9341-Modul mit Flash und SD-Karte, 7 Taster.

| Funktion | Code | Stand B | |
|---|---|---|---|
| Display CS | 15 | 15 | stimmt |
| Display SCK | 14 | 14 | stimmt |
| Display DC/RS | 2 | 4 | **weicht ab** |
| Display MOSI | 13 | 26 | **weicht ab** |
| Display MISO | 12 | im Bauteil nicht vorhanden (nur SD-MISO, an 27) | **weicht ab** |
| Display RESET | ESP32-EN | 2 | **weicht ab** |
| Flash CS | – | 13 | im Code nicht benutzt |
| Touch | 25 / 32 / 39 / 33 / 36 | im Bauteil nicht vorhanden | **fehlt im Schaltplan** |
| SD_CS | 5 | 25 | **weicht ab** |
| Taster oben / unten / links / rechts | 26 / 27 / 16 / 17 | 21 / 18 / 22 / 17 | nur rechts stimmt |
| Taster Menü/Pause | 0 | 19 | **weicht ab** |
| Taster A / B | – | 33 / 16 | im Code nicht vorhanden |
| Buzzer | 4 | 23 | **weicht ab** |
| Hintergrundbeleuchtung | 21 | 32 (PWM über Q1/Q2) | **weicht ab** |

**Ergebnis Stand B.** Nur Display-Takt, Display-CS und der rechte Taster passen zur Firmware. Für Stand B müsste die Firmware neu belegt werden oder umgekehrt.

**Folge für beide Stände:** So ist keiner der Schaltpläne fertigungsreif. Da die Platine nie bestückt wurde, muss das erst vor einer Fertigung nachgezogen werden.

---

## 7. Freie GPIOs im aktuellen Entwurf

Belegt: 0, 2, 4, 5, 12, 13, 14, 15, 16, 17, 18, 19, 21, 23, 25, 26, 27, 32, 33, 36, 39 (18, 19 und 23 durch die SD-Karte)
Frei: 22, 34, 35 (34 und 35 nur als Eingang)

GPIO 6–11 sind beim ESP32 mit dem internen Flash verbunden und dürfen nicht benutzt werden.

---

## 8. Fertigboard ESP32-2432S028R (November 2026)

Für `01_Code/CYD_ESP32-2432S028R/`. Display, Touch und Hintergrundbeleuchtung liegen auf denselben GPIOs wie im Steckbrett-Aufbau (Abschnitte 1, 2 und 4), `User_Setup.h` gilt unverändert.

| Funktion | GPIO | Unterschied zum Steckbrett |
|---|---|---|
| Display ILI9341 (HSPI) | SCLK 14, MOSI 13, MISO 12, CS 15, DC 2, Reset an EN | keiner |
| Hintergrundbeleuchtung | 21 (PWM) | keiner |
| Touch XPT2046 (VSPI) | CLK 25, DIN 32, DO 39, CS 33, IRQ 36 | keiner |
| microSD (VSPI) | SCK 18, MOSI 23, MISO 19, CS 5 | gleich, deshalb derselbe Konflikt mit dem Touch (Abschnitt 5); der Highscore liegt in dieser Fassung im Flash |
| Lautsprecher-Verstärker | 26 (DAC-Ausgang) | Buzzer lag an 4 |
| RGB-LED (aktiv LOW) | R 4, G 16, B 17 | dort lagen Buzzer und die Taster links/rechts |
| Taster | BOOT = 0, RESET = EN | Richtungstaster 26/27/16/17 entfallen |
| Lichtsensor | 34 | – |
| frei | 22, 27, 35 (35 nur Eingang) | – |

Quelle: Pinout des Boards (mischianti.org, witnessmenow/ESP32-Cheap-Yellow-Display); Display, Touch, Hintergrundbeleuchtung, Lautsprecher und BOOT-Taste am laufenden Gerät geprüft (07.11.2026).
