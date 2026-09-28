#include "highscore.h"
#include <SD.h>
#include <SPI.h>

static const int   HS_SD_CS   = 5;                 // SD-CS-Pin
static const char* HS_FILENAME = "/snake_hs.bin";  // Binärdatei

Highscore::Highscore() {
  for (int i = 0; i < MAX_SCORES; i++) {
    entries[i].score   = 0;
    entries[i].timeSec = 0;
  }
}

void Highscore::load() {
  for (int i = 0; i < MAX_SCORES; i++) {
    entries[i].score   = 0;
    entries[i].timeSec = 0;
  }

  if (!SD.begin(HS_SD_CS)) {
    return;
  }

  File f = SD.open(HS_FILENAME, FILE_READ);
  if (!f) {
    SD.end();
    return;
  }

  if (f.size() == (int)sizeof(entries)) {
    f.read((uint8_t*)entries, sizeof(entries));
  }

  f.close();
  SD.end();
}

void Highscore::save() {
  if (!SD.begin(HS_SD_CS)) {
    return;
  }

  File f = SD.open(HS_FILENAME, FILE_WRITE);
  if (!f) {
    SD.end();
    return;
  }

  f.write((uint8_t*)entries, sizeof(entries));
  f.close();
  SD.end();
}

void Highscore::addScore(uint16_t score, uint16_t timeSec) {
  if (score == 0) return; // 0 Punkte nicht speichern

  // Temporäre Liste mit altem + neuem Eintrag
  ScoreEntry tmp[MAX_SCORES + 1];
  for (int i = 0; i < MAX_SCORES; i++) {
    tmp[i] = entries[i];
  }
  tmp[MAX_SCORES].score   = score;
  tmp[MAX_SCORES].timeSec = timeSec;

  // Sortieren: höchste Score zuerst, bei Gleichstand kürzere Zeit zuerst
  for (int i = 0; i < MAX_SCORES + 1; i++) {
    int best = i;
    for (int j = i + 1; j < MAX_SCORES + 1; j++) {
      if (tmp[j].score > tmp[best].score) {
        best = j;
      } else if (tmp[j].score == tmp[best].score &&
                 tmp[j].timeSec < tmp[best].timeSec) {
        best = j;
      }
    }
    if (best != i) {
      ScoreEntry t = tmp[i];
      tmp[i] = tmp[best];
      tmp[best] = t;
    }
  }

  // Die besten MAX_SCORES zurückkopieren
  for (int i = 0; i < MAX_SCORES; i++) {
    entries[i] = tmp[i];
  }

  save();
}
