#include "storage.h"
#include "pins.h"
#include <SD.h>
#include <stdio.h>

bool SdStorage::begin() {
  spi_.begin(Pins::SD_SCK, Pins::SD_MISO, Pins::SD_MOSI, Pins::SD_CS);
  if (!SD.begin(Pins::SD_CS, spi_, Config::SD_SPEED_HZ)) return false;
  if (!SD.exists(Config::TRACK_DIRECTORY) && !SD.mkdir(Config::TRACK_DIRECTORY)) return false;
  return indexTracks();
}

bool SdStorage::indexTracks() {
  index_.clear();
  File directory = SD.open(Config::TRACK_DIRECTORY);
  if (!directory || !directory.isDirectory()) {
    Serial.println("Track index: /player cannot be read");
    return false;
  }
  for (File entry = directory.openNextFile(); entry; entry = directory.openNextFile()) {
    if (!entry.isDirectory()) {
      TrackIndex::Added added = index_.add(entry.name());
      if (added.skipped > 0) {
        Serial.printf("Track index: %u UID(s) in \"%s\" ignored (invalid or already used)\n",
                      static_cast<unsigned>(added.skipped), entry.name());
      }
      if (added.full) Serial.printf("Track index full; \"%s\" not fully indexed\n", entry.name());
    }
    entry.close();
  }
  directory.close();
  Serial.printf("Track index: %u file(s), %u tag UID(s)\n", static_cast<unsigned>(index_.files()),
                static_cast<unsigned>(index_.tags()));
  return true;
}

bool SdStorage::exists(const char *path) { return SD.exists(path); }

bool SdStorage::findTrack(const char *uid, char *path, size_t capacity) {
  const char *name = index_.find(uid);
  if (name == nullptr) return false;
  int length = snprintf(path, capacity, "%s/%s", Config::TRACK_DIRECTORY, name);
  return length > 0 && static_cast<size_t>(length) < capacity;
}