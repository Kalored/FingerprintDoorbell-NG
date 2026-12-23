#include "SettingsManager.h"
#include <Crypto.h>

bool SettingsManager::loadWifiSettings()
{
    Preferences preferences;
    if (preferences.begin("wifiSettings", true))
    {
        wifiSettings.ssid = preferences.getString("ssid", String(""));
        wifiSettings.password = preferences.getString("password", String(""));
        wifiSettings.hostname = preferences.getString("hostname", String("FingerprintDoorbell"));
        preferences.end();
        return true;
    }
    else
    {
        return false;
    }
}

bool SettingsManager::loadAppSettings()
{
    Preferences preferences;
    if (preferences.begin("appSettings", true))
    {
        appSettings.webPassword = preferences.getString("webPassword", String(""));
        appSettings.mqttServer = preferences.getString("mqttServer", String(""));
        appSettings.mqttUsername = preferences.getString("mqttUsername", String(""));
        appSettings.mqttPassword = preferences.getString("mqttPassword", String(""));
        appSettings.mqttRootTopic = preferences.getString("mqttRootTopic", String("fingerprintDoorbell"));
        appSettings.haDiscovery = preferences.getBool("haDiscovery", true);
        appSettings.mqttPort = preferences.getUShort("mqttPort", 1883);
        appSettings.mqttClientId = preferences.getString("mqttClientId", String(""));
        appSettings.mqttKeepAlive = preferences.getUShort("mqttKeepAlive", 15);
        appSettings.mqttRetain = preferences.getBool("mqttRetain", false);
        appSettings.mqttPublishLog = preferences.getBool("mqttPubLog", true);
        appSettings.payloadOn = preferences.getString("payloadOn", String("on"));
        appSettings.payloadOff = preferences.getString("payloadOff", String("off"));
        appSettings.topicLwt = preferences.getString("tLwt", String("LWT"));
        appSettings.topicRing = preferences.getString("tRing", String("ring"));
        appSettings.topicMatchId = preferences.getString("tMatchId", String("matchId"));
        appSettings.topicMatchName = preferences.getString("tMatchName", String("matchName"));
        appSettings.topicMatchConfidence = preferences.getString("tMatchConf", String("matchConfidence"));
        appSettings.topicLastLog = preferences.getString("tLastLog", String("lastLogMessage"));
        appSettings.topicIgnoreTouchRing = preferences.getString("tIgnoreRing", String("ignoreTouchRing"));
        appSettings.topicLedRing = preferences.getString("tLedRing", String("ledRing"));
        appSettings.topicOpenDoor = preferences.getString("tOpenDoor", String("openDoor"));
        appSettings.mqttEnroll = preferences.getBool("mqttEnroll", false);
        appSettings.failMax = preferences.getUChar("failMax", 8);
        appSettings.failWindow = preferences.getUShort("failWindow", 120);
        appSettings.lockoutTime = preferences.getUShort("lockoutTime", 300);
        appSettings.ringCooldown = preferences.getUShort("ringCooldown", 0);
        appSettings.nightEnabled = preferences.getBool("nightOn", false);
        appSettings.nightStart = preferences.getUShort("nightStart", 22 * 60);
        appSettings.nightEnd = preferences.getUShort("nightEnd", 6 * 60);
        appSettings.radarEnabled = preferences.getBool("radarOn", false);
        appSettings.radarPin = preferences.getChar("radarPin", 32);
        appSettings.radarActiveHigh = preferences.getBool("radarHigh", true);
        appSettings.radarLedWake = preferences.getBool("radarWake", false);
        appSettings.language = preferences.getString("lang", String("en"));
        appSettings.ignoreTouchRing = preferences.getBool("ignoreRing", false);
        appSettings.ledRingEnabled = preferences.getBool("ledRing", true);
        appSettings.pins.sensorRx = preferences.getChar("pinRx", 16);
        appSettings.pins.sensorTx = preferences.getChar("pinTx", 17);
        appSettings.pins.touchRing = preferences.getChar("pinTouch", 5);
        appSettings.pins.doorbell = preferences.getChar("pinBell", 19);
        appSettings.pins.doorOpener = preferences.getChar("pinOpener", 23);
        appSettings.ntpServer = preferences.getString("ntpServer", String("pool.ntp.org"));
        appSettings.timezone = preferences.getString("timezone", String("CET-1CEST,M3.5.0,M10.5.0/3"));
        appSettings.timezoneName = preferences.getString("tzName", String(""));
        appSettings.sensorPin = preferences.getString("sensorPin", "00000000");
        appSettings.sensorPairingCode = preferences.getString("pairingCode", "");
        appSettings.sensorPairingValid = preferences.getBool("pairingValid", false);
        appSettings.touchRingActiveColor = preferences.getShort("ringActCol", 2);
        appSettings.touchRingActiveSequence = preferences.getShort("ringActSeq", 1);
        appSettings.ignoreRingColor = preferences.getShort("ringIgnCol", 2);
        appSettings.ignoreRingSequence = preferences.getShort("ringIgnSeq", 3);
        appSettings.scanColor = preferences.getShort("scanColor", 1);
        appSettings.matchColor = preferences.getShort("matchColor", 3);
        preferences.end();
        return true;
    }
    else
    {
        return false;
    }
}

