# esp32-browser-gamepad-server

ESP32でスマートフォンのブラウザからゲームパッドっぽい操作を受け取ります。

## Usage

### browser_gamepad::Config;

#### browser_gamepad::WiFiMode wifi_mode;

- `AccessPoint`: ESP32をアクセスポイントとし、wifi_ssidをSSID、wifi_passをパスワードとして使用したアクセスポイントとして公開します。
- `Station`: 既にあるWiFiにアクセスします。wifi_ssidをSSID、wifi_passをパスワードとして使用してアクセスポイントに接続します。

#### char *wifi_ssid;

公開又は接続するアクセスポイントのSSID。

#### char *wifi_pass

公開又は接続するアクセスポイントのパスワード。

#### char *hostname

ESP32にアクセスするためのESP32の名前。

### bool browser_gamepad::begin(Config conf);

サーバの稼働を開始します。

### void browser_gamepad::response(uint8_t code);

8bitのコードをUI側に表示します。8bitを2bit区切りで、0~3が消灯、赤、青、緑に対応します。

### bool browser_gamepad::connected();

UIが接続されているかを返します。

### browser_gamepad::Data browser_gamepad::input();

最新の入力を返します。

### APでの利用

APで利用する際、LittleFSに格納したhtmlを配信します。`projectroot/data/`に[こちら](https://github.com/zen4215/esp32-browser-gamepad-ui)からビルドした`ui.html`を配置して`Upload Filesystem Image`を実行してください。

## Acknowledgement

This software uses OSS. I gratefully acknowledge the contributions of their respective authors and communities.

- [ESPAsyncWebServer](https://esp32async.github.io/ESPAsyncWebServer/)
- [arduino-esp32](https://github.com/espressif/arduino-esp32/tree/master)
- [FreeRTOS](https://rtai.freertos.org/)
