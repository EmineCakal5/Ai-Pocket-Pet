# AI-Pocket-Pet proje hafızası

## Güncel durum · 24 Aralık 2026

**Amaç.** ESP32-S3 üzerinde fiziksel etkileşimlere tepki veren, çevresini algılayan ve zamanla kalıcı kişilik geliştiren taşınabilir bir dijital evcil hayvan oluşturmak. Gömülü C++, donanım haberleşmesi ve Edge AI konularını aşamalı olarak öğrenmek.

**Mimari.** Simülatörde Event → PersonalityEngine → Pet ve Mood → AnimationEngine → FaceRenderer akışı korunuyor. Kartta Arduino → HardwareDiagnostics → USB CDC seri monitörü çalışıyor. Kişilik motoru henüz karta bağlanmadı.

| Aşama | Durum |
| --- | --- |
| 0 ve 1 | Başlangıç altyapısı ve karakter çekirdeği tamamlandı. Commit'ler aşağıda. |
| 2 | Kişilik ve etkileşim yazılımı, dokunma animasyonu ve proje hafızası kuralları tamamlandı. |
| 3 | Tamamlandı. Manuel denemeler ve kapsamlı kapanış testleri geçti. İki zamanlayıcı hatası düzeltildi. |
| 4 | Donanımdan bağımsız yüz animasyon motoru, otomatik kırpma, ölçekleme ve tarayıcı önizlemesi tamamlandı. |
| 5.1 | İlk firmware karta yüklendi. Bellek, seri çıktı ve yeniden başlatma doğrulandı. |
| 5.2 | Merkezi plan, firmware ve 40 etiketin görsel kontrolü tamamlandı. Elektriksel eşleme açık, atanan pin yok. |
| Sonraki aşama | Başlamadı. Kullanıcı onayı bekleniyor. |

**Son doğrulama.** 53 cihazdan bağımsız test ve bir USB teşhis testi geçti. PlatformIO derleme ve yükleme PASS. Windows native yürütme WinError 4551 ile engellendi. [Fiziksel ölçümler](hardware.md) ve [pin haritası](pinout.md).

**Devam noktası.** Phase 5.2 için PCB revizyonuna uygun şema ve güçsüz kartta süreklilik kontrolü bekleniyor. [Üç fotoğrafın incelemesi](pinout.md) kaydedildi. GPIO atama kilidi korunuyor.

**Kayıt düzeni.** [AGENTS.md](../AGENTS.md) uyarınca eski aşama sonuçları tarihsel olarak korunur.

## 23 Aralık 2026 · Phase 0

`platformio.ini` ve `partitions.csv` hedefleri ve Flash düzenini tanımladı. `src/main.cpp`, `test/test_native/test_main.cpp` ve `test/check_config.py` ayrı derleme ve doğrulama yolları sağladı. Böylece kart olmadan test yapılabiliyor. `.gitignore`, `README.md` ve `docs/` altında `architecture.md`, `hardware.md`, `roadmap.md`, `progress.md` oluşturuldu. Sonraki adım karakter çekirdeğiydi.

Boş klasörde Git deposu `main` dalında başlatıldı. VS Code, Git 2.53.0, Python 3.14.3 ve MinGW G++ 15.2.0 bulundu. PlatformIO başlangıçta yoktu. Projeye özel `.venv` içine Core 6.2.0 kuruldu. Kurulum ve tekrar çalıştırma komutları [README](../README.md) içinde.

