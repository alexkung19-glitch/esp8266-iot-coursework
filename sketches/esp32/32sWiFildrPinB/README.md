# 32sWiFildrPinB — LDR + NTP 時段判斷 + LINE 通知（ESP32）

- 開發板：ESP32
- 接線腳位：ldrPin=32（以程式碼常數為準，其餘接線待補）
- 需要函式庫：TridentTD_LineNotify、NTPClient

以光敏讀值判斷遮擋/使用狀態，配合 NTP 時間只在設定時段內通知。LINE Notify 已終止服務，通知段需改寫。

使用前把 sketch 中的佔位符（Wi-Fi / token / Apps Script ID）換成自己的設定，不要把真實憑證 commit 進版控。
