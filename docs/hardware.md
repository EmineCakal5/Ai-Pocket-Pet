# Donanım beyanı ve doğrulama kaydı

24 Aralık 2026 · Kart ve bellekler sınandı. PCB revizyonu ve pin şeması bekleniyor. Kamera bağlı değil.

## Satıcı beyanı

| Bileşen | Bildirilen özellik |
| --- | --- |
| İşlemci | ESP32-S3-WROOM-1-N16R8, çift çekirdekli 32 bit Xtensa LX7, 240 MHz |
| Bellek | 16 MB Flash, 8 MB Octal PSRAM |
| Görüntü | OV2640, 2 MP, UXGA 1600×1200 |
| Ses ve depolama | I2S MEMS mikrofon, MicroSD/TF yuvası |
| Elektrik | 3,3 V lojik, 12 bit SAR ADC |
| Bağlantı | UART, SPI, I2C, I2S, USB OTG, SD/MMC |
| Kablosuz | 2,4 GHz Wi-Fi 802.11 b/g/n, BLE 5.0 |
| USB | İki Type-C portu, UART ve OTG |

Planlanan harici bileşenler GC9A01 240×240 SPI ekran, TTP223B dokunma modülü, batarya ve güç yönetimi devresi. Mikrofonun kart üzerinde olup olmadığı da kontrol edilecek.

## Fiziksel test günlüğü

Her satırı bağımsız değerlendir. Test sırasında tarih, kart revizyonu, yazılım sürümü, ölçüm ve günlük dosyasını ilgili satıra ekle.

| Test | Kaydedilecek ölçüm ve başarı ölçütü | Sonuç |
| --- | --- | --- |
| 1. İşlemci | ESP32-S3 QFN56 v0.2, 2 uygulama çekirdeği, 240 MHz, 40 MHz kristal | PASS |
| 2. Flash | JEDEC 20 40 18, Quad SPI, 16.777.216 bayt (16 MiB). Fiziksel kapasite ve yapılandırma eşleşti. | PASS |
| 3. PSRAM | 8.388.608 bayt (8 MiB), serbest 8.386.295 bayt. 4096 bayt ayırma, iki desenle yazma, okuma ve serbest bırakma. | PASS |
| 4. Kamera | Sensör kimliğini oku, modeli belirle, kamerayı başlat, kare yakala ve görüntünün açıldığını kontrol et. Çözünürlük ve bayt sayısını kaydet. | Yapılmadı |
| 5. Mikrofon | I2S örneklerinde sessizlik ve konuşma için RMS ve tepe değerlerini karşılaştır. Sabit veya sürekli kırpılan örnekleri araştır. | Yapılmadı |
| 6. MicroSD | Boş bir test dosyası oluştur, bilinen veri yaz, kapat, yeniden aç ve baytları karşılaştır. Yalnızca oluşturulan dosyayı temizle. | Yapılmadı |
| 7. GPIO | Kesin şemayı kart revizyonuyla eşleştir. Çakışma incelemesinden sonra güvenli adayları tek tek ölç ve kullanılabilir pinleri belgele. | Yapılmadı |

**Kullanılabilir GPIO listesi henüz belirlenmedi.** Çevre birimlerine enerji vermeden veya pin sürmeden önce 7. adımın şema incelemesini tamamla. Flash, PSRAM, kamera, SD, I2S, USB, UART, açılış modu ve hata ayıklama hatlarını kontrol et. Benzer kartların bağlantılarını aktarma. Doğrulanan atamalar ileride yalnızca `include/config/Hardware.hpp` içinde tutulacak.

## 24 Aralık 2026 · Phase 5.1 ölçüm kaydı

esptool 5.7.0 ve USB-Serial/JTAG (303A:1001, bu oturumda COM6) ile kimlik okundu. Phase 5.1 Arduino firmware'i yüklenince ve watchdog reseti sonrasında pySerial ile 115200 ayarında doğrulandı. Serbest dahili, bayt erişimli heap 370.340 bayttı. Test yalnızca 4 KiB örnek kapsar. Güç kesme denenmedi.

```text
[INFO] Chip Revision : v0.2
[INFO] Uptime        : 92 ms
[PASS] CPU configuration
[PASS] Flash configuration
[PASS] PSRAM initialization
[PASS] PSRAM capacity
[PASS] PSRAM allocation (4096 bytes)
[PASS] PSRAM read/write test
[INFO] System Status : READY
[HEARTBEAT] Uptime: 3000 ms
[HEARTBEAT] Uptime: 6000 ms
```