| Denetim | Beklenen | Gerçekleşen |
| --- | --- | --- |
| Bellek profili | 16 MB Flash, QIO/OPI ve PSRAM desteği | Python testi geçti |
| Bölüm tablosu | Hizalı ve bitişik bölümler, eşit uygulama yuvaları, 0x1000000 bitiş adresi | Python testi geçti |
| Native 1.2.1 ve Unity 2.6.1 | C++ test programı derlenir ve bağlanır | İlk bağlamada eksik olan Unity hazırlık ve temizlik işlevleri eklendi. Tekrar derleme başarılı. |
| Unity çalıştırma | 32 bit işaretsiz sayaç en büyük değerden sıfıra döner | Geçti. Temiz derleme sonrasında PlatformIO 1 test çalıştırdı, 1 geçti. |
| ESP32-S3 | Arduino ürün yazılımı ve bölüm imajı üretilir | Başarılı. Espressif32 6.12.0, Arduino-ESP32 2.0.17 ve Xtensa GCC 8.4.0 ile derlendi. Flash kullanımı 236.833 / 6.291.456 bayt, statik RAM 18.220 / 327.680 bayt. |
| İmaj incelemesi | Hedef S3, 16 MB, beş bölüm | esptool 4.9.0 hedefi ve kapasiteyi doğruladı. Sağlama toplamı geçerli. partitions.bin içindeki beş kayıt CSV ile eşleşti. |

