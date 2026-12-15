# ESP8266 / ESP32 IoT 課程作業整理

大學時期（2024 年）IoT 課程的實習作業整理，記錄從 Wi-Fi 連線、網頁控制、感測器讀取，到雲端上傳（Google Sheets）與訊息通知（LINE Notify）的學習過程，後期並延伸到 ESP32 版本。

> 本 repo 只收錄自己寫的 Arduino sketch（.ino）與文件。原始的實習報告（docx）、簡報（pptx）與第三方函式庫壓縮檔未上傳，清單見 [docs/reports-index.md](docs/reports-index.md)。
> 所有 Wi-Fi 帳密、LINE Notify token、Google Apps Script ID 都已移除並改為佔位符，使用前請換成自己的設定，**不要把真實密碼或 token commit 進版控**。

## 學習路徑

1. **基礎輸出**：LED 呼吸燈（`20240301`）
2. **Wi-Fi 連線與網頁控制**：掃描網路（`WIFIScan`）、用網頁開關 LED（`sketch_mar08a`、`test`、`8266WiFILED_2`）
3. **感測器讀取 + 網頁顯示**：DHT 溫濕度、可變電阻（VR）、超音波測距、LDR 光敏
4. **雲端與通知**：溫濕度/超音波/紅外線資料上傳 Google Sheets、LINE Notify 推播
5. **ESP32 版本**：LDR 遮擋偵測、NTP 時段判斷使用狀態、LINE 通知（`32s*` 系列）

## 作業索引

日期以原始檔案修改時間為準。

