# Derleme ve yazılım mimarisi

## Phase 5.2 · GPIO planının denetimi

[BoardConfig.h](../include/hardware/BoardConfig.h) kart kısıtlarını ve planlanan hatları tutar. [PinManager.h](../include/hardware/PinManager.h) Arduino kullanmadan doğrular. Böylece donanım soyutlama katmanı (HAL) ile ortak C++ motorları arasındaki sınır korunur. Buradaki iki başlık yapılandırma içindir. Fiziksel erişimi halen yalnızca HardwareDiagnostics yapar. Simülatör donanım durumuna bağlı değildir.

- `constexpr` işlev sabit girdilerle derleme sırasında değerlendirilebilir. `static_assert(validate(BoardConfig::plan) == Result::Ok, ...)` hatalı sabit planı derlemede durdurur. İkinci denetim doğrulama bitene kadar sıfır atamayı zorunlu kılar. `UNASSIGNED` sinyalin numarası yok demektir. `Unverified` geçerli bir GPIO'nun PCB bağlantısının belirsiz olduğunu gösterir.
- `check()` tek isteği, `conflict()` iki sahibi, `validate()` tüm planı denetler. Pin çakışması aynı fiziksel hattı uyumsuz işlevlerin istemesidir. Özel CS ve RESET paylaşılmaz. Paylaşılabilir hatlarda farklı sahiplerin protokol, grup, hat, yön ve GPIO eşleşmesi gerekir. Aynı gruptaki tek saat için iki ayrı GPIO da reddedilir. Testlerde çakışmasız bulunan hat için kart izni ayrıca gerekir.
- Çalışma zamanında `report()` derlenmiş atama sayısını gösterir. `psramFound()` ve tampon deneyi gerçek cihazı sınar. Pin denetleyicisi gerilim, lehim, I2C adresi, SPI zamanlaması veya fiziksel sürekliliği ölçemez. [Etiketler ve doğrulama adımları](pinout.md).

## Phase 5.1 · Firmware ve teşhis akışı

- PlatformIO Windows'ta Xtensa araç zinciriyle ESP32-S3 için çapraz derleme yapar. Flash'a yazma (flashing) sırasında önyükleyici, bölüm tablosu, OTA başlangıç verisi ve uygulama imajı yazılır. Normal açılışta ROM, Flash'taki önyükleyiciyi başlatır. Önyükleyici uygulama bölümünü seçer ve firmware çalışır.
- Kart profili `ARDUINO_USB_MODE=1` sağlar. `ARDUINO_USB_CDC_ON_BOOT=1` ile Arduino `Serial` çıkışı USB-Serial/JTAG üzerinden bilgisayara seri port olarak sunulur. Monitör açılışında RTS ve DTR pasif tutulur.
- `setup()` seri çıkışı başlatır. `HardwareDiagnostics::run()` fiziksel Flash kapasitesini imajın kullandığı boyutla ve 16 MiB hedefiyle karşılaştırır. `psramFound()` başarılıysa harici PSRAM kapasitesini okur. `heap_caps_malloc()` için SPIRAM ve 8BIT koşulları, bayt erişimli harici bellek ister. Dahili SRAM'e düşmek yanlış başarı üretirdi.
- 4096 baytlık tampon iki tamamlayıcı desenle yazılıp okunur. `volatile` gerçek erişimleri korur. Karşılaştırma sonucu ne olursa olsun tampon bırakılır. Bu örnek tüm belleği kapsamaz. `report()` kayıtlı sonuçları ve o andaki serbest alanı bayt olarak verir. 1 KiB = 1024 bayt, 1 MiB = 1024 KiB.
- `loop()` işaretsiz `millis()` farkıyla 3 saniyede bir heartbeat, 15 saniyede bir rapor yollar. Bekleme döngüsü ve tekrar test tahsisi yoktur. Uptime, 64 bit `esp_timer_get_time()` değerinin mikrosaniyeden milisaniyeye çevrilmesiyle elde edilir.
- `src/main.cpp` hedef mimariyi, PSRAM derleme bayrağını ve CPU frekansını derleme sırasında denetler. Bu denetimler karttan veri okumaz.
- `native` ortamı yalnızca core ve engines kaynaklarını Unity testlerine bağlar. Arduino giriş noktası ve hardware kaynakları dışarıda kalır.
- `test/check_config.py` INI dosyasından bölüm tablosunun yolunu okur. Bellek profilini ve CSV'deki adres aralıklarını sınar. Arduino veya Unity gerektirmez.

## Phase 1 · Karakter durumu

`include/core/Mood.hpp` altı ruh halini bir baytlık `enum class` olarak tanımlar. `include/core/Pet.hpp` her karakterin kendi seviyelerini, etkileşim sayısını ve şaşkınlık bilgisini tutar. İlk sürümde ad sabit olarak Emoş, mutluluk 60, enerji 80, sevgi 30 ve sayaç 0 seçildi. Başlangıç hali `IDLE`.

