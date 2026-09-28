#pragma once
#include <vector>

struct ScoreEntry {
  int score;
  int timeSec;  // Spielzeit in Sekunden
};

class Highscore {
public:
  Highscore();

  void begin();                       // SD mount + load
  void addScore(int score, int timeSec);
  const std::vector<ScoreEntry>& getEntries() const { return entries; }

private:
  std::vector<ScoreEntry> entries;
  const char* filename;

  void loadFromFile();
  void saveToFile();
};
