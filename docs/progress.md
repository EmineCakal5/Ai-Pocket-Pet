# Geliştirme ve doğrulama günlüğü

## 23 Aralık 2026 · Phase 0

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

Karta yazılım yüklenmedi. [Yedi fiziksel doğrulama](hardware.md) bekliyor. GPIO atanmadı. Phase 1 başlatılmadı.

Commit — `c0fb7f2`

## 23 Aralık 2026 · Phase 1

Altı ruh hali, sınırlandırılmış seviyeler ve karaktere özgü etkileşim sayacı eklendi. Başlangıç değerleri ve [durum geçişleri](architecture.md) ilk tasarım kararlarıdır.

| Denetim | Beklenen | Gerçekleşen |
| --- | --- | --- |
| Windows PlatformIO native | 7 Unity testi | Derlendi. Windows yeni programı WinError 4551 ile engelledi. |
| Ubuntu WSL, C++11 ve Unity | 6 karakter testi ve önceki sayaç testi | 7 geçti, 0 başarısız, 0 atlandı |
| Python yapılandırması | Bellek profili ve Flash düzeni korunur | 2 geçti |
| ESP32-S3 | Pet.cpp hedefte derlenir ve imaj üretilir | Başarılı. Arduino giriş kodu modeli henüz çağırmıyor. |

`test/test_native/test_main.cpp` başlangıcı, sayı sınırlarını, eşikleri, çakışan ruh hallerini, normale dönüşü ve bağımsız sayaçları sınar. WSL komutu [README](../README.md) içinde. Windows güvenlik ayarları değiştirilmedi. Fiziksel test yapılmadı.

Önerilen commit mesajı — `feat: add pet core with bounded levels and mood transitions`
