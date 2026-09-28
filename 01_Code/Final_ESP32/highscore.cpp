#include "highscore.h"
#include <SD.h>

Highscore::Highscore() {
  filename = "/snake_hs.txt";
}

void Highscore::begin() {
  // SD ist im .ino bereits mit SD.begin(...) initialisiert
  loadFromFile();
}

void Highscore::loadFromFile() {
  entries.clear();

  if (!SD.exists(filename)) {
    return;
  }

  File f = SD.open(filename, FILE_READ);
  if (!f) return;

  while (f.available()) {
    String line = f.readStringUntil('\n');
    line.trim();
    if (line.length() == 0) continue;

    int sep = line.indexOf(';');
    if (sep <= 0) continue;

    int s  = line.substring(0, sep).toInt();
    int ts = line.substring(sep + 1).toInt();

    ScoreEntry e;
    e.score   = s;
    e.timeSec = ts;
    entries.push_back(e);
  }

  f.close();

  // Nach Score sortieren (absteigend)
  if (!entries.empty()) {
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

  if (entries.size() > 10) {
    entries.resize(10);
  }
}

void Highscore::saveToFile() {
  File f = SD.open(filename, FILE_WRITE);
  if (!f) return;

  for (size_t i = 0; i < entries.size(); i++) {
    f.print(entries[i].score);
    f.print(';');
    f.println(entries[i].timeSec);
  }

  f.close();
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