Bağlayıcı haritasında `qio_opi` kullanıldı. SDK ayarlarında QIO Flash ve Octal PSRAM etkin. İmaj başlığında DIO görülmesi beklenir. [PlatformIO derleme betiği](https://github.com/platformio/platform-espressif32/blob/v6.12.0/builder/main.py#L88-L98) QIO seçimini imaj başlığına DIO olarak yazar. Bu değerler fiziksel bellek ölçümü değildir.

İlk çalıştırmada Windows Uygulama Denetimi `program.exe` dosyasını engelledi (WinError 4551, Code Integrity 3077). Yeniden kontrolde önce mevcut program doğrudan çalıştı. Ardından `pio run -e native -t clean` ve `pio test -e native` ile sıfırdan derlenen test de geçti. Engelin neden kalktığı belirlenemedi. Güvenlik ayarları ve test kodu değiştirilmedi. Python testleri fiziksel kapasite ölçmez.

Karta yazılım yüklenmedi. [Yedi fiziksel doğrulama](hardware.md) bekliyor. GPIO atanmadı.

Commit — `c0fb7f2`

## 23 Aralık 2026 · Phase 1

`include/core/Mood.hpp`, `include/core/Pet.hpp` ve `src/core/Pet.cpp` oluşturuldu. Ruh hali güncel seviyelerden hesaplanır. Bu sayede seviye değiştiğinde eski bir ifade saklanmaz. `test/test_native/test_main.cpp`, `README.md`, `docs/architecture.md` ve `docs/progress.md` güncellendi. Sonraki adım olayları karaktere bağlamaktı.

Altı ruh hali, sınırlandırılmış seviyeler ve karaktere özgü etkileşim sayacı eklendi. Başlangıç değerleri ve [durum geçişleri](architecture.md) ilk tasarım kararlarıdır.

| Denetim | Beklenen | Gerçekleşen |
| --- | --- | --- |
| Windows PlatformIO native | 7 Unity testi | Derlendi. Windows yeni programı WinError 4551 ile engelledi. |
| Ubuntu WSL, C++11 ve Unity | 6 karakter testi ve önceki sayaç testi | 7 geçti, 0 başarısız, 0 atlandı |
| Python yapılandırması | Bellek profili ve Flash düzeni korunur | 2 geçti |
| ESP32-S3 | Pet.cpp hedefte derlenir ve imaj üretilir | Başarılı. Arduino giriş kodu modeli henüz çağırmıyor. |

`test/test_native/test_main.cpp` başlangıcı, sayı sınırlarını, eşikleri, çakışan ruh hallerini, normale dönüşü ve bağımsız sayaçları sınar. WSL komutu [README](../README.md) içinde. Windows güvenlik ayarları değiştirilmedi. Fiziksel test yapılmadı.

Commit — [21769ac](https://github.com/EmineCakal5/Ai-Pocket-Pet/commit/21769acfa01abf4aef8e4c45c6de1cff7daf5c13). GitHub main ile eşleşti.

## 23 Aralık 2026 · Phase 2

`include/core/Event.hpp` olayları tanımlar. `include/engines/PersonalityEngine.hpp` ile `src/engines/PersonalityEngine.cpp` olayları dışarıdan verilen zamanla işler. Böylece süre sınırları beklemeden sınanabilir. `include/core/Pet.hpp` ve `src/core/Pet.cpp` düşük bataryayı karakter enerjisini değiştirmeden yansıtır. `test/test_native/test_main.cpp`, `README.md`, `docs/architecture.md` ve `docs/progress.md` güncellendi.

Zaman damgalı olaylar, kısa ve uzun dokunma, yüz varlığı, geçici şaşkınlık, ilgisizlik ve düşük batarya önceliği eklendi. [Davranış ayarları](architecture.md) ilk tasarım değerleridir.

| Denetim | Beklenen | Gerçekleşen |
| --- | --- | --- |
| Windows native | Unity testi çalışır | Derlendi. WinError 4551 nedeniyle çalışmadı. |
| Ubuntu WSL ve Unity | Önceki 7 test ve 8 yeni etkileşim testi | 15 geçti, 0 başarısız, 0 atlandı |
| Python | Flash ve bellek ayarları korunur | 2 geçti |
| ESP32-S3 | Pet.cpp ve PersonalityEngine.cpp hedefte derlenir | İmaj üretildi. Ana döngü henüz motoru çağırmıyor. |

Testler 799 ve 800 ms sınırını, yinelenen olayları, ara güncellemesiz bırakmayı, yüz kaybını, çok dakikalı ilerlemeyi, ses süresini, batarya önceliğini ve sayaç taşmasını kapsar. GPIO atanmadı ve fiziksel test yapılmadı.

### Dokunma ifadesi

`include/engines/TouchAnimation.hpp` ve `src/engines/TouchAnimation.cpp` eklendi. Kalıcı puanların geçici yüz ifadesinden bağımsız kalması için motor animasyonu ayrı hesaplar. `docs/touch-preview.svg` bu çıktıyı örnekler. Sonraki adım Phase 3 için onay beklemektir.

Geçici göz, gülümseme ve kalp animasyonu eklendi. [Önizleme](touch-preview.svg) için 121 kare örneklendi. SVG'nin yedi animasyon dizisi, temel zaman eşikleri ve başlangıca dönüşü doğrulandı. Tarayıcıda görsel inceleme ve fiziksel ekran testi yapılmadı.

Üç yeni testle Ubuntu WSL'de 18/18 Unity testi geçti. İki Python testi ve ESP32-S3 derlemesi başarılı. Windows native çalıştırma engeli (4551) sürüyor.

Phase 2 commit'i — `efcbac4`

## 23 Aralık 2026 · Phase 3

`simulator/main.cpp` komutları olaylara ve sanal zaman adımlarına çevirir. Tek karakter ve tek motor kullanarak davranış kurallarının kopyalanmasını önler. Ruh hali ve geçici ifade ayrı gösterilir. %20 düşük pil eşiği yalnızca simülatörde kullanılır. Oturumlar kalıcı değildir.

`simulator/run.sh` Ubuntu WSL'de C++11 ile derler ve çalıştırır. `.gitattributes` Windows'ta betiğin LF satır sonlarını korur. `test/check_simulator.py` derlenmiş programa komut gönderip çıktıları denetler. `README.md`, `docs/architecture.md` ve `docs/progress.md` kullanım, veri akışı ve sonuçlar için güncellendi.

| Denetim | Beklenen | Gerçekleşen |
| --- | --- | --- |
| Terminal oturumu | 800 ms basılı tutma bir etkileşim üretir. Bırakmadan 3 saniye sonra efekt biter. | AFFECTION ifadesi HAPPY durumuna döndü. Sayaç 1 kaldı. |
| Ubuntu WSL, Python 3 | Dokunma, bırakma, yüz, ses, pil, hatalı giriş ve saat taşması | 6 senaryo geçti. |
| Ubuntu WSL, Unity | Mevcut çekirdek ve animasyon testleri | 18 geçti, 0 başarısız, 0 atlandı. |
| Windows, Python | Bellek ve bölüm tablosu korunur. | 2 test geçti. |
| PlatformIO ESP32-S3 | Ayrı terminal giriş noktası kart derlemesini etkilemez. | Derleme başarılı. Karta yükleme yapılmadı. |

Simülatör PowerShell'de `wsl.exe -d Ubuntu --exec bash simulator/run.sh` ile açılır. Sonraki aşama kullanıcı onayıyla genel animasyon motorudur.

### Phase 3 kapanış kontrolü · 23 Aralık 2026

Kullanıcı temel manuel denemelerin geçtiğini bildirdi. Ek testlerde ilk WSL çalıştırması 24 Unity testinden ikisinde hata verdi. Olaydan 500 ms sonra bir güncelleme, ardından 4.294.967.295 ms sonra bir güncelleme yapıldığında 32 bit saat 499 değerine dönüyordu. Motor uzun dokunuşu saymıyor, süresi dolan şaşkınlığı sonlandırmıyordu.

`include/engines/PersonalityEngine.hpp` ve `src/engines/PersonalityEngine.cpp` artık iki zamanlayıcı için kalan süreyi son güncellemeden beri geçen süreyle azaltıyor. `simulator/main.cpp` içinde bu sorunları gizleyen adım bölme kaldırıldı. Eşikler ve ödüller korundu. `docs/architecture.md` zaman varsayımını ve düşük pil önceliğini açıklıyor.

| Kontrol | Beklenti ve gerçekleşen sonuç | Durum |
| --- | --- | --- |
| Unity, Ubuntu WSL | Düzeltme öncesi 22/24, sonrasında 24/24 | PASS |
| Unity, Windows PlatformIO native | Aynı 24 testin tamamı geçti | PASS |
| Terminal, Ubuntu WSL | 11/11 senaryo geçti | PASS |
| Windows yapılandırma testleri | Bellek profili ve Flash bölümleri 2/2 | PASS |
| ESP32-S3 | Firmware imajı derlendi. Karta yazılmadı. | PASS |

`test/test_native/test_main.cpp` altı yeni kalıcı test içerir. Yüz ve dokunmanın iki bitiş sırası, 5000 milisaniyelik animasyonun her adımı, seviye sınırları, pil ile enerji önceliği ve iki zamanlayıcının taşması denetlendi. `test/check_simulator.py` beş yeni senaryo ve genişletilmiş geçersiz girdi kontrolleri içerir. Pil yüzdeleri iki yönde 0–100 arasında denendi. Geçersiz komutlar bekleyen dokunuşu ve saati değiştirmedi.

Enerji 0–100 arasında kalır. Enerji 20 veya altındayken pil toparlansa da SLEEPY devam eder. Zamanla otomatik enerji tüketimi ya da yenilenmesi tanımlı değildir. Fiziksel güç yönetimi bu aşamanın dışında. Windows native test çıktıları ve WSL test ikilisi ile Unity nesne dosyası temizlendi. Kalıcı test kaynakları ve simülatör korundu.

Phase 3 tamamlandı. [a60051d](https://github.com/EmineCakal5/Ai-Pocket-Pet/commit/a60051d) commit'i GitHub main ile eşleşti.

## 23 Aralık 2026 · Phase 4

`include/engines/AnimationEngine.hpp` ve `src/engines/AnimationEngine.cpp` güncel ruh hali ve dokunma değerlerini yüz geometrisine dönüştürür. `include/interfaces/FaceRenderer.hpp` kare verisini ve çizim arayüzünü tanımlar. Kısa kenara göre ölçekleme farklı ekranlarda yüzün oranlarını korur. İlk tasarımda geçiş süresi 320 ms, kırpma aralığı 4 saniye ve kırpma süresi 160 ms seçildi.

`simulator/preview.cpp` örnek kareleri `docs/face-frames.js` dosyasına kaydeder. [Tarayıcı önizlemesi](face-preview.html) bu kaydı oynatır. Canlı terminal oturumuyla bağlantısı yoktur. `test/test_native/test_main.cpp` beş yeni kalıcı test içerir. `README.md` kullanım ve üretim komutlarını, `docs/architecture.md` veri akışını, `docs/progress.md` sonuçları kaydeder.

| Denetim | Beklenen ve gerçekleşen | Durum |
| --- | --- | --- |
| Ubuntu WSL Unity | Altı poz, sayaç taşmasında kırpma, kesilen geçiş, çözünürlük ve dokunma dahil 29/29 | PASS |
| Terminal ve yapılandırma | 11/11 terminal senaryosu, 2/2 bellek testi | PASS |
| Windows native | Derlendi. İki çalıştırma girişimi WinError 4551 ile engellendi. | Engellendi |
| PlatformIO ESP32-S3 | AnimationEngine.cpp derlendi ve imaj üretildi. Arduino ana döngüsü henüz çizim yapmıyor. | PASS |
| Chrome | Altı ifade ve uzun dokunma kontrol edildi. Sevgi ifadesindeki çift göz çizgisi giderilip tekrar kontrol edildi. | PASS |

Phase 4 yazılım kapsamı tamamlandı. Karta yükleme yapılmadı. Gerçek ekran performansı ve donanım bağlantıları doğrulanmadı. Phase 5 başlatılmadı.

Önerilen commit mesajı — `feat: animate six pet expressions with blinking and a browser preview`

## 24 Aralık 2026 · Phase 5.1

067747c ile karakterin adı Emoş oldu. Bu aşamada taşınabilir evcil hayvanın kart ve bellek altyapısı doğrulandı. Ortak motorlar ve simülatör değişmedi. `platformio.ini` USB CDC ve monitör ayarlarını içerir, native derlemeyi core ve engines ile sınırlar. `test/check_config.py` seri ayarları ve sabit port bulunmadığını da sınar.

`src/main.cpp` hedef denetimlerini korur ve zamanlamayı yönetir. Yeni `include/hardware/HardwareDiagnostics.h` arayüzü, `src/hardware/HardwareDiagnostics.cpp` ise açılış testi ve raporlamayı içerir. Ölçüm → saklanan test sonuçları → USB CDC akışı sayesinde geç açılan monitör için yeniden tampon ayrılmaz. `README.md` izleme komutlarını, `docs/architecture.md` teknik kararları, `docs/hardware.md` fiziksel ölçümleri, bu dosya aşama sonucunu tutar.

Windows PowerShell, PlatformIO Core 6.2.0, espressif32 6.12.0, Arduino-ESP32 2.0.17, Xtensa GCC 8.4.0 kullanıldı. Kullanıcı onayıyla yüklemeden önce tam yedek alındı. Yerel dosya `%LOCALAPPDATA%\AI-Pocket-Pet\Backups\ESP32S3-20261224-before-phase51.bin`. SHA-256 `D73B6DD5A15E469A30629798664FB6E9E5C0EE30EF2679D75858D97A72B6FB15`.

| Denetim | Beklenen ve gerçekleşen | Durum |
| --- | --- | --- |
| Yedek | esptool 5.7.0 verify-flash ile 16.777.216 bayt eşleşti | PASS |
| Derleme ve yükleme | PlatformIO imajı oluşturdu. USB kimliğiyle COM6 seçildi. esptool 4.9.0 yazılan verileri doğruladı. | PASS |
| Windows native | Derlendi. Uygulama Denetimi yürütmeyi engelledi (4551). | BLOCKED |
| Ubuntu WSL ve Windows Python | Unity 29/29, terminal 11/11, yapılandırma 3/3 | PASS |
| İlk seri deneme | Çıktı alınamadı. RTS denemesinde ROM indirme modunda kaldı. İlk Arduino revizyon çıktısı alt sürümü göstermedi. | FAIL |
| Son firmware | RTS/DTR pasif, eFuse revizyonu v0.2. 2 çekirdek, 240 MHz, 16 MiB Flash, 8 MiB PSRAM ve 4096 baytlık iki desen testi doğrulandı. | PASS |
| Watchdog ile yeniden başlatma | 92 ms'de READY, 3000–18000 ms arası 3 saniyede bir heartbeat ve 15000 ms'de tam rapor. Süreli pySerial kaydı kapatıldı. | PASS |
| Güç kesip açma, tüm PSRAM hücreleri ve çevre birimleri | Kapsam dışı | NOT RUN |

Phase 5.1 tamamlandı. Phase 5.2 için kullanıcı değerlendirmesi ve onayı bekleniyor. Kart şeması doğrulanmadan pin seçme.

## 24 Aralık 2026 · Phase 5.2

Phase 5.1 commit'i 011ba60. Emoş'un sensör ve ekran bağlantılarını güvenle planlamak için `include/hardware/BoardConfig.h` kart politikasını ve 33 olası hattı, `include/hardware/PinManager.h` C++11 constexpr denetimlerini tanımlar. İzin listesi boş. Bilinmeyen bağlantılar kapalıdır. Aynı SPI/I2C grubu ve hattı için ayrı sahipler kabul edilebilir. Bu kural fiziksel izin sağlamaz. Dinamik kayıt ve GPIO erişimi yok.

Plan → derleme denetimi → `src/hardware/HardwareDiagnostics.cpp` → USB CDC. Ana döngü, ortak motorlar ve simülatör değişmedi. `test/test_native/test_main.cpp` on yeni mantık testi, `test/check_diagnostics.py` süreli cihaz testi içerir. `README.md` komutları, `docs/architecture.md` denetim akışını, `docs/pinout.md` 40 etiketi ve kaynakları, `docs/hardware.md` ölçümleri, bu dosya aşama durumunu kaydeder.

| Kontrol | Beklenen ve gerçekleşen | Durum |
|---|---|---|
| Windows PlatformIO 6.2.0, espressif32 6.12.0, Arduino | İmaj derlendi. 267.409 bayt uygulama alanı ve 18.876 bayt statik RAM | PASS |
| Windows native | Derlendi, Uygulama Denetimi 4551 ile engelledi. Ayarlar değiştirilmedi. | BLOCKED |
| Ubuntu WSL C++11 Unity | GPIO 10/10, önceki 29/29, sıfır hata | PASS |
| Simülatör ve yapılandırma | WSL 11/11, Windows Python 3/3 | PASS |
| Fabrika yedeği | Yerel dosyanın SHA-256 özeti Phase 5.1 kaydıyla eşleşti | PASS |
| Onaylı yükleme ve USB testi | COM6, yazılan imaj doğrulandı. 19 saniyelik test 1/1. READY, 0 atama, PSRAM testi, 3 saniyelik heartbeat | PASS |
| Fotoğraf incelemesi | Sonradan gelen üç görselde 40 etiket eşleşti. Ön yüzde FPC, arkada MicroSD, USB-UART ve USB-OTG baskıları doğrulandı. | PASS |
| Elektriksel harita | R006814 için revizyonla eşleşen şema bulunamadı. Küçük pin simgeleri tam okunamadı. | BLOCKED |
| Sinyal sürme, süreklilik ve çevre birimleri | Şema, ekipman ve bağlantılar bekleniyor | NOT RUN |

Yazılım hazır. Kamera modeli, SD protokolü, LED, mikrofon ve UART köprüsü bağlantıları doğrulanmadı. 24 Aralık fotoğraf incelemesi yalnızca docs/pinout.md, docs/hardware.md ve docs/progress.md kayıtlarını güncelledi. Yeni derleme veya yükleme yapılmadı. Önce şema eşlemesi, ardından güç kesilmiş kart üzerinde süreklilik kontrolü gerekiyor. Sonraki aşamaya geçilmedi.
