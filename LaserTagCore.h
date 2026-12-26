#ifndef LASERTAG_CORE_H
#define LASERTAG_CORE_H

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <cstdint>
#include <Preferences.h>
#include <sys/types.h>


String readSerialString();

class LasertagDevice {
private:
    WiFiUDP _udp;

    byte _mac[6];
    uint8_t _id;

    IPAddress _serverIP;
    int _port;

    int _packetCount;

    Preferences preferences;

public:
    LasertagDevice(String serverIP, int port);

    uint8_t getID();

    bool connectWifi();
    void sync(const uint8_t type);

    void sendUDP(const uint8_t event_type, const uint8_t* message, const int messageSize);

    void processUDP();
};

enum LasertagEvent : uint8_t {
    // Out of game events
    SYNC = 0x01,
    // In game events
    SHOOT = 0x11,
    GOT_HIT = 0x12
};

enum LasertagDeviceType : uint8_t {
    PHASER = 0x31,
    VEST = 0x32
};

#endif