`src/core/Pet.cpp` içindeki `adjustHappiness()`, `adjustEnergy()` ve `adjustAffection()` işaretli değişimi `adjustedLevel()` işlevine iletir. İşlev toplamadan önce kalan aralığı kontrol eder. Böylece büyük artışlar 100'de, azalışlar 0'da durur. `recordInteraction()` yalnızca açıkça çağrıldığında sayacı artırır ve 32 bit üst sınırında durur.

`mood()` her okunduğunda aşağıdaki ilk uygun satırı seçer. Ayrı bir ruh hali kopyası tutulmadığı için seviye değişikliğinden sonra eski bir durum okunamaz.

| Öncelik | Koşul | Sonuç |
| --- | --- | --- |
| 1 | Düşük batarya veya enerji ≤ 20 | SLEEPY |
| 2 | `setSurprised(true)` etkin | SURPRISED |
| 3 | Mutluluk ≤ 30 | SAD |
| 4 | Sevgi ≥ 80 | AFFECTION |
| 5 | Mutluluk ≥ 75 | HAPPY |
| 6 | Diğer durumlar | IDLE |

Örneğin enerji 20 iken şaşkınlık gizlenir. Enerji 21 olunca hâlâ etkinse yeniden görünür. `setSurprised(false)` çağrısı şaşkınlığı sona erdirir. Otomatik süre yönetimi ve olay işleme Phase 2 kapsamındadır.

## Phase 2 · Kişilik ve etkileşim

`include/core/Event.hpp` olay türü ve 32 bit milisaniye zaman damgasını tanımlar. `include/engines/PersonalityEngine.hpp` bir `Pet` referansı ile süreleri ve etkin durumları saklar. Karakter motordan daha uzun süre yaşamalıdır.

`src/engines/PersonalityEngine.cpp` içinde `handle(event)` önce `update(event.atMs)` ile önceki durumun süresini işler, sonra olayı uygular. Olay gelmediğinde de `update(nowMs)` çağrılır. Başlangıç zamanı varsayılan olarak sıfırdır. Aynı saat kaynağından zaman sırasıyla veri ver. Ardışık çağrılar arasında bir tam sayaç turundan az zaman geçtiğinde işaretsiz çıkarma sıfıra dönüşü doğru hesaplar.

| Olay | İlk davranış ayarları |
| --- | --- |
| TOUCH_START, TOUCH_END | 800 ms dolmadan bırakılırsa mutluluk +15, sevgi +5. Başlangıcı olmayan bırakma yok sayılır. |
| LONG_TOUCH | Basılı süre 800 ms'ye ulaştığında mutluluk +20, sevgi +15. Süreyi motor da kontrol eder. Bildirim ve bırakma aynı dokunuşu tekrar saymaz. |
| FACE_DETECTED, FACE_LOST | Yüz ilk göründüğünde mutluluk +15. Yeni ödül için önce yüz kaybolmalıdır. |
| SOUND_DETECTED | Son sesten itibaren 1500 ms şaşkınlık. Ses tek başına ilgi sayılmaz. |
| LOW_BATTERY, BATTERY_RECOVERED | Düşük batarya yüz ifadesini SLEEPY yapar. Düzelince güncel durum görünür. Karakter enerjisi korunur. |

Bir dokunuş veya yeni yüz gelişi etkileşim sayacını bir artırır. Yüz görünürken veya dokunma sürerken ilgisizlik sıfırdır. İkisi de yoksa geçen her tam dakika mutluluğu 5 azaltır. `inactiveMs()` en fazla 32 bit işaretsiz sayaç sınırına kadar artar.

Aynı zamanlı olaylar çağrı sırasıyla işlenir. Öncelik gösterilen ifadeye uygulanır. Düşük batarya veya düşük enerji, şaşkınlıktan önce gelir. Şaşkınlık da normal seviye kurallarından önce gelir. Bu sırada dokunuşlar işlenir ve ses tepkisinin süresi ilerler.

### Dokunma animasyonu

`TouchAnimation.hpp` içindeki `TouchFrame` geçici ifade, göz açıklığı, gülümseme, kalp görünürlüğü ve yükselme oranını taşır. `TouchAnimation.cpp` bu oranları 0–1 aralığında yumuşak geçişlerle hesaplar. `PersonalityEngine` dokunma başladığında `start()`, bittiğinde `release()`, her güncellemede `advance()` çağırır. Çizim için `touchFrame()` okunur.

