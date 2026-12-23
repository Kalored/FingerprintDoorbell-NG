#ifndef FINGERPRINTMANAGER_H
#define FINGERPRINTMANAGER_H

#include <Adafruit_Fingerprint.h>
#include <Preferences.h>
#include "global.h"

#define mySerial Serial2

#define FINGERPRINT_WRITENOTEPAD 0x18 // Write Notepad on sensor
#define FINGERPRINT_READNOTEPAD 0x19  // Read Notepad from sensor

/*
  By using the touch ring as an additional input to the image sensor the sensitivity is much higher for door bell ring events. Unfortunately
  we cannot differ between touches on the ring by fingers or rain drops, so rain on the ring will cause false alarms.
*/

enum class ScanResult
{
  noFinger,
  matchFound,
  noMatchFound,
  error
};
enum class EnrollResult
{
  ok,
  error
};

struct Match
{
  ScanResult scanResult = ScanResult::noFinger;
  uint16_t matchId = 0;
  String matchName = "unknown";
  uint16_t matchConfidence = 0;
  uint8_t returnCode = 0;
};

struct NewFinger
{
  EnrollResult enrollResult = EnrollResult::error;
  uint8_t returnCode = 0;
};

class FingerprintManager
{
private:
  Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);
  bool lastTouchState = false;
  String fingerList[201];
  int fingerCountOnSensor = 0;
  bool ignoreTouchRing = false; // set to true when the sensor is usually exposed to rain to avoid false ring events. Can also be set conditional by a rain sensor over MQTT
  bool lastIgnoreTouchRing = false;
  bool ledRingEnabled = true;     // can be switched off by MQTT, feedback while scanning/enrolling is still shown
  bool ledRingSuppressed = false; // idle LED off because of night mode or radar (nobody near the door)
  bool lockedOut = false;         // too many failed attempts, LED ring shows red

  void updateTouchState(bool touched);
  bool isRingTouched();
  void loadFingerListFromPrefs();
  void disconnect();
  uint8_t writeNotepad(uint8_t pageNumber, const char *text, uint8_t length);
  uint8_t readNotepad(uint8_t pageNumber, char *text, uint8_t length);

  // raw packet functions, the Adafruit library only supports packets with up to 64 bytes payload (data packets have up to 256)
  void flushInput();
  void writeRawPacket(uint8_t type, const uint8_t *payload, uint16_t length);
  int readRawPacket(uint8_t *payload, uint16_t maxLength, uint16_t &length, uint32_t timeoutMs);

  // GPIOs, set with setPins() before connect(); defaults are the original wiring
  int8_t touchRingPin = 5;  // touch/wakeup pin connected to fingerprint sensor
  int8_t sensorRxPin = 16;  // ESP32 RX = TX of the sensor
  int8_t sensorTxPin = 17;  // ESP32 TX = RX of the sensor
  void startSerial(bool waitForSensorBoot);

  uint8_t touchRingActiveColor = 2;
  uint8_t touchRingActiveSequence = 1;
  uint8_t ignoreRingColor = FINGERPRINT_LED_BLUE; // idle light while the touch ring is ignored
  uint8_t ignoreRingSequence = FINGERPRINT_LED_ON;
  uint8_t scanColor = 1;
  uint8_t matchColor = 2;

public:
  bool connected;
  void setPins(int8_t rx, int8_t tx, int8_t touchRing); // call before connect()
  bool connect(bool quick = false); // quick: only one attempt, no 5s wait (used for reconnecting while running)
  bool ping();                      // checks if the sensor answers (does not change "connected")
  void markDisconnected();
  void restartSerial(); // closes and reopens the sensor UART
  Match scanFingerprint();
  NewFinger enrollFinger(int id, String name);
  void deleteFinger(int id);
  void renameFinger(int id, String newName);
  String getFingerListAsHtmlOptionList();
  void setIgnoreTouchRing(bool state);
  bool getIgnoreTouchRing();
  void setLedRingEnabled(bool state);
  bool getLedRingEnabled();
  void setLedRingSuppressed(bool state);
  void setLockout(bool state);
  void showAccessDenied();
  bool hasFinger(int id);
  String getFingerName(int id);
  int getFingerCount();
  uint16_t getCapacity();
  bool isFingerOnSensor();
  void setLedRingError();
  void setLedRingWifiConfig();
  void setLedRingReady();
  bool getRingPinTouched(); // raw state of the touch ring wake-up pin (LOW = touched), for diagnosis
  // how the LED ring should look right now (color 1-7, sequence 1 breathing / 2 blinking / 3 on / 4 off) and why
  void getRingState(uint8_t &color, uint8_t &sequence, String &reason);
  String getPairingCode();
  bool setPairingCode(String pairingCode);

  void configTouchRingActive(uint8_t color, uint8_t sequence, uint8_t scanColor, uint8_t matchColor, uint8_t ignoreColor, uint8_t ignoreSequence);
  bool deleteAll();

  // template transfer for backup/restore
  bool readIndexTable(bool *occupied, uint16_t slots);
  int readTemplate(uint16_t id, uint8_t *buffer, size_t bufferSize); // returns template size or -1
  bool writeTemplate(uint16_t id, const uint8_t *data, size_t length);
  void setFingerName(int id, const String &name); // stores the name for an existing template (prefs + list)
};

#endif