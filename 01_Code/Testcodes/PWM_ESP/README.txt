PWM-Test (LEDC) — Hinweis zur Boardversion

Die Funktionen ledcSetup() und ledcAttachPin() gibt es nur im ESP32-Boardpaket 2.x.
Ab Version 3.0 wurden sie durch ledcAttach() ersetzt. Mit einem 3.x-Paket bricht
das Kompilieren ab mit: ledcSetup was not declared in this scope

Verwendet: Boardpaket "esp32 by Espressif Systems", Version 2.0.17.
Einstellen in der Arduino IDE: Werkzeuge -> Board -> Boardverwalter -> esp32 -> Version 2.0.17.
