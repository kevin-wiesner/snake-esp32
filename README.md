# Snake auf dem ESP32

Eigenprojekt aus der Ausbildung zum Elektroniker für Geräte und Systeme: ein tragbares Snake-Spiel mit 2,8"-Farbdisplay, Touch, Tastern, Ton und Highscore-Liste. Schaltplan, Platinenlayout und Firmware habe ich selbst entworfen.

**Stand (November 2026):** Die Firmware läuft auf dem Fertigboard ESP32-2432S028R (ESP32, 2,8"-Touchdisplay, Verstärker und microSD auf einer Platine), siehe [Fertigboard](#fertigboard-esp32-2432s028r-november-2026). Davor lief sie auf einem Steckbrett-Aufbau mit ESP32-DevKit. Die eigene Platine ist entworfen, aber nie gefertigt worden; die Schaltpläne sind nicht auf dem Stand der Firmware, siehe [Bekannte Fehler](#bekannte-fehler).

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

Der Entwicklungsverlauf liegt in `01_Code/Versionen/`: Grundspiel, Animationen, Menü und Helligkeit, Ton, Highscore, Anpassung an ein anderes Display und zuletzt `Final_ESP32`. Dazu kommen Einzeltests in `01_Code/Testcodes/` und eine frühere Fassung für den Arduino Uno.

Steckbrett-Aufbau zum Nachbauen: [`04_Doku/Testaufbau.md`](04_Doku/Testaufbau.md). Pinbelegung und Abgleich mit den Schaltplänen: [`04_Doku/Pin_belegung.md`](04_Doku/Pin_belegung.md).

Die Fassung für das Fertigboard liegt in `01_Code/CYD_ESP32-2432S028R/` (siehe nächster Abschnitt).

## Fertigboard ESP32-2432S028R (November 2026)

Statt den Steckbrett-Aufbau neu zu verdrahten, läuft die Firmware jetzt auf dem Fertigboard ESP32-2432S028R („Cheap Yellow Display“): ESP32-WROOM-32, 2,8"-TFT 240 × 320 (ILI9341), resistiver Touch XPT2046, microSD, Audio-Verstärker mit Lautsprecheranschluss, RGB-LED, Acrylgehäuse. Display, Touch und Hintergrundbeleuchtung liegen auf denselben GPIOs wie im Steckbrett-Aufbau, deshalb läuft der Code mit wenigen Änderungen (`01_Code/CYD_ESP32-2432S028R/`, Tabelle aller Änderungen im README dort):

- Die Richtungstaster entfallen (ihre Pins sind auf dem Board belegt), gelenkt wird per Touch; Pause und Menü über die BOOT-Taste.
- Ton über den Verstärker des Boards an GPIO 26: Sinus aus dem Kosinus-Generator des ESP32-DAC statt PWM-Rechteck – ein Rechteck kam am Verstärker nur als Knacken an. Lautstärke in vier Stufen.
- Highscore im Flash (Preferences/NVS) statt auf SD-Karte; damit ist der SPI-Konflikt (Bekannte Fehler, Punkt 2) umgangen.
- Startbild, RGB-LED (grün beim Apfel, rot bei Game Over), Touch-Abfrage auch während der Schrittpause, Menü-Tipp nur bei neuer Berührung (Punkt 6), volles Spielfeld = gewonnen (Punkt 5).
- Zwei Bauformen des Boards: nur Micro-USB (ILI9341) und Micro-USB + USB-C (ST7789, Farben invertiert, Compiler-Schalter `CYD_INVERT`).

Flashen mit der Arduino IDE (Boardpaket 2.0.17 oder 3.x, `01_Code/User_Setup.h` in der TFT_eSPI-Bibliothek) oder mit PlatformIO (`platformio.ini` im Ordner, keine Bibliotheksdatei nötig). Beim Hochladen die BOOT-Taste gedrückt halten – der automatische Reset in den Download-Modus funktioniert bei diesem Board nicht.

Jede geänderte Zeile gegenüber `Final_ESP32` steht in `01_Code/CYD_ESP32-2432S028R/README.md`.

## Bekannte Fehler

Gefunden bei einer Durchsicht von Code und Schaltplänen im September 2026. An der Hardware ist nichts davon nachgemessen.

### Firmware

1. **Array-Überlauf im Schlangen-Speicher (behoben).** `MAX_LEN` war als `uint8_t` deklariert. 20 × 15 = 300 passt da nicht hinein, der Wert wurde zu 44. Ab einer Länge von 45 Feldern schrieb das Spiel über das Array hinaus. Jetzt `uint16_t` mit Längenprüfung, auf der Hardware aber noch nicht getestet. In mehreren älteren Ständen unter `01_Code/Versionen/` steckt der Fehler noch.
2. **SD-Karte und Touch teilen sich den VSPI-Controller**, aber mit unterschiedlichen Pins. Die zweite Initialisierung legt die Pins um. Zu erwarten ist, dass danach eines der beiden Geräte nicht zuverlässig arbeitet. Lösungswege stehen in `Pin_belegung.md`, Abschnitt 5. Auf dem Fertigboard umgangen: Der Highscore liegt dort im Flash.
3. **Pause-Taster an GPIO 0.** Das ist ein Strapping-Pin: Ist der Taster beim Einschalten gedrückt, startet der ESP32 im Download-Modus.
4. **Lautstärke über das Tastverhältnis.** Ein Piezo ist bei etwa 50 % Tastverhältnis (Wert ~128) am lautesten. Beim Maximalwert 255 liegt fast dauernd High an, der Ton wird leiser statt lauter. Auf dem Fertigboard nicht mehr relevant: Dort kommt der Ton als Sinus aus dem DAC, die Lautstärke ist die Amplitude.
5. **Volles Spielfeld.** `spawnFood()` sucht so lange zufällig ein freies Feld, bis es eins findet. Ist das Feld komplett belegt, endet die Schleife nie. In der Fertigboard-Fassung behoben (volles Feld = gewonnen).
6. **Touch im Menü ohne Flankenauswertung.** Ein Antippen kann Skin, Hintergrund oder Schwierigkeit mehrmals weiterschalten. In der Fertigboard-Fassung behoben.

### Schaltpläne

7. **Pinbelegung weicht in beiden Ständen von der Firmware ab.** Bei Stand A betrifft das Taster, Buzzer, Beleuchtung und SD-Karte, bei Stand B fast alle Signale ausser Display-Takt, Display-CS und dem rechten Taster. Tabellen in `Pin_belegung.md`, Abschnitt 6.
8. **Stand A: Taster schalten gegen +5 V statt gegen GND.** Mit internem Pull-up ist der Eingang in Ruhe schon HIGH, ein Tastendruck würde nie erkannt. Ausserdem liegen 5 V über dem zulässigen Eingangspegel des ESP32 (etwa 3,6 V).
9. **Stand A: Versorgung nicht angeschlossen.** Der Ausgang des 7805 (Netz `+5V/1`) führt nur zu C2, C5 und über R4 zum Gate von Q3. Drain und Source des P-MOSFET Q3 liegen beide am Netz `+5V`. Damit hat `+5V`, an dem ESP32 und Display hängen, keine Verbindung zur Batterie. Ein Versorgungssymbol am Netz `+5V` ist ausserdem mit „+3,3V“ beschriftet.
10. **Beide Stände: Q2 (BD136, PNP) verkehrt herum.** Der Kollektor liegt an +5 V, der Emitter am LED-Anschluss des Displays. Für einen PNP-Schalter auf der Plusseite gehört der Emitter an +5 V. So arbeitet der Transistor im Inversbetrieb mit sehr kleiner Stromverstärkung.
11. **Stand B: Spannungsteiler des Aufwärtswandlers nicht bemessen.** R7 und R8 haben den Wert „1“ (vermutlich Platzhalter, bei R4 bis R6 passt 1 Ω als Strommesswiderstand). Mit gleichen Werten liefert der MC34063 2,5 V statt 5 V (U = 1,25 V · (1 + R7/R8)). Für 5 V braucht es 3 : 1, z. B. 3,6 kΩ und 1,2 kΩ.

Vor einer Fertigung müsste der Schaltplan auf die Pinbelegung der Firmware gebracht, die Punkte 8 bis 11 korrigiert, die SPI-Aufteilung nach Punkt 2 festgelegt und der Pause-Taster auf einen anderen Pin gelegt werden.