Gözler başlangıçta %75 açık kalır ve 350 ms içinde kapanırken gülümseme belirir. 800 ms'de geçici AFFECTION ve kalpler etkinleşir. Bırakıldığında gözler mevcut açıklıktan başlayarak 1 saniyede açılır. Kalpler 650 ms'de kaybolur. Gülümseme 3 saniyede söner ve karakterin o anki ifadesi kalır. Kısa dokunuşta kalp çıkmaz. Yeni dokunuş önceki bırakma animasyonunu sonlandırır.

SLEEPY ve SURPRISED dokunma efektini gizlerken zaman ilerlemeye devam eder. Animasyon kişilik değerlerini değiştirmez. SVG örneği uzun dokunuşu gösterir. Fiziksel ekran sürücüsü henüz eklenmedi.

## Phase 3 · Terminal simülatörü

`simulator/run.sh` ortak çekirdeği ve motorları `simulator/main.cpp` ile derler. Çıktı `.pio/build/simulator/emoş` olur. Simülatörün giriş noktası `src/` dışında kaldığından Arduino ve Unity giriş noktalarıyla çakışmaz.

Bir oturum bir `Pet` ve ona bağlı bir `PersonalityEngine` kullanır. `command()` geçerli girdiyi `send()` üzerinden zaman damgalı olaya çevirir. `advance()` sanal zamanı ilerletip `update()` çağırır. `status()` hem `pet_.mood()` hem de `engine_.touchFrame()` değerlerini okur. Dokunma ödülleri ve ruh hali öncelikleri motorun sorumluluğundadır.

Terminal geçen toplam süreyi 64 bit tutar. Motor aynı sayacın alt 32 bitini görür. Tek komut en fazla 4.294.967.295 ms ilerler. Motor her güncellemede uzun dokunma ve şaşkınlık için kalan süreyi geçen süre kadar azaltır. Sayaç sıfıra döndüğünde de süreler doğru işlenir. Ardışık güncellemeler arasındaki süre 2³² ms'den kısa olmalıdır. Hatalı komut saati veya karakteri değiştirmez.

Pil yüzdesi oturum başında 100'dür. %20 ve altı LOW_BATTERY, üstü BATTERY_RECOVERED üretir. Bu eşik yalnızca terminal senaryolarını denemek içindir. Batarya ölçümü ve güç yönetimi ileride ayrı doğrulanacaktır.

## Phase 4 · Yüz animasyonu

`AnimationEngine::render(nowMs, pet.mood(), engine.touchFrame(), renderer)` her çağrıda tek kare üretir. Önce aynı zaman damgasıyla kişilik motorunu güncelle. Animasyon nesnesini kareler arasında koru. İlk çağrı doğrudan seçilen yüzle başlar. Sonraki ruh hali değişimlerinde motor o anki geometriyi kaydedip hedefe 320 ms içinde geçer. Geçiş eğrisi başlangıçta ve bitişte yavaşlar. Geçiş yarıda kesilirse yeni hareket görünür konumdan başlar.

Bir göz kırpma çevrimi 4000 ms sürer. Son 80 + 80 ms içinde gözler kapanıp açılır. Göz yüksekliği hem kırpma hem dokunma katsayısıyla çarpıldığı için dokunma sırasında kapanan gözler kırpmayla açılmaz. Gülümseme ve kalp değerleri kişilik puanlarını değiştirmeden yüze eklenir.

`FaceFrame` merkez, göz uzaklığı, göz yarıçapları, kapak eğrisi, ağız geometrisi, yanak ve kalp değerlerini taşır. Temel çizim alanı 240×240 birimdir. `resize()` kısa kenarı esas alıp yüzü ortalar. Sıfır boyutu reddeder ve önceki boyutu korur. `FaceRenderer::draw()` bu verileri hedefe çizer. Ortak motor ekran tamponu ayırmaz ve donanım sürücüsü çağırmaz.

`simulator/preview.cpp` ilk 24 saniyede altı ifadeyi sırayla seçer. Son 6 saniyede gerçek kişilik motoruna basma ve bırakma olayları verir. 20 ms aralıklarla örneklenen karelerden yalnızca değişenleri `docs/face-frames.js` içine yazar. `docs/face-preview.html` bu kaydı tarayıcıda çizer. Fiziksel ekran sürücüsü Phase 5 kapsamındadır.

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

Planlanan akış **sensör veya terminal → zaman damgalı olay → kişilik motoru → Pet durumu → animasyon motoru → çizim arayüzü** şeklindedir. Simülatör saati dışarıdan ilerletir. Çekirdek GPIO, Arduino, ekran ve depolama başlıklarından bağımsızdır. Süreler işaretsiz sayaç farkıyla hesaplanır.

Henüz TFT_eSPI, ESP-DL veya ayrı FreeRTOS görevleri yok. İlgili aşamada sürüm, bellek ve sürücü uyumluluğunu test etmeden bağımlılık ekleme.
