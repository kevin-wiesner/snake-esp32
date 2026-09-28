#pragma once
#include <Arduino.h>

struct ScoreEntry {
  int score;
  int timeS;   // Sekunden
  bool valid;
};

class Highscore {
public:
  static const int MAX = 10;

  Highscore();

  void clear();
  void add(int score, int timeS);

  const ScoreEntry& get(int idx) const;   // 0..MAX-1

private:
  ScoreEntry entries[MAX];

  void sortDesc();
};
