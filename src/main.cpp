#include <Arduino.h>

#include "greeting.h"

#ifndef PROJECT_NAME
#define PROJECT_NAME "ESP32-Template"
#endif
#ifndef PROJECT_VERSION
#define PROJECT_VERSION "0.0.0"
#endif

namespace {
constexpr unsigned long SERIAL_BAUD_RATE = 115200;
constexpr size_t MESSAGE_CAPACITY = 64;
} // namespace

void setup() {
	Serial.begin(SERIAL_BAUD_RATE);

	char message[MESSAGE_CAPACITY];
	greeting_format(message, sizeof message, "LilyGO");

	Serial.printf("%s %s\n", PROJECT_NAME, PROJECT_VERSION);
	Serial.println(message);
}

void loop() {
	// Add recurring firmware work here.
}
