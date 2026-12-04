#pragma once
#include "interfaces.h"

// Searching is appended so the numbers printed for existing states stay unchanged.
enum class PlayerState { BootSD, BootNfc, BootReady, Idle, MotorRamp, Playing, TagPaused, BatteryWarning, Help, WaitRelease, Sleeping, Fault, Searching };

class Player {
public:
  Player(IPower &power, IMotor &motor, ILeds &leds, IAudio &audio,
         INfc &nfc, IStorage &storage, IEncoder &encoder, IRecordSwitch &record)
    : Power(power), Motor(motor), Leds(leds), Audio(audio), Nfc(nfc), Storage(storage), Encoder(encoder),
      Record(record) {}
  void begin(uint32_t now);
  void tick(uint32_t now);
  PlayerState state() const { return state_; }
  const char *error() const { return error_; }
  uint8_t volume() const { return volume_; }
  uint8_t completedPlays() const { return plays_; }
private:
  void button(uint32_t now);
  void helpButton(uint32_t now);
  void requestHelp(uint32_t now);
  void requestSleep(uint32_t now);
  void sleep(bool allowButtonWake = true, bool allowChargerWake = false);
  bool batteryLow(uint32_t now);
  void sleepForBattery(uint32_t now);
  void checkPlaybackBattery(uint32_t now);
  void checkRecovery(uint32_t now);
  void playBatteryWarning(uint32_t now);
  void stopTrack(uint32_t now, LedMode mode);
  void startTrack(uint32_t now);
  void recordSwitch(uint32_t now);
  void recordPlaced(uint32_t now);
  void recordLifted(uint32_t now);
  void tagFound(uint32_t now);
  void fail(const char *message, uint32_t now);
  IPower &Power;
  IMotor &Motor;
  ILeds &Leds;
  IAudio &Audio;
  INfc &Nfc;
  IStorage &Storage;
  IEncoder &Encoder;
  IRecordSwitch &Record;
  PlayerState state_ = PlayerState::BootSD;
  const char *error_ = "";
  uint32_t bootAt_ = 0, lastActivity_ = 0, buttonChanged_ = 0, pressedAt_ = 0, tagPausedAt_ = 0;
  uint32_t lowBatteryAt_ = 0;
  uint32_t softBatteryAt_ = 0, warningAt_ = 0, recoverAt_ = 0, helpAt_ = 0, helpChanged_ = 0;
  uint32_t recordChanged_ = 0, searchAt_ = 0;
  bool buttonRaw_ = false, buttonStable_ = false, buttonArmed_ = true;
  bool lowBatteryPending_ = false;
  bool softBatteryPending_ = false, recoverPending_ = false, resumePending_ = false;
  bool helpRaw_ = false, helpStable_ = false;
  bool recordRaw_ = false, recordStable_ = false;
  uint8_t volume_ = Config::INITIAL_VOLUME, plays_ = 0;
  // uid_ is the current song's tag; tagUid_ is the reader's latest report, used only while searching.
  char uid_[Config::UID_CAPACITY] = {};
  char pausedUid_[Config::UID_CAPACITY] = {};
  char tagUid_[Config::UID_CAPACITY] = {};
  char path_[Config::TRACK_PATH_CAPACITY] = {};
};