#pragma once
#include <Arduino.h>

struct ScoreEntry {
  uint16_t score;
  uint16_t timeSec;   // Spielzeit in Sekunden
};

class Highscore {
public:
  static const int MAX_SCORES = 10;

  Highscore();

  void load();                      // von SD lesen (wenn möglich)
  void save();                      // auf SD speichern (wenn möglich)
  void addScore(uint16_t score, uint16_t timeSec);

  const ScoreEntry& getEntry(int index) const { return entries[index]; }

private:
  ScoreEntry entries[MAX_SCORES];
};