void SettingsManager::saveWifiSettings()
{
    Preferences preferences;
    preferences.begin("wifiSettings", false);
    preferences.putString("ssid", wifiSettings.ssid);
    preferences.putString("password", wifiSettings.password);
    preferences.putString("hostname", wifiSettings.hostname);
    preferences.end();
}

void SettingsManager::saveAppSettings()
{
    Preferences preferences;
    preferences.begin("appSettings", false);
    preferences.putString("webPassword", appSettings.webPassword);
    preferences.putString("mqttServer", appSettings.mqttServer);
    preferences.putString("mqttUsername", appSettings.mqttUsername);
    preferences.putString("mqttPassword", appSettings.mqttPassword);
    preferences.putString("mqttRootTopic", appSettings.mqttRootTopic);
    preferences.putBool("haDiscovery", appSettings.haDiscovery);
    preferences.putUShort("mqttPort", appSettings.mqttPort);
    preferences.putString("mqttClientId", appSettings.mqttClientId);
    preferences.putUShort("mqttKeepAlive", appSettings.mqttKeepAlive);
    preferences.putBool("mqttRetain", appSettings.mqttRetain);
    preferences.putBool("mqttPubLog", appSettings.mqttPublishLog);
    preferences.putString("payloadOn", appSettings.payloadOn);
    preferences.putString("payloadOff", appSettings.payloadOff);
    preferences.putString("tLwt", appSettings.topicLwt);
    preferences.putString("tRing", appSettings.topicRing);
    preferences.putString("tMatchId", appSettings.topicMatchId);
    preferences.putString("tMatchName", appSettings.topicMatchName);
    preferences.putString("tMatchConf", appSettings.topicMatchConfidence);
    preferences.putString("tLastLog", appSettings.topicLastLog);
    preferences.putString("tIgnoreRing", appSettings.topicIgnoreTouchRing);
    preferences.putString("tLedRing", appSettings.topicLedRing);
    preferences.putString("tOpenDoor", appSettings.topicOpenDoor);
    preferences.putBool("mqttEnroll", appSettings.mqttEnroll);
    preferences.putUChar("failMax", appSettings.failMax);
    preferences.putUShort("failWindow", appSettings.failWindow);
    preferences.putUShort("lockoutTime", appSettings.lockoutTime);
    preferences.putUShort("ringCooldown", appSettings.ringCooldown);
    preferences.putBool("nightOn", appSettings.nightEnabled);
    preferences.putUShort("nightStart", appSettings.nightStart);
    preferences.putUShort("nightEnd", appSettings.nightEnd);
    preferences.putBool("radarOn", appSettings.radarEnabled);
    preferences.putChar("radarPin", appSettings.radarPin);
    preferences.putBool("radarHigh", appSettings.radarActiveHigh);
    preferences.putBool("radarWake", appSettings.radarLedWake);
    preferences.putString("lang", appSettings.language);
    preferences.putBool("ignoreRing", appSettings.ignoreTouchRing);
    preferences.putBool("ledRing", appSettings.ledRingEnabled);
    preferences.putChar("pinRx", appSettings.pins.sensorRx);
    preferences.putChar("pinTx", appSettings.pins.sensorTx);
    preferences.putChar("pinTouch", appSettings.pins.touchRing);
    preferences.putChar("pinBell", appSettings.pins.doorbell);
    preferences.putChar("pinOpener", appSettings.pins.doorOpener);
    preferences.putString("ntpServer", appSettings.ntpServer);
    preferences.putString("timezone", appSettings.timezone);
    preferences.putString("tzName", appSettings.timezoneName);
    preferences.putString("sensorPin", appSettings.sensorPin);
    preferences.putString("pairingCode", appSettings.sensorPairingCode);
    preferences.putBool("pairingValid", appSettings.sensorPairingValid);
    preferences.putShort("ringActCol", appSettings.touchRingActiveColor);
    preferences.putShort("ringActSeq", appSettings.touchRingActiveSequence);
    preferences.putShort("ringIgnCol", appSettings.ignoreRingColor);
    preferences.putShort("ringIgnSeq", appSettings.ignoreRingSequence);
    preferences.putShort("scanColor", appSettings.scanColor);
    preferences.putShort("matchColor", appSettings.matchColor);
    preferences.end();
}

