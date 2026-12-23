# Derleme ve yazılım mimarisi

## Phase 0 veri akışı

- `platformio.ini` ortamı seçer. `esp32s3` ortamında Arduino çalışma zamanı bir kez `setup()` çağırır, ardından `loop()` yinelenir. Şimdilik `yield()` işlemciyi zamanlayıcıya bırakır. Uygulama hiçbir çevre birimini başlatmaz.
- `src/main.cpp` hedef mimariyi, PSRAM derleme bayrağını ve CPU frekansını derleme sırasında denetler. Bu denetimler karttan veri okumaz.
- `native` ortamı Arduino giriş dosyasını dışarıda bırakır. `test/test_native/test_main.cpp` içindeki `main()` Unity'yi başlatır. Unity her test için `setUp()`, test işlevi ve `tearDown()` çağrılarını sırayla yapar. Çıkış kodu sonucu PlatformIO'ya iletir.
- `test/check_config.py` INI dosyasından bölüm tablosunun yolunu okur. Bellek profilini ve CSV'deki adres aralıklarını sınar. Arduino veya Unity gerektirmez.

## Hedef profili

[PlatformIO kart profili](https://github.com/platformio/platform-espressif32/blob/v6.12.0/boards/esp32-s3-devkitc-1.json) varsayılan olarak 8 MB Flash ve PSRAM'siz N8 içindir. Aynı S3 işlemcisinin araç zincirini kullanmak için bu profili temel aldık. Derleme çıktısında profil adı N8 olarak kalabilir.

| Seçenek | Gerekçe |
| --- | --- |
| `espressif32@6.12.0`, `framework = arduino` | [Platform paket tanımı](https://github.com/platformio/platform-espressif32/blob/v6.12.0/platform.json) Arduino-ESP32 2.0.17 serisini seçer. |
| `board_build.f_cpu` | 240 MHz hedef saat frekansı |
| `board_upload.flash_size`, `board_build.partitions` | 16 MB imaj ayarı ve buna uygun özel bölüm tablosu |
| `board_build.flash_mode = qio`, `board_build.arduino.memory_type = qio_opi` | [Espressif N16R8 veri sayfasındaki](https://www.espressif.com/sites/default/files/documentation/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf) dört hatlı Flash ve sekiz hatlı PSRAM birleşimi |
| `BOARD_HAS_PSRAM` | Arduino'nun PSRAM desteğini etkinleştirir. 8 MiB beklentisi fiziksel testte ölçülür. PSRAM, Flash bölüm tablosuna girmez. |
| `native@1.2.1`, Unity | Bilgisayarın C++ derleyicisini ve PlatformIO test çerçevesini kullanır. |
| `test_filter`, `test_ignore`, `build_src_filter`, `test_build_src` | Yerel testleri karttan ayırır. Ortak C++ kaynaklarını testlere dahil eder. Donanım sürücüleri eklendiğinde kaynak filtresini daralt. |

## Flash yerleşimi

`partitions.csv` başlangıçta 36 KiB alanı önyükleme ve bölüm tablosu için boş bırakır. [Espressif bölüm kurallarına](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-guides/partition-tables.html) göre uygulamalar 64 KiB sınırında başlar.

| Bölüm | Başlangıç | Boyut | Planlanan kullanım |
| --- | --- | --- | --- |
| nvs | 0x9000 | 20 KiB | Küçük kalıcı ayarlar ve kişilik |
| otadata | 0xE000 | 8 KiB | Önyükleyicinin uygulama seçimi |
| app0 | 0x10000 | 6 MiB | İlk uygulama |
| app1 | 0x610000 | 6 MiB | İleride ikinci yazılım imajı |
| spiffs | 0xC10000 | 4032 KiB | Gelecekteki görsel veya model dosyaları |

İki eşit yuva ileride güncelleme olanağı bırakır. Tek imajın sınırı 6 MiB olur. OTA, dosya sistemi ve kalıcılık kodu eklenmedi. Model boyutu belli olunca bu dağılımı yeniden değerlendir.

## Sonraki aşamaların sınırları

Planlanan akış **sensör veya terminal → zaman damgalı olay → kişilik motoru → Pet durumu → animasyon motoru → çizim arayüzü** şeklindedir. Simülatör saati dışarıdan ilerletecek. Çekirdek GPIO, Arduino, ekran ve depolama başlıklarını içermeyecek. Süreler işaretsiz sayaç farkıyla hesaplanacak.

Henüz TFT_eSPI, ESP-DL veya ayrı FreeRTOS görevleri yok. İlgili aşamada sürüm, bellek ve sürücü uyumluluğunu test etmeden bağımlılık ekleme.
