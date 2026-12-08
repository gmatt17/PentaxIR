/*
  PentaxIR - TK16 hardware bring-up test

  This is a generic NEC test pattern based on the Lonely-Binary
  TinkerBlock TK16 Arduino example. It is NOT a Pentax command.

  Wiring (Arduino Uno):
    TK16 GND    -> GND
    TK16 VCC    -> 5V
    TK16 NC     -> not connected
    TK16 SIGNAL -> D3

  Library:
    IRremote by shirriff, z3t0 and ArminJo, version 4 or later.

  The NEC address and command below are the vendor example values.
  They are used only to validate the transmitter hardware path.
*/

#include <IRremote.hpp>

constexpr uint8_t IR_TX_PIN = 3;
constexpr uint16_t TEST_ADDRESS = 0x04;
constexpr uint8_t TEST_COMMAND = 0x16;
constexpr uint8_t TEST_REPEATS = 0;

unsigned long lastSendMs = 0;

void sendTestFrame() {
  // On an Uno, serial interrupts can interrupt the software-generated
  // carrier. Finish pending serial output before transmitting.
  Serial.flush();

  IrSender.sendNEC(TEST_ADDRESS, TEST_COMMAND, TEST_REPEATS);
  Serial.println(F("Sent generic NEC test frame"));
}

void setup() {
  Serial.begin(115200);
  IrSender.begin(IR_TX_PIN);

  Serial.println(F("PentaxIR TK16 hardware test"));
  Serial.println(F("Generic NEC only; not a Pentax command."));
  Serial.println(F("Sending one test frame every 2 seconds."));
}

void loop() {
  const unsigned long now = millis();

  if (now - lastSendMs >= 2000UL) {
    sendTestFrame();
    lastSendMs = millis();
  }
}
