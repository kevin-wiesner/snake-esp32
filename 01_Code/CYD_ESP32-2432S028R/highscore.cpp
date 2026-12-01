#include "highscore.h"
#include <Preferences.h>

// Speicherung im Flash des ESP32 (NVS) statt auf SD-Karte.
// Grund (Board ESP32-2432S028R): SD-Karte und Touch hängen dort beide am VSPI-Bus,
// siehe Haupt-README, Bekannte Fehler und Korrekturen, Punkt 8. Gleiche Schnittstelle wie vorher.

static const char* NVS_NAMESPACE = "snake";
static const char* NVS_KEY       = "hs";

Highscore::Highscore() {
  filename = "nvs:snake/hs";   // nur noch zur Anzeige/Doku
}

void Highscore::begin() {
  loadFromFile();
}

void Highscore::loadFromFile() {
  entries.clear();

  Preferences prefs;
  if (!prefs.begin(NVS_NAMESPACE, true)) return;      // read-only; gibt es den Namespace noch nicht: leer
  size_t len = prefs.getBytesLength(NVS_KEY);
  if (len > 0 && len % sizeof(ScoreEntry) == 0) {
    size_t n = len / sizeof(ScoreEntry);
    if (n > 10) n = 10;
    entries.resize(n);
    prefs.getBytes(NVS_KEY, entries.data(), n * sizeof(ScoreEntry));
  }
  prefs.end();

  // Nach Score sortieren (absteigend)
  for (size_t i = 0; i < entries.size(); i++) {
    for (size_t j = i + 1; j < entries.size(); j++) {
      if (entries[j].score > entries[i].score) {
        ScoreEntry tmp = entries[i];
        entries[i]     = entries[j];
        entries[j]     = tmp;
      }
    }
  }
}

void Highscore::saveToFile() {
  Preferences prefs;
  if (!prefs.begin(NVS_NAMESPACE, false)) return;
  if (entries.empty()) prefs.remove(NVS_KEY);
  else prefs.putBytes(NVS_KEY, entries.data(), entries.size() * sizeof(ScoreEntry));
  prefs.end();
}

void Highscore::addScore(int score, int timeSec) {
  ScoreEntry e;
  e.score   = score;
  e.timeSec = timeSec;
  entries.push_back(e);

  // sortieren (absteigend nach Score)
  for (size_t i = 0; i < entries.size(); i++) {
    for (size_t j = i + 1; j < entries.size(); j++) {
      if (entries[j].score > entries[i].score) {
        ScoreEntry tmp = entries[i];
        entries[i]     = entries[j];
        entries[j]     = tmp;
      }
    }
  }

  if (entries.size() > 10) {
    entries.resize(10);
  }

  saveToFile();
}
