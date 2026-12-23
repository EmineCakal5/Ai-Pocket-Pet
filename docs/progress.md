# AI-Pocket-Pet proje hafızası

## Güncel durum · 23 Aralık 2026

**Amaç.** ESP32-S3 üzerinde fiziksel etkileşimlere tepki veren, çevresini algılayan ve zamanla kalıcı kişilik geliştiren taşınabilir bir dijital evcil hayvan oluşturmak. Gömülü C++, donanım haberleşmesi ve Edge AI konularını aşamalı olarak öğrenmek.

**Mimari.** Zaman damgalı `Event` → `PersonalityEngine` → `Pet` ve `Mood`. Motor, dokunma sırasında `TouchAnimation` üzerinden geçici bir `TouchFrame` üretir. Ortak C++ kodu saati dışarıdan alır. Arduino giriş noktası `src/main.cpp` henüz motoru çağırmaz. [Mimari](architecture.md) ve [çalıştırma komutları](../README.md) ayrıntıları içerir.

| Aşama | Durum |
| --- | --- |
| 0 ve 1 | Başlangıç altyapısı ve karakter çekirdeği tamamlandı. Commit'ler aşağıda. |
| 2 | Kişilik ve etkileşim yazılımı, dokunma animasyonu ve proje hafızası kuralları tamamlandı. |
| 3 | Terminal simülatörü başlamadı. Kullanıcı onayı bekleniyor. |
| 4 | Yalnızca dokunma ifadesi ve SVG önizlemesi erkenden geliştirildi. Genel animasyon motoru, göz kırpma ve ekran çizimi bekliyor. |
| 5–8 | Başlamadı. [Yol haritası](roadmap.md) geçerli. |

**Son doğrulama.** Önceki geliştirme çalışmasında Ubuntu WSL'de 18/18 Unity testi ve 2/2 Python testi geçti. ESP32-S3 derlemesi başarılı oldu. Windows native çalıştırmada WinError 4551 sürüyor. Tarayıcıda görsel kontrol yapılmadı. 16 MB Flash ve 8 MB Octal PSRAM hedef profilidir. Kesin kart şeması ve [yedi fiziksel test](hardware.md) bekleniyor. GPIO atanmadı.

**Devam noktası.** Aktif geliştirme aşaması yok. Onaydan sonra Phase 3'te terminal komutlarını aynı `PersonalityEngine` örneğine bağla. Kısa ve uzun dokunma, bırakma, yüz, ses, batarya seviyesi ve sanal zaman komutlarını ekle. Durum ve ifade çıktısını test et. Batarya yüzdesinin düşük batarya olayına dönüşeceği eşik henüz belirlenmedi.

**Kayıt düzeni.** Kök [AGENTS.md](../AGENTS.md) yeni sohbetlerde bu dosyanın önce okunmasını ve her aşama sonunda güncellenmesini zorunlu kılar. Bu belge düzenlemesinde kaynak kod değişmedi. Aşağıdaki sonuçlar ilgili aşamanın tarihsel kaydıdır.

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

Phase 2 commit mesajı — `feat: handle timed pet interactions and animate touch reactions`
