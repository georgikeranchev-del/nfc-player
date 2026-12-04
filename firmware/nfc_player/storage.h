#pragma once
#include "interfaces.h"
#include "track_index.h"
#include <SPI.h>

class SdStorage : public IStorage {
public:
  SdStorage() : spi_(HSPI) {}
  bool begin() override;
  bool exists(const char *path) override;
  bool findTrack(const char *uid, char *path, size_t capacity) override;
private:
  bool indexTracks();
  SPIClass spi_;
  TrackIndex index_;
};