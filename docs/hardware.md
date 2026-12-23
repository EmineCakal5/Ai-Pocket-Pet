# Donanım beyanı ve doğrulama kaydı

23 Aralık 2026 itibarıyla yalnızca derleme profili hazırlandı. Fiziksel olarak doğrulanmış kart özelliği yok. Kart revizyonu, şema ve pin eşlemesi bekleniyor.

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
| 1. İşlemci | Çip kimliği, model, revizyon, çekirdek sayısı ve çalışma frekansını oku. S3, iki çekirdek ve 240 MHz hedefiyle karşılaştır. | Yapılmadı |
| 2. Flash | JEDEC kimliği ve algılanan kapasiteyi al. 16 MiB beklentisini imaj başlığından bağımsız kontrol et. | Yapılmadı |
| 3. PSRAM | Algılanan kapasiteyi 8 MiB ile karşılaştır. Serbest alanı ayrıca kaydet. Harici RAM'de tampon ayır, desen yaz, geri oku, karşılaştır ve serbest bırak. | Yapılmadı |
| 4. Kamera | Sensör kimliğini oku, modeli belirle, kamerayı başlat, kare yakala ve görüntünün açıldığını kontrol et. Çözünürlük ve bayt sayısını kaydet. | Yapılmadı |
| 5. Mikrofon | I2S örneklerinde sessizlik ve konuşma için RMS ve tepe değerlerini karşılaştır. Sabit veya sürekli kırpılan örnekleri araştır. | Yapılmadı |
| 6. MicroSD | Boş bir test dosyası oluştur, bilinen veri yaz, kapat, yeniden aç ve baytları karşılaştır. Yalnızca oluşturulan dosyayı temizle. | Yapılmadı |
| 7. GPIO | Kesin şemayı kart revizyonuyla eşleştir. Çakışma incelemesinden sonra güvenli adayları tek tek ölç ve kullanılabilir pinleri belgele. | Yapılmadı |

**Kullanılabilir GPIO listesi henüz belirlenmedi.** Çevre birimlerine enerji vermeden veya pin sürmeden önce 7. adımın şema incelemesini tamamla. Flash, PSRAM, kamera, SD, I2S, USB, UART, açılış modu ve hata ayıklama hatlarını kontrol et. Benzer kartların bağlantılarını aktarma. Doğrulanan atamalar ileride yalnızca `include/config/Hardware.hpp` içinde tutulacak.
