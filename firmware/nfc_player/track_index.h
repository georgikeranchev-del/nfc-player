#pragma once
#include "config.h"

// Maps tag UIDs to /player file names. A record carries several tags and its MP3 is named by
// all of their UIDs separated by spaces, e.g. "047D5D91E52A81 04955D91E52A81.mp3".
class TrackIndex {
public:
  struct Added {
    uint16_t tags = 0;
    uint16_t skipped = 0;
    bool full = false;
  };
  void clear();
  Added add(const char *fileName);
  const char *find(const char *uid) const;
  size_t files() const { return files_; }
  size_t tags() const { return count_; }
private:
  struct Entry {
    char uid[Config::UID_CAPACITY];
    uint16_t name;
  };
  char names_[Config::TRACK_INDEX_NAME_BYTES] = {};
  Entry entries_[Config::TRACK_INDEX_MAX_TAGS] = {};
  size_t namesUsed_ = 0, count_ = 0, files_ = 0;
};
