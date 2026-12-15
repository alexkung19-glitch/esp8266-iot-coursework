# 8266Google_Sheet — DHT 溫濕度上傳 Google Sheets

- 開發板：ESP8266
- 接線腳位：DHTPin=14（DHT 型號以程式碼定義為準）（以程式碼常數為準，其餘接線待補）
- 需要函式庫：DHT sensor library、WiFiClientSecure（核心）

每隔一段時間讀溫濕度，組 URL 呼叫 Apps Script 寫入 Sheets。`GAS_ID` 已改佔位符。

使用前把 sketch 中的佔位符（Wi-Fi / token / Apps Script ID）換成自己的設定，不要把真實憑證 commit 進版控。