const WifiSettings &SettingsManager::getWifiSettings()
{
    return wifiSettings;
}

void SettingsManager::saveWifiSettings(WifiSettings newSettings)
{
    wifiSettings = newSettings;
    saveWifiSettings();
}

const AppSettings &SettingsManager::getAppSettings()
{
    return appSettings;
}

void SettingsManager::saveAppSettings(AppSettings newSettings)
{
    appSettings = newSettings;
    saveAppSettings();
}

bool SettingsManager::isWifiConfigured()
{
    if (wifiSettings.ssid.isEmpty() || wifiSettings.password.isEmpty())
        return false;
    else
        return true;
}

bool SettingsManager::deleteAppSettings()
{
    bool rc;
    Preferences preferences;
    rc = preferences.begin("appSettings", false);
    if (rc)
        rc = preferences.clear();
    preferences.end();
    return rc;
}

bool SettingsManager::deleteWifiSettings()
{
    bool rc;
    Preferences preferences;
    rc = preferences.begin("wifiSettings", false);
    if (rc)
        rc = preferences.clear();
    preferences.end();
    return rc;
}

String SettingsManager::generateNewPairingCode()
{

    /* Create a SHA256 hash */
    SHA256 hasher;

    /* Put some unique values as input in our new hash */
    hasher.doUpdate(String(esp_random()).c_str()); // random number
    hasher.doUpdate(String(millis()).c_str());     // time since boot
    hasher.doUpdate(getTimestampString().c_str()); // current time (if NTP is available)
    hasher.doUpdate(appSettings.mqttUsername.c_str());
    hasher.doUpdate(appSettings.mqttPassword.c_str());
    hasher.doUpdate(wifiSettings.ssid.c_str());
    hasher.doUpdate(wifiSettings.password.c_str());

    /* Compute the final hash */
    byte hash[SHA256_SIZE];
    hasher.doFinal(hash);

    // Convert our 32 byte hash to 32 chars long hex string. When converting the entire hash to hex we would need a length of 64 chars.
    // But because we only want a length of 32 we only use the first 16 bytes of the hash. I know this will increase possible collisions,
    // but for detecting a sensor replacement (which is the use-case here) it will still be enough.
    char hexString[33];
    hexString[32] = 0;            // null terminatation byte for converting to string later
    for (byte i = 0; i < 16; i++) // use only the first 16 bytes of hash
    {
        sprintf(&hexString[i * 2], "%02x", hash[i]);
    }

    return String((char *)hexString);
}