| 日期 | 作業 | 開發板 | 主題 | 主要函式庫 | 備註 |
|---|---|---|---|---|---|
| 2024-03-01 | [20240301](sketches/esp8266/20240301/20240301.ino) | ESP8266 | LED 呼吸燈（analogWrite） | — | LED 接 D1；無 Wi-Fi |
| 2024-03-01 | [WIFIScan](sketches/esp8266/WIFIScan/WIFIScan.ino) | ESP8266 | Wi-Fi 網路掃描（SSID/頻道/RSSI/加密） | ESP8266WiFi（核心） |  |
| 2024-03-08 | [sketch_mar08a](sketches/esp8266/sketch_mar08a/sketch_mar08a.ino) | ESP8266 | Wi-Fi 網頁控制內建 LED | ESP8266WiFi（核心） | LED_BUILTIN |
| 2024-03-15 | [test](sketches/esp8266/test/test.ino) | ESP8266 | Wi-Fi 網頁控制 3 顆 LED | ESP8266WiFi（核心） | LED 腳位 14/16/6；GPIO6 為 flash 腳位，實作需留意 |
| 2024-03-29 | [8266WiFiDHT](sketches/esp8266/8266WiFiDHT/8266WiFiDHT.ino) | ESP8266 | DHT 溫濕度網頁顯示 | DHT sensor library | DHTPIN=2 |
| 2024-03-29 | [sketch_mar29a](sketches/esp8266/sketch_mar29a/sketch_mar29a.ino) | ESP8266 | DHT 溫濕度網頁顯示 | DHT sensor library | DHTPIN=2；與 8266WiFiDHT 相近版本 |
| 2024-04-19 | [8266WiFILED_2](sketches/esp8266/8266WiFILED_2/8266WiFILED_2.ino) | ESP8266 | Wi-Fi 網頁控制 2 顆 LED | ESP8266WiFi（核心） | LED 腳位 5/16 |
| 2024-04-26 | [8266WiFiLINE](sketches/esp8266/8266WiFiLINE/8266WiFiLINE.ino) | ESP8266 | LINE Notify 通知測試 | TridentTD_LineNotify |  |
| 2024-04-26 | [8266_ultrasonic](sketches/esp8266/8266_ultrasonic/8266_ultrasonic.ino) | ESP8266 | 超音波測距網頁顯示 | ESP8266WiFi（核心） | Trig=0、Echo=2 |
| 2024-05-10 | [8266Google_Sheet](sketches/esp8266/8266Google_Sheet/8266Google_Sheet.ino) | ESP8266 | DHT 溫濕度上傳 Google Sheets | DHT sensor library | DHTPin=14；Apps Script 以 GAS_ID 指定 |
| 2024-05-24 | [8266_ultrasonic_sheets](sketches/esp8266/8266_ultrasonic_sheets/8266_ultrasonic_sheets.ino) | ESP8266 | 超音波測距上傳 Sheets + LINE 通知 | TRIGGER_WIFI、TRIGGER_GOOGLESHEETS、TridentTD_LineNotify | Trig=0、Echo=2；程式未呼叫 LINE.setToken，通知可能無法送出 |
| 2024-05-31 | [8266_infrared_sheets](sketches/esp8266/8266_infrared_sheets/8266_infrared_sheets.ino) | ESP8266 | 紅外線障礙偵測上傳 Sheets + LINE 通知 | TRIGGER_WIFI、TRIGGER_GOOGLESHEETS、TridentTD_LineNotify | 障礙感測腳位 16 |
| 2024-06-19 | [8266WiFildrPin](sketches/esp32/8266WiFildrPin/8266WiFildrPin.ino) | ESP32 | LDR 光敏讀值網頁顯示 | WiFi（核心） | 檔名含 8266，但用 WiFi.h 且 ldrPin=32（ESP8266 無此 ADC 腳位），歸 ESP32 |
| 2024-06-19 | [WiFildrPin](sketches/esp32/WiFildrPin/WiFildrPin.ino) | ESP32 | LDR 光敏電阻讀值（Serial） | WiFi（核心） | ldrPin=32；用 WiFi.h 故歸 ESP32 |
| 2024-06-20 | [8266WiFiVR](sketches/esp8266/8266WiFiVR/8266WiFiVR.ino) | ESP8266 | 可變電阻（VR）讀值網頁顯示 | ESP8266WiFi（核心） | VR 接 A0 |
| 2024-08-02 | [32sWiFildrPinB](sketches/esp32/32sWiFildrPinB/32sWiFildrPinB.ino) | ESP32 | LDR + NTP 時段判斷使用狀態 + LINE 通知 | TridentTD_LineNotify、NTPClient | ldrPin=32 |
| 2024-09-19 | [32sWiFildrPinC](sketches/esp32/32sWiFildrPinC/32sWiFildrPinC.ino) | ESP32 | LDR 光敏 + LED 控制（無網路） | —（Arduino.h） | ldrPin=32、ledPin=2；無 Wi-Fi include，依 32s 前綴與腳位歸 ESP32 |
| 2024-10-11 | [32sWiFildrPin_Sheet](sketches/esp32/32sWiFildrPin_Sheet/32sWiFildrPin_Sheet.ino) | ESP32 | LDR + Sheets 上傳（未完成） | TridentTD_LineNotify | loop 為空、ON_Board_LED/client 未定義，屬未完成草稿 |
| 2024-10-11 | [32sWifiLINE](sketches/esp32/32sWifiLINE/32sWifiLINE.ino) | ESP32 | LINE Notify 通知測試 | TridentTD_LineNotify |  |
| 2024-10-17 | [32sWiFildrPin](sketches/esp32/32sWiFildrPin/32sWiFildrPin.ino) | ESP32 | LDR 遮擋偵測 + LINE 通知 | TridentTD_LineNotify | ldrPin=32 |

歸類說明：依 include 與腳位判斷開發板。`WiFildrPin`、`8266WiFildrPin` 雖檔名未標或含 8266，但使用 `WiFi.h` 且 LDR 接 GPIO32，歸為 ESP32；`20240301` 無 Wi-Fi include，依註解（LED 接 ESP8266 D1）歸 ESP8266；`32sWiFildrPinC` 無 Wi-Fi，依 32s 前綴與 GPIO32/2 歸 ESP32。

