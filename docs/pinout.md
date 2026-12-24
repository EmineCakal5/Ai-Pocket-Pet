# Emoş · ESP32-S3 N16R8 pin haritası

**24 Aralık 2026 · Dış bağlantı için onaylı GPIO sayısı 0.** Bu envanter kablolama talimatı değildir. [Robo90 R006814](https://www.robo90.com/esp32-s3-n16r8-ov2640-kamerali-gelistirme-karti) ürün açıklamasında PCB revizyonuna ait bağlantı şeması yok. Araştırmada bu kartla eşleştirilebilen üretici şeması bulunamadı. Çip revizyonu v0.2 PCB sürümünü tanımlamaz. PlatformIO DevKitC-1 profili yalnızca derleme için kullanılıyor.

## Ön yüz ve kanıt düzeyleri

Anten yukarıda, USB soketleri aşağıda. L sol, R sağ. Sıra numaraları bu belgenin konumlarıdır. 24 Aralık'ta iletilen ön yüz, arka yüz ve parça fotoğrafları incelendi. Ön yüzdeki iki sıra, aktarılan 40 etiketle eşleşiyor.

```text
       ANTEN
01  3V3 ┃     ┃ TX
02   EN ┃     ┃ RX
03    4 ┃     ┃ 1
04    5 ┃     ┃ 2
05    6 ┃     ┃ 42
06    7 ┃     ┃ 41
07   15 ┃     ┃ 40
08   16 ┃     ┃ 39
09   17 ┃     ┃ 38
10   18 ┃     ┃ 37
11    8 ┃     ┃ 36
12    3 ┃     ┃ 35
13   46 ┃     ┃ 0
14    9 ┃     ┃ 45
15   10 ┃     ┃ 48
16   11 ┃     ┃ 47
17   12 ┃     ┃ 21
18   13 ┃     ┃ 20
19   14 ┃     ┃ 19
20   5V ┃     ┃ GND
    OTG     UART
```

- **E** ön yüz fotoğrafında görülen etiket. **?** kart bağlantısı belirsiz. TX/RX için sayılar varsayılan UART0 işlevini gösterir, header eşlemesi bekliyor.
- **Ç** [S3 veri sayfası, IO MUX, strapping ve DC özellikleri](https://documentation.espressif.com/esp32-s3_datasheet_en.pdf) ve [GPIO tablosu](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/peripherals/gpio.html). **M** [WROOM-1/1U Tablo 3-1 ve dipnot b](https://documentation.espressif.com/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf). Modülün pin sıra numarası header sırasından bağımsızdır.
- **D** [Phase 5.1 cihaz ölçümü](hardware.md) ile işlev çalıştı. Header ucuna kadar süreklilik ölçülmedi. Koru = projede ayrılmış, Bekle = UNVERIFIED. İkisi de atamaya kapalı.
- G/Ç dijital giriş ve çıkış, ADC birim/kanal, alternatif sütunu seçilmiş çip işlevleridir. Evet* yalnızca [LEDC](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/peripherals/ledc.html) yönlendirme kabiliyetidir. Ayrılmış hatta PWM uygulanmaz. Tablodaki tüm sayısal GPIO'lar için 3,3 V lojik kuralı geçerlidir.

| Konum | Etiket | GPIO | Tür | Yön | Alternatif | ADC | PWM | Dahili işlev ve kısıt | Durum | Kanıt |
|---|---|---|---|---|---|---|---|---|---|---|
| L01 | 3V3 | — | Besleme | — | — | — | — | Güç yolu ölçülmedi | GPIO dışı | E |
| L02 | EN | — | Etkinleştirme | Giriş | — | — | — | Reset hattı olası, boşta bırakma | GPIO dışı | E |
| L03 | 4 | 4 | Genel | G/Ç | TOUCH4 | 1/3 | Evet* | PCB izi bilinmiyor | Bekle | EÇ? |
| L04 | 5 | 5 | Genel | G/Ç | TOUCH5 | 1/4 | Evet* | PCB izi bilinmiyor | Bekle | EÇ? |
| L05 | 6 | 6 | Genel | G/Ç | TOUCH6 | 1/5 | Evet* | PCB izi bilinmiyor | Bekle | EÇ? |
| L06 | 7 | 7 | Genel | G/Ç | TOUCH7 | 1/6 | Evet* | PCB izi bilinmiyor | Bekle | EÇ? |
| L07 | 15 | 15 | Genel | G/Ç | U0RTS/XTAL32K_P | 2/4 | Evet* | PCB izi bilinmiyor | Bekle | EÇ? |
| L08 | 16 | 16 | Genel | G/Ç | U0CTS/XTAL32K_N | 2/5 | Evet* | PCB izi bilinmiyor | Bekle | EÇ? |
| L09 | 17 | 17 | Genel | G/Ç | U1TXD | 2/6 | Evet* | PCB izi bilinmiyor | Bekle | EÇ? |
| L10 | 18 | 18 | Genel | G/Ç | U1RXD | 2/7 | Evet* | PCB izi bilinmiyor | Bekle | EÇ? |
| L11 | 8 | 8 | Genel | G/Ç | TOUCH8 | 1/7 | Evet* | PCB izi bilinmiyor | Bekle | EÇ? |
| L12 | 3 | 3 | Strap | G/Ç | TOUCH3 | 1/2 | Evet* | JTAG seçimi, reset seviyesini koru | Koru | EÇ |
| L13 | 46 | 46 | Strap | G/Ç | Boot/ROM | — | Evet* | Boot/ROM, reset seviyesini koru | Koru | EÇ |
| L14 | 9 | 9 | Genel | G/Ç | FSPIHD | 1/8 | Evet* | PCB izi bilinmiyor | Bekle | EÇ? |
| L15 | 10 | 10 | Genel | G/Ç | FSPICS0 | 1/9 | Evet* | PCB izi bilinmiyor | Bekle | EÇ? |
| L16 | 11 | 11 | Genel | G/Ç | FSPID | 2/0 | Evet* | PCB izi bilinmiyor | Bekle | EÇ? |
| L17 | 12 | 12 | Genel | G/Ç | FSPICLK | 2/1 | Evet* | PCB izi bilinmiyor | Bekle | EÇ? |
| L18 | 13 | 13 | Genel | G/Ç | FSPIQ | 2/2 | Evet* | PCB izi bilinmiyor | Bekle | EÇ? |
| L19 | 14 | 14 | Genel | G/Ç | FSPIWP | 2/3 | Evet* | PCB izi bilinmiyor | Bekle | EÇ? |
| L20 | 5V | — | Besleme | — | — | — | — | Güç yolu ölçülmedi | GPIO dışı | E |
| R01 | TX | 43? | UART | G/Ç | U0TXD | — | Evet* | UART0 adayı, köprü belirsiz | Koru | EÇ? |
| R02 | RX | 44? | UART | G/Ç | U0RXD | — | Evet* | UART0 adayı, köprü belirsiz | Koru | EÇ? |
| R03 | 1 | 1 | Genel | G/Ç | TOUCH1 | 1/0 | Evet* | PCB izi bilinmiyor | Bekle | EÇ? |
| R04 | 2 | 2 | LED adayı | G/Ç | TOUCH2 | 1/1 | Evet* | IO2 göstergesi, hat belirsiz | Koru | EÇ? |
| R05 | 42 | 42 | JTAG | G/Ç | MTMS | — | Evet* | Harici debug olası | Koru | EÇ? |
| R06 | 41 | 41 | JTAG | G/Ç | MTDI | — | Evet* | Harici debug olası | Koru | EÇ? |
| R07 | 40 | 40 | JTAG | G/Ç | MTDO | — | Evet* | Harici debug olası | Koru | EÇ? |
| R08 | 39 | 39 | JTAG | G/Ç | MTCK | — | Evet* | Harici debug olası | Koru | EÇ? |
| R09 | 38 | 38 | Genel | G/Ç | FSPIWP | — | Evet* | PCB izi bilinmiyor | Bekle | EÇ? |
| R10 | 37 | 37 | Bellek | G/Ç | SPIDQS | — | Evet* | Octal PSRAM, bağlama | Koru | EÇMD |
| R11 | 36 | 36 | Bellek | G/Ç | SPIIO7 | — | Evet* | Octal PSRAM, bağlama | Koru | EÇMD |
| R12 | 35 | 35 | Bellek | G/Ç | SPIIO6 | — | Evet* | Octal PSRAM, bağlama | Koru | EÇMD |
| R13 | 0 | 0 | Strap | G/Ç | RTC | — | Evet* | BOOT olası, reset seviyesini koru | Koru | EÇ |
| R14 | 45 | 45 | Strap | G/Ç | VDD_SPI seçimi | — | Evet* | Bellek gerilimi, reset seviyesini koru | Koru | EÇ |
| R15 | 48 | 48 | LED adayı | G/Ç | SPICLK_N_DIFF | — | Evet* | 48 göstergesi, hat belirsiz | Koru | EÇ? |
| R16 | 47 | 47 | Genel | G/Ç | SPICLK_P_DIFF | — | Evet* | PCB izi bilinmiyor | Bekle | EÇ? |
| R17 | 21 | 21 | Genel | G/Ç | RTC | — | Evet* | PCB izi bilinmiyor | Bekle | EÇ? |
| R18 | 20 | 20 | USB | G/Ç | USB_D+ | 2/9 | Evet* | Etkin USB, yeniden yönlendirme | Koru | EÇD |
| R19 | 19 | 19 | USB | G/Ç | USB_D− | 2/8 | Evet* | Etkin USB, yeniden yönlendirme | Koru | EÇD |
| R20 | GND | — | Toprak | — | — | — | — | Ortak referans | GPIO dışı | E |

## Fotoğraflardaki kartı tanıma

| Görülen işaret veya parça | Doğrulama sınırı |
|---|---|
| Metal kapakta ESP32-S3-N16R8, PCB'de ESP32-S3 | Üretici ve PCB revizyonu okunamadı. Benzer kartların şeması aktarılmadı. |
| Arka yüzde anten yukarıdayken solda USB-UART, sağda USB-OTG | Ön yüzde solda USB-OTG, sağda USB-UART. İsimler baskıdan okundu. Testteki kablonun hangi sokete takıldığı fotoğrafta görünmüyor. |
| Ön yüzde RST ve BOOT düğmeleri, ON, TX, RX, IO2 ve 48 gösterge etiketleri | Düğmelerin ağları, LED tipi, polaritesi ve GPIO bağlantıları UNVERIFIED. Mikrofon veya UART köprüsünün kesin modeli ayırt edilemedi. |
| Arka yüzde Camera, SD Card ve PSRAM için çizgi, dalga ve yıldız açıklaması | Ön yüzde küçük işaretler var. Tüm işaretler güvenle okunamadığından bu açıklamadan kamera veri sırası veya SD protokolü çıkarılmadı. |
| Ön yüzde boş FPC soketi, arkada MicroSD yuvası, ayrı kamera ve iki lehimsiz pin şeridi | Soketlerin varlığı doğrulandı. İzler, FPC temas yönü, kamera sensörü ve SD hatları UNVERIFIED. |

## Pin seçme kuralları

[Espressif tasarım denetim listesi](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/schematic-checklist.html) ve çip veri sayfası temel alındı. WROOM-1 tanımı satıcı beyanı olarak kalıyor.

- **GPIO** yazılımla yönü seçilen sayısal uçtur. **Pinout** fiziksel konumun sinyalle eşlemesidir. Örneğin L03 etiketi 4, fakat `status(4)` hâlâ `Unverified`. S3 aralıkları 0–21 ve 26–48. 22–25 yoktur. Tabloda yalnızca giriş olan bir S3 GPIO'su yok. GPIO46 da G/Ç destekler, açılış için korumalıdır.
- **Digital input** seviyeyi okur (Touch OUT → `Direction::In`), **digital output** seviyeyi sürer (Display DC → `Out`). İki çıkışı birbirine bağlama. **Logic level** için VDD 3,3 V iken LOW en çok 0,825 V, HIGH en az 2,475 V. Arada güvenilir karar bekleme. GPIO'ya 5 V uygulama. 5V etiketli güç hattının yönü, koruması ve akım sınırı bilinmiyor.
- **Pull-up / pull-down** zayıf dirençle boşta sırasıyla yüksek veya düşük seviye sağlar. Sürülmeyen **floating input** gürültüyle değişebilir. Touch OUT için modül çıkış tipini ve aktif seviyeyi ölçmeden direnç seçme.
- **Strapping pin** reset bırakılırken örneklenir. 0 zayıf yukarı, 46 zayıf aşağı çekilir ve birlikte boot modunu belirler. 46 ROM yazdırmayı da etkileyebilir. 3 varsayılan olarak boşta, eFuse ayarına göre JTAG seçimine katılır. 45 zayıf aşağı çekilir, eFuse izin verirse VDD_SPI seçer. Dördünü de harici yükten koru.
- **Reserved pin** uygulamaya kapalı uçtur. 26–32 Flash/PSRAM, 33–37 Octal ek hatlarıdır. Header üzerinde 35–37 yazması bunları serbest bırakmaz. USB D−/D+ için 19/20 korunur. 39–42 harici JTAG için ihtiyaten kapalı. 43/44 UART0 varsayılanlarıdır. **UART** TX/RX ile saat hattı olmadan haberleşir. İkinci Type-C'nin köprüsü ve TX/RX izleri UNVERIFIED. Mevcut USB CDC üzerinden seri çıktı alınması bu köprüyü doğrulamaz.
- **Pin multiplexing** aynı pad üzerinde alternatif işlev seçer. **GPIO Matrix** birçok dijital sinyali uygun pad'lere yönlendirir. Örneğin ekran saatini yönlendirme olanağı sabit PSRAM bağlantısını ortadan kaldırmaz. [Teknik referans, IO MUX and GPIO Matrix](https://documentation.espressif.com/esp32-s3_technical_reference_manual_en.pdf).
- **ADC** analog gerilimi sayıya çevirir. Tabloda ADC1/3 örneği GPIO4'tür. Gelecekte pil ölçümü için uygun bölücü, giriş aralığı ve kalibrasyon gerekir. **PWM** darbe doluluk oranını değiştirir. BL parlaklığı için LEDC düşünülebilir. Sekiz kanal, frekans ve çözünürlük sınırları vardır. Arka ışığı doğrudan GPIO'dan besleme.

## Çevre birimlerini birlikte planlama

Bir **peripheral**, ESP'nin haberleştiği aygıt veya işlev bloğudur. [BoardConfig](../include/hardware/BoardConfig.h) içindeki 33 sinyal olası ihtiyaçları ifade eder. 36 sinyal etiketinden 4 strap, 3 bellek, 2 USB, 2 UART, 4 JTAG ve 2 LED adayı çıkarıldığında 19 belirsiz uç kalır. Bunlar kullanılabilir kapasite olarak sayılmaz. Tam plan bağımsız hatlarla bu iki sıraya sığmaz. Önce dahili izleri bul, sonra kullanılmayacak işlevleri ele ve gerçek veri yolu paylaşımını değerlendir.

| Aygıt | Plan ve sınırlama | PCB kanıtı |
|---|---|---|
| GC9A01 | SPI saatli seri aktarım için SCLK ve MOSI, ayrıca özel CS, DC, RESET, BL. VCC ve GND güç bağlantılarıdır. Modül beslemesini ve BL sürücüsünü kontrol et. | Modül yok, UNASSIGNED |
| TTP223B | OUT giriş, VCC ve GND güç. Çıkışın 3,3 V uyumunu ve polaritesini doğrula. | Modül yok, UNASSIGNED |
| Kamera FPC | D0–D7, PCLK, VSYNC ve HREF giriş, XCLK çıkış. SCCB kamera kayıtlarını SDA/SCL ile ayarlar. PWDN ve RESET yalnızca bağlıysa. | Soket fotoğrafta görüldü. Kullanıcının aktardığı kablo kodu DC-5M21-5640-8 03-V1. OV2640 satıcı iddiası, OV5640 olasılığı ve tüm FPC hatları UNVERIFIED. Sensör kimliği okunmadı. |
| Ses | I2S örnekleri BCLK ve WS/LRCLK zamanlamasıyla taşır. DATA_IN mikrofon, DATA_OUT olası ses çıkışı. Saat yönleri ESP denetleyici varsayımıyla planlandı. | MEMS satıcı beyanı. Parça varlığı ve izler UNVERIFIED |
| MicroSD | [SDMMC](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/peripherals/sdmmc_host.html) için CLK, CMD, D0 ve 4 bit modunda D1–D3. SPI seçeneğinde SCLK, MOSI, MISO ve ayrı CS. İki seçenek aynı anda etkin değil. | Yuva fotoğrafta görüldü. Protokol, hatlar ve kart algılama UNVERIFIED |
| Dahili LED | IO2 ve 48 baskıları görüldü. Tip, polarite ve seri direnç bilinmiyor. | Her ikisi UNVERIFIED, deneme amaçlı sürme yok |

**I2C** adresli aygıtların SDA ve SCL açık drenajlı hatlarını paylaşır. Uygun pull-up, ortak voltaj, hız ve farklı adresler gerekir. Kamera SCCB benzerliği ortak veri yolu onayı sağlamaz. **SPI** paylaşımında cihaz başına ayrı CS, uygun mod ve seçilmemiş aygıtın MISO'yu serbest bırakması gerekir. Testlerdeki SPI ve I2C eşleşmeleri yalnızca mantıksal örnektir. SPI kimliği 1 yazılımsal grup numarasıdır, fiziksel SPI1 bellek denetleyicisini seçmez.

## Fiziksel doğrulama sırası

1. Ön ve arka yüzü üretici çizimiyle karşılaştır. Pinlerin yanındaki simgeler için odaklı yakın çekim kullan. LED, mikrofon, kamera ve SD ağlarını aynı harita üzerinde işaretle.
2. Güç ve USB ayrıyken uygun ekipmanla sürekliliği kontrol et. Kamera FPC yönü ve besleme dizilimi doğrulanmadan takma. Lehimlenmemiş deliklere geçici kablo sıkıştırma.
3. Doğrulanmış aday için önce gerilim, yük ve reset koşullarını incele. Tek tek ölç, USB, bellek ve boot regresyonlarını tekrarla. Sonuçları [günlüğe](hardware.md) işle. Yalnızca bundan sonra atama kilidini incelenmiş değişiklikle güncelle.
