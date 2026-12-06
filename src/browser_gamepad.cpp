#include "browser_gamepad.hpp"

#include <AsyncWebSocket.h>
#include <ESPmDNS.h>
#include <LittleFS.h>
#include <WiFi.h>

namespace {

constexpr uint16_t SERVER_PORT = 80;
constexpr char *SOCKET_PATH = "/gamepad-server";
constexpr uint8_t DATA_QUEUE_TIMEOUT_MS = 20;

AsyncWebServer server(SERVER_PORT);
AsyncWebSocket socket(SOCKET_PATH);

volatile bool connected_flag = false;
QueueHandle_t data_queue;

void websocket_event_handler(AsyncWebSocket *ws_server,
                             AsyncWebSocketClient *client, AwsEventType type,
                             void *arg, uint8_t *data, size_t len);
void websocket_data_handler(void *arg, uint8_t *data, size_t len);

} // namespace

bool browser_gamepad::begin(Config conf) {
  if (!WiFi.mode(conf.wifi_mode == WiFiMode::AccessPoint ? WIFI_MODE_AP
                                                         : WIFI_MODE_STA)) {
    return false;
  }

  switch (conf.wifi_mode) {
  case WiFiMode::AccessPoint:
    if (!WiFi.softAP(conf.wifi_ssid, conf.wifi_pass)) {
      return false;
    }

    if (!LittleFS.begin(false)) {
      return false;
    }

    server.serveStatic("/ui", LittleFS, "/").setDefaultFile("ui.html");
    break;

  case WiFiMode::Station:
    if (WiFi.begin(conf.wifi_ssid, conf.wifi_pass) == WL_CONNECT_FAILED) {
      return false;
    }
    break;
  }

  socket.onEvent(websocket_event_handler);

  server.addHandler(&socket);
  server.begin();

  if (!MDNS.begin(conf.hostname)) {
    return false;
  }

  data_queue = xQueueCreate(1, sizeof(Data));

  return true;
}

void browser_gamepad::response(uint8_t code) {
  using buffer_t = std::vector<uint8_t>;

  static AsyncWebSocketSharedBuffer buffer =
      std::make_shared<buffer_t>(buffer_t(1));

  (*buffer).at(0) = code;
  socket.binaryAll(buffer);
}

bool browser_gamepad::connected() { return connected_flag; }

browser_gamepad::Data browser_gamepad::input() {
  Data last_data;

  xQueuePeek(data_queue, &last_data, pdMS_TO_TICKS(DATA_QUEUE_TIMEOUT_MS));

  return last_data;
}

namespace {

void websocket_event_handler(AsyncWebSocket *ws_server,
                             AsyncWebSocketClient *client, AwsEventType type,
                             void *arg, uint8_t *data, size_t len) {
  switch (type) {
  case WS_EVT_CONNECT:
    connected_flag = true;
    break;

  case WS_EVT_DISCONNECT:
    connected_flag = false;
    break;

  case WS_EVT_DATA:
    websocket_data_handler(arg, data, len);
    break;

  default:
    break;
  }
}

void websocket_data_handler(void *arg, uint8_t *data, size_t len) {
  const AwsFrameInfo *info = static_cast<AwsFrameInfo *>(arg);

  if (!(info->final and info->index == 0 and info->len == 5 and
        info->opcode == WS_BINARY)) {
    return;
  }

  browser_gamepad::Data received_data;
  memcpy(&received_data, data, sizeof(browser_gamepad::Data));

  xQueueOverwrite(data_queue, &received_data);
}

} // namespace