## 使用方式

1. 安裝 Arduino IDE，並在「開發板管理員」安裝 ESP8266 / ESP32 開發板套件，依作業選擇對應開發板（例如 NodeMCU / Wemos D1 mini / ESP32 Dev Module）。
2. 依索引表安裝需要的函式庫（見下）。
3. 打開 sketch，把佔位符換成自己的設定：
   - `YOUR_WIFI_SSID` / `YOUR_WIFI_PASSWORD`：Wi-Fi 名稱與密碼
   - `YOUR_LINE_NOTIFY_TOKEN`：LINE Notify token（見下方終止服務提醒）
   - `YOUR_GOOGLE_APPS_SCRIPT_ID`：Google Apps Script 部署 ID（Sheets 上傳用）
4. 依各 sketch 註解與索引備註接線（腳位以程式碼常數為準），上傳後開 Serial Monitor（多數為 115200）看 IP 與讀值。

## 第三方函式庫（未隨附，需自行安裝）

| 函式庫 | 用途 | 出現在 |
|---|---|---|
| DHT sensor library（Adafruit）+ Adafruit Unified Sensor | DHT 溫濕度感測 | 8266WiFiDHT、sketch_mar29a、8266Google_Sheet |
| TridentTD_LineNotify | LINE Notify 推播 | 8266WiFiLINE、32sWifiLINE、32sWiFildrPin 系列、Sheets 系列 |
| NTPClient | 網路校時、時段判斷 | 32sWiFildrPinB |
| TRIGGER_WIFI / TRIGGER_GOOGLESHEETS | Wi-Fi 連線與 Google Sheets 上傳封裝 | 8266_ultrasonic_sheets、8266_infrared_sheets |

原始資料夾中附帶的 Adafruit Sensor、DHT 函式庫與範例壓縮檔未重複上傳，請從 Arduino 函式庫管理員或官方 GitHub 取得。

## 安全與服務提醒

- 不要把真實 Wi-Fi 密碼、token、Apps Script ID 寫死後公開上傳；本 repo 已全數改為佔位符。
- **LINE Notify 已於 2025-03-31 終止服務**：含 LINE Notify 的作業目前無法直接運作，需改用其他通知方式（例如 LINE Messaging API、Telegram Bot、Discord Webhook 等）並改寫通知段落。
- Google Sheets 上傳使用 Apps Script Web App，部署時注意存取權限設定，避免公開可寫入的端點被濫用。

## 與碩士論文的關聯

這批作業是 IoT 基礎能力的累積：感測器讀取、Wi-Fi 連線、網頁/雲端資料呈現。碩士論文的 ESP32 靜電計延續同一條路線——類比感測前端 + ESP32 ADC 取樣 + MQTT 即時監控網頁——差別在於量測對象換成靜電場、加入校正換算與 OLED 本地顯示。

## 依主題拆分的 repo

本 repo 為總覽索引，程式已依主題拆分至以下 repo（內容相同，去敏版本）：

- [esp8266-wifi-led-control](https://github.com/alexkung19-glitch/esp8266-wifi-led-control)：Wi-Fi 掃描與網頁控制 LED（5 支）
- [esp8266-sensor-web](https://github.com/alexkung19-glitch/esp8266-sensor-web)：DHT、可變電阻、超音波感測器網頁顯示（4 支）
- [esp8266-google-sheets](https://github.com/alexkung19-glitch/esp8266-google-sheets)：感測資料上傳 Google Sheets（3 支）
- [esp8266-line-notify](https://github.com/alexkung19-glitch/esp8266-line-notify)：LINE Notify 通知（1 支）
- [esp32-ldr-line-notify](https://github.com/alexkung19-glitch/esp32-ldr-line-notify)：ESP32 光敏電阻與 LINE Notify（7 支）
