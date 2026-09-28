#include "Highscore.h"

Highscore::Highscore() {
  clear();
}

void Highscore::clear() {
  for (int i = 0; i < MAX; i++) {
    entries[i].score = 0;
    entries[i].timeS = 0;
    entries[i].valid = false;
  }
}

static bool better(const ScoreEntry& a, const ScoreEntry& b) {
  // "besser" = höhere Punkte, bei Gleichstand kürzere Zeit
  if (!a.valid && !b.valid) return false;
  if (a.valid && !b.valid) return true;
  if (!a.valid && b.valid) return false;

  if (a.score != b.score) return a.score > b.score;
  return a.timeS < b.timeS;
}

void Highscore::sortDesc() {
  // kleines Insertion Sort (MAX=10, super schnell)
  for (int i = 1; i < MAX; i++) {
    ScoreEntry key = entries[i];
    int j = i - 1;
    while (j >= 0 && better(key, entries[j])) {
      entries[j + 1] = entries[j];
      j--;
    }
    entries[j + 1] = key;
  }
}

void Highscore::add(int score, int timeS) {
  // Duplikate vermeiden (gleiche Score+Time nicht mehrfach)
  for (int i = 0; i < MAX; i++) {
    if (entries[i].valid && entries[i].score == score && entries[i].timeS == timeS) {
      return;
    }
  }

  // freien Platz suchen
  for (int i = 0; i < MAX; i++) {
    if (!entries[i].valid) {
      entries[i].score = score;
      entries[i].timeS = timeS;
      entries[i].valid = true;
      sortDesc();
      return;
    }
  }

  // voll -> nur ersetzen, wenn besser als der schlechteste
  ScoreEntry cand;
  cand.score = score;
  cand.timeS = timeS;
  cand.valid = true;

  if (better(cand, entries[MAX - 1])) {
    entries[MAX - 1] = cand;
    sortDesc();
  }
}

const ScoreEntry& Highscore::get(int idx) const {
  if (idx < 0) idx = 0;
  if (idx >= MAX) idx = MAX - 1;
  return entries[idx];
}
