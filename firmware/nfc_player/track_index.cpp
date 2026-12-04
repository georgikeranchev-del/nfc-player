#include "track_index.h"
#include <ctype.h>
#include <string.h>

namespace {
const char EXTENSION[] = ".mp3";
const size_t EXTENSION_LENGTH = sizeof(EXTENSION) - 1;

bool isMp3(const char *name, size_t length) {
  if (length <= EXTENSION_LENGTH) return false;
  for (size_t index = 0; index < EXTENSION_LENGTH; ++index) {
    if (tolower(static_cast<unsigned char>(name[length - EXTENSION_LENGTH + index])) != EXTENSION[index]) return false;
  }
  return true;
}

// The reader reports 4- or 7-byte UIDs as 8 or 14 hex characters.
bool isUid(const char *token, size_t length) {
  if (length < 8 || length >= Config::UID_CAPACITY || length % 2 != 0) return false;
  for (size_t index = 0; index < length; ++index) {
    if (!isxdigit(static_cast<unsigned char>(token[index]))) return false;
  }
  return true;
}

template <typename Visit> void forEachToken(const char *text, size_t length, Visit visit) {
  size_t start = 0;
  while (start < length) {
    while (start < length && text[start] == ' ') ++start;
    size_t end = start;
    while (end < length && text[end] != ' ') ++end;
    if (end > start) visit(text + start, end - start);
    start = end;
  }
}

bool sameUid(const char *stored, const char *uid) {
  for (; *stored != '\0' && *uid != '\0'; ++stored, ++uid) {
    if (*stored != toupper(static_cast<unsigned char>(*uid))) return false;
  }
  return *stored == *uid;
}
}

void TrackIndex::clear() { namesUsed_ = count_ = files_ = 0; }

TrackIndex::Added TrackIndex::add(const char *fileName) {
  Added result;
  const char *slash = strrchr(fileName, '/');
  const char *name = slash != nullptr ? slash + 1 : fileName;
  size_t length = strlen(name);
  if (name[0] == '.' || length > Config::MAX_FILE_NAME || !isMp3(name, length)) return result;
  size_t stem = length - EXTENSION_LENGTH;
  size_t uids = 0;
  forEachToken(name, stem, [&](const char *token, size_t size) { if (isUid(token, size)) ++uids; });
  // Files without any UID, such as help.mp3 or low_battery.mp3, are not records.
  if (uids == 0) return result;
  if (namesUsed_ + length + 1 > sizeof(names_)) {
    result.full = true;
    return result;
  }
  size_t offset = namesUsed_;
  memcpy(names_ + offset, name, length + 1);
  forEachToken(name, stem, [&](const char *token, size_t size) {
    if (!isUid(token, size)) { ++result.skipped; return; }
    char uid[Config::UID_CAPACITY];
    for (size_t index = 0; index < size; ++index) uid[index] = static_cast<char>(toupper(static_cast<unsigned char>(token[index])));
    uid[size] = '\0';
    if (find(uid) != nullptr) { ++result.skipped; return; }
    if (count_ == Config::TRACK_INDEX_MAX_TAGS) { ++result.skipped; result.full = true; return; }
    Entry &entry = entries_[count_++];
    memcpy(entry.uid, uid, size + 1);
    entry.name = static_cast<uint16_t>(offset);
    ++result.tags;
  });
  if (result.tags > 0) {
    namesUsed_ += length + 1;
    ++files_;
  }
  return result;
}

const char *TrackIndex::find(const char *uid) const {
  for (size_t index = 0; index < count_; ++index) {
    if (sameUid(entries_[index].uid, uid)) return names_ + entries_[index].name;
  }
  return nullptr;
}
