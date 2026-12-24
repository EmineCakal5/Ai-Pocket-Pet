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
| 7. GPIO | [40 etiket ve koruma kuralları](pinout.md) kaydedildi. Şema ve süreklilik ölçümü bekleniyor. | BLOCKED |

**Atamaya açık GPIO yok.** Çevre birimine enerji vermeden önce 7. adımı tamamla. Doğrulanan atamalar için tek kaynak `include/hardware/BoardConfig.h` olacak.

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

## 24 Aralık 2026 · Phase 5.2

24 Aralık'ta gelen üç fotoğrafta ESP32-S3-N16R8 kapak yazısı, 40 header etiketi, iki Type-C soketi, FPC ve MicroSD yuvası görüldü. Header'lar lehimsiz, kamera ayrı. [Pin tablosunda](pinout.md) fotoğraf, satıcı iddiası, çip özellikleri ve cihaz ölçümleri ayrı işaretlendi. Kart revizyonu, LED, mikrofon, UART köprüsü, SD ve kamera bağlantıları UNVERIFIED. Ön yüzden anten yukarıdayken sol soketin arka baskısı USB-OTG, sağınki USB-UART.

USB kimliğiyle seçilen COM6'ya kullanıcı onayıyla yükleme yapıldı. Arduino teşhisi v0.2, iki çekirdek, 240 MHz, 16 MiB Flash ve 8 MiB PSRAM bildirdi. 4096 bayt okuma/yazma PASS. Serbest dahili heap 370.340, serbest PSRAM 8.386.295 bayt. 115200 ayarında 3000–18000 ms arasında altı heartbeat görüldü. 15000 ms raporundan kesit aşağıda.

```text
[INFO] System Status : READY
 GPIO CONFIGURATION
[INFO] Board profile : ESP32-S3 N16R8
[INFO] Assigned GPIOs: 0 (UNASSIGNED)
[NOT RUN] Physical GPIO checks (PCB mapping pending)
```

READY işlemci ve bellek kapsamındadır. GPIO taraması, sinyal üretimi ve çevre birimi başlatması yapılmadı.
