# Snake auf dem ESP32

Eigenprojekt aus der Ausbildung zum Elektroniker für Geräte und Systeme: ein tragbares Snake-Spiel mit 2,8"-Farbdisplay, Touch, Tastern, Ton und Highscore-Liste. Schaltplan, Platinenlayout und Firmware habe ich selbst entworfen.

**Stand (November 2026):** Die Firmware läuft auf dem Fertigboard ESP32-2432S028R (ESP32, 2,8"-Touchdisplay, Verstärker und microSD auf einer Platine), siehe [Fertigboard](#fertigboard-esp32-2432s028r-november-2026). Davor lief sie auf einem Steckbrett-Aufbau mit ESP32-DevKit. Die eigene Platine ist entworfen, aber nie gefertigt worden; die Schaltpläne sind nicht auf dem Stand der Firmware, siehe [Bekannte Fehler](#bekannte-fehler-und-korrekturen).

## Hardware

Es gibt zwei Entwicklungsstände der Platine, beide in `02_Hardware/Schaltplan/`.

| | Stand A | Stand B |
|---|---|---|
| Dateien | `snake_stand_a.sch` und `.brd` | `snake_stand_b.sch` und `.brd` |
| Versorgung | 9-V-Block, Festspannungsregler 7805 | 1-Zellen-Lithium-Akku (3,7 V) mit Laderegler, Aufwärtswandler MC34063 (Ziel 5 V) |
| Bedienung | 5 Taster | 7 Taster (zusätzlich A und B), Ein/Aus-Schalter |
| Display | ILI9341 mit Touch XPT2046 | ILI9341-Modul mit Flash und SD-Karte, ohne Touch |
| Hintergrundbeleuchtung | Transistorstufe Q1/Q2, fest an | Transistorstufe Q1/Q2 an einem PWM-Pin |

Das Layout von Stand B ist einseitig auf der Unterseite geroutet, mit drei Drahtbrücken auf der Oberseite. Drei Verbindungen sind noch offen (GND, +5V und der Taster OBEN). Die Platine ist etwa 73 × 112 mm gross, der Umriss ist noch nicht rechtwinklig.

Selbst erstellte EAGLE-Bibliotheken: `ILI9341_Display` und `laderegler` (in `02_Hardware/Schaltplan/Library/`). ESP32, MC34063 und die übrigen Bauteile stammen aus fremden Bibliotheken und sind nur in den Schaltplan- und Layoutdateien enthalten.

Die Dateien lassen sich mit EAGLE ab Version 6.5 öffnen oder kostenlos mit KiCad (Import von EAGLE-Projekten).

In `02_Hardware/Simulation_LTSpice/` liegt eine Simulation der PWM-Ansteuerung für die Hintergrundbeleuchtung (`PWM.asc`). `Akku trennt bei USB.asc` ist ein unfertiger Entwurf für die Umschaltung zwischen Akku und USB.

## Firmware

Arduino-Framework für den ESP32, Endstand in `01_Code/Final_ESP32/`. Gebraucht wird das ESP32-Boardpaket 2.0.x (verwendet: 2.0.17), ab 3.0 gibt es `ledcSetup()` nicht mehr.

- Vier Klassen: `SnakeGame` (Spiellogik), `Menu` (Menüführung), `Highscore` (SD-Karte) und `Buzzer` (Ton). Das Hauptprogramm unterscheidet Menü, Spiel, Pause und Game Over.
- Das Display läuft über SPI mit `TFT_eSPI` (Pins in `01_Code/User_Setup.h`, die Datei muss in den Bibliotheksordner kopiert werden). Der Touch XPT2046 hat eine eigene SPI-Instanz auf VSPI.
- Hintergrundbeleuchtung und Buzzer werden per PWM (LEDC) angesteuert und sind im Menü einstellbar. Dazu gibt es Skins, Hintergründe, drei Schwierigkeitsstufen und eine Top-10-Liste mit Spielzeit.
- Die Taster werden auf Flanken ausgewertet:

```cpp
if (u == 0 && lu == 1) game.setDirection(DIR_UP);
lu = u;
```

Der letzte Zustand wird gemerkt, ausgelöst wird nur beim Wechsel von 1 auf 0, also im Moment des Drückens (Taster aktiv LOW). Das entspricht dem `R_TRIG` aus der SPS-Programmierung, nur von Hand gebaut.

Der Entwicklungsverlauf liegt in `01_Code/Versionen/`: Grundspiel, Animationen, Menü und Helligkeit, Ton, Highscore, Anpassung an ein anderes Display und zuletzt `Final_ESP32`. Die Stände in `Versionen/` sind unverändert geblieben, Korrekturen gibt es nur in `Final_ESP32` und in der Fertigboard-Fassung. Dazu kommen Einzeltests in `01_Code/Testcodes/` und eine frühere Fassung für den Arduino Uno.

Steckbrett-Aufbau zum Nachbauen: [`04_Doku/Testaufbau.md`](04_Doku/Testaufbau.md). Pinbelegung und Abgleich mit den Schaltplänen: [`04_Doku/Pin_belegung.md`](04_Doku/Pin_belegung.md).

Die Fassung für das Fertigboard liegt in `01_Code/CYD_ESP32-2432S028R/` (siehe nächster Abschnitt).

## Fertigboard ESP32-2432S028R (November 2026)

Statt den Steckbrett-Aufbau neu zu verdrahten, läuft die Firmware jetzt auf dem Fertigboard ESP32-2432S028R („Cheap Yellow Display“): ESP32-WROOM-32, 2,8"-TFT 240 × 320 (ILI9341), resistiver Touch XPT2046, microSD, Audio-Verstärker mit Lautsprecheranschluss, RGB-LED, Acrylgehäuse. Display, Touch und Hintergrundbeleuchtung liegen auf denselben GPIOs wie im Steckbrett-Aufbau, deshalb läuft der Code mit wenigen Änderungen (`01_Code/CYD_ESP32-2432S028R/`, Tabelle aller Änderungen im README dort):

- Die Richtungstaster entfallen (ihre Pins sind auf dem Board belegt), gelenkt wird per Touch; Pause und Menü über die BOOT-Taste.
- Ton über den Verstärker des Boards an GPIO 26: Sinus aus dem Kosinus-Generator des ESP32-DAC statt PWM-Rechteck – ein Rechteck kam am Verstärker nur als Knacken an. Lautstärke in vier Stufen.
- Highscore im Flash (Preferences/NVS) statt auf SD-Karte; damit ist der SPI-Konflikt (Bekannte Fehler, Punkt 8) umgangen.
- Startbild, RGB-LED (grün beim Apfel, rot bei Game Over), Touch-Abfrage auch während der Schrittpause, Menü-Tipp nur bei neuer Berührung, volles Spielfeld = gewonnen.
- Zwei Bauformen des Boards: nur Micro-USB (ILI9341) und Micro-USB + USB-C (ST7789, Farben invertiert, Compiler-Schalter `CYD_INVERT`).

Flashen mit der Arduino IDE (Boardpaket 2.0.17 oder 3.x, `01_Code/User_Setup.h` in der TFT_eSPI-Bibliothek) oder mit PlatformIO (`platformio.ini` im Ordner, keine Bibliotheksdatei nötig). Beim Hochladen die BOOT-Taste gedrückt halten – der automatische Reset in den Download-Modus funktioniert bei diesem Board nicht.

Jede geänderte Zeile gegenüber `Final_ESP32` steht in `01_Code/CYD_ESP32-2432S028R/README.md`.

## Bekannte Fehler und Korrekturen

### Firmware

Behoben in `Final_ESP32` und in der Fertigboard-Fassung, Spiellogik zusätzlich am PC mit Testfällen geprüft:

1. **Array-Überlauf im Schlangen-Speicher.** `MAX_LEN` war als `uint8_t` deklariert, 20 × 15 = 300 wurde dabei zu 44. Jetzt `uint16_t` mit Längenprüfung. In älteren Ständen unter `01_Code/Versionen/` steckt der Fehler noch.
2. **Falsches Game Over am Schwanzende.** Zog der Kopf auf das Feld, das das Schwanzende im selben Schritt frei macht, zählte das als Selbstbiss. Jetzt wird das Schwanzende nur geprüft, wenn die Schlange gerade frisst.
3. **Zweite schnelle Eingabe ging verloren.** Zwei Richtungswechsel innerhalb eines Schritts (z. B. hoch und gleich danach links) werden jetzt nacheinander ausgeführt. Umkehren in die eigene Richtung bleibt gesperrt.
4. **Volles Spielfeld.** `spawnFood()` suchte endlos ein freies Feld. Jetzt endet das Spiel mit „YOU WIN“.
5. **Touch im Menü ohne Flanke.** Ein Antippen schaltete Skin, Hintergrund oder Schwierigkeit mehrmals weiter. Jetzt zählt nur eine neue Berührung, die Schieber reagieren weiter beim Ziehen.
6. **Kurze Tastendrücke gingen verloren.** Taster und Touch wurden nur einmal pro Schritt gelesen. Jetzt auch während der Schrittpause.
7. **Lautstärke über das Tastverhältnis** (Steckbrett-Fassung). Ein Piezo ist bei 50 % Tastverhältnis am lautesten, darüber wird er leiser. Der Lautstärkeregler geht jetzt nur noch bis 50 %. Auf dem Fertigboard kommt der Ton als Sinus aus dem DAC.

Offen, nur beim Steckbrett-Aufbau:

8. **SD-Karte und Touch teilen sich den VSPI-Controller**, aber mit unterschiedlichen Pins. Lösungswege in `04_Doku/Pin_belegung.md`, Abschnitt 5. Auf dem Fertigboard liegt der Highscore deshalb im Flash.
9. **Pause-Taster an GPIO 0.** Strapping-Pin: Ist der Taster beim Einschalten gedrückt, startet der ESP32 im Download-Modus. Auf dem Fertigboard ist das die BOOT-Taste.

### Schaltpläne (Entwurf, nicht gefertigt)

Die eigene Platine wurde durch das Fertigboard ersetzt. Die Pläne bleiben als Entwurf im Repo, mit diesen offenen Fehlern:

10. Die Pinbelegung weicht in beiden Ständen von der Firmware ab (Tabellen in `04_Doku/Pin_belegung.md`, Abschnitt 6).
11. Stand A: Die Taster schalten gegen +5 V statt gegen GND, mit internem Pull-up würde kein Druck erkannt; 5 V liegen ausserdem über dem zulässigen Eingangspegel des ESP32.
12. Stand A: Der Ausgang des 7805 erreicht das Netz `+5V` nicht, weil Drain und Source von Q3 beide an `+5V` liegen. Ein Versorgungssymbol an `+5V` ist mit „+3,3V“ beschriftet.
13. Beide Stände: Q2 (BD136, PNP) ist verkehrt herum eingezeichnet, der Emitter gehört an +5 V.
14. Stand B: R7 und R8 am MC34063 haben den Platzhalterwert „1“. Gleiche Werte ergeben 2,5 V statt 5 V (U = 1,25 V · (1 + R7/R8)), für 5 V z. B. 3,6 kΩ und 1,2 kΩ.
