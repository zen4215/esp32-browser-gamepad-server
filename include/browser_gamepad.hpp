#pragma once

#include <cstdint>

namespace browser_gamepad {

enum class WiFiMode {
  AccessPoint,
  Station,
};

struct Config {
  WiFiMode wifi_mode;
  char *wifi_ssid;
  char *wifi_pass;
  char *hostname;
};

enum class Dpad : uint8_t {
  None = 0,
  Right = 1,
  RightDown = 2,
  Down = 3,
  LeftDown = 4,
  Left = 5,
  LeftUp = 6,
  Up = 7,
  RightUp = 8,
};

struct Data {
  int8_t rstick_x : 8;
  int8_t rstick_y : 8;
  int8_t lstick_x : 8;
  int8_t lstick_y : 8;
  Dpad dpad : 4;
  bool a_pressed : 1;
  bool b_pressed : 1;
  bool x_pressed : 1;
  bool y_pressed : 1;
};

bool begin(Config conf);
void response(uint8_t code);
bool connected();
Data input();

} // namespace browser_gamepad
