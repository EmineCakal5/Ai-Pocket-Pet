# AI-Pocket-Pet

Emoş'u kart bağlamadan terminalde deneyebilir ve altı ruh halini tarayıcıda izleyebilirsin. Simülatör ve ESP32-S3 aynı C++ kaynaklarını derler. Arduino giriş kodu henüz motoru veya çevre birimlerini çalıştırmaz.

## ESP32-S3 teşhisini izle

Phase 5.1 firmware'i yüklüyken USB-Serial/JTAG bağlantısını kullan. Aşağıdaki komutlar kartı listeler ve seri monitörü açar. Port değişebileceği için tek bir `303A:1001` aygıtı bağlı olsun.

```powershell
.\.venv\Scripts\python.exe -m platformio device list
.\.venv\Scripts\python.exe -m platformio device monitor -e esp32s3
```

Monitör 115200 ayarıyla açılır. En az 15 saniye izle ve Ctrl+C ile çık. Her 3 saniyede bir artan uptime ve her 15 saniyede bir tam rapor beklenir. `READY` açılış kontrollerinin geçtiğini gösterir. PSRAM testi yalnızca 4 KiB örnek üzerinde çalışır. `waiting for download` görürsen BOOT'a basmadan RESET'e bir kez bas. Bağlantı kesilirse portları yeniden listele.

Phase 5.2 seri regresyonu için monitörü kapatıp yalnızca bir USB-Serial/JTAG kartı bağlıyken aşağıdaki komutu çalıştır. Test 19 saniye boyunca teşhis, atama sayısı ve heartbeat aralığını kontrol eder. Firmware yüklemez.

```powershell
.\.venv\Scripts\python.exe test/check_diagnostics.py -v
```

## Yüz animasyonları

[Emoş’un önizlemesini](docs/face-preview.html) bilgisayarında Chrome veya Edge ile aç. Proje kökünde PowerShell üzerinden de açabilirsin.

```powershell
Start-Process .\docs\face-preview.html
```

Bir ifadeyi seç veya zaman çizgisini sürükle. İfadeyi sabit incelemek için önce **Duraklat**, ardından istediğin ifadeyi seç. **Uzun dokunuş** bölümünde Emoş gözlerini kapatır, kalpler yükselir ve bırakınca gülümseme söner.

Önizleme çevrimdışı çalışır. Aynı klasördeki `face-frames.js` dosyasından C++ motorunun ürettiği kayıtlı kareleri okur. Terminaldeki canlı oturuma bağlı değildir. C++ animasyon kurallarını değiştirdiğinde kareleri proje kökünden yeniden üret.

```powershell
wsl.exe -d Ubuntu --exec bash -c 'set -e; mkdir -p .pio/build/simulator; g++ -std=c++11 -Wall -Wextra -Werror -Iinclude src/core/*.cpp src/engines/*.cpp simulator/preview.cpp -o .pio/build/simulator/preview; .pio/build/simulator/preview > docs/face-frames.js'
```

## Emoş'u başlat

VS Code'da proje kökünden PowerShell komutunu çalıştır. Ubuntu WSL içinde Bash ve G++ yeterlidir. Linux'ta doğrudan `bash simulator/run.sh` kullan.

```powershell
wsl.exe -d Ubuntu --exec bash simulator/run.sh
```

Komutları tek tek gir. Yazarken zaman durur. Aşağıdaki örnekte uzun dokunmanın sonunda ifade AFFECTION olur. Bırakınca gözler yarıya kadar açılır ve son adımda geçici gülümseme kaybolur.

```text
press
wait 800ms
release
wait 500ms
wait 2500ms
```

| Komut | Etkisi |
| --- | --- |
| `touch` / `long` | 200 ms / 800 ms dokunur ve otomatik bırakır. |
| `press` / `release` | Dokunmayı başlatır / bitirir. Araya `wait` ekleyerek süreyi sen belirlersin. |
| `face` / `lost` | Yüzün görünmesini / kaybolmasını bildirir. |
| `sound` | 1500 ms süren ses tepkisini başlatır. |
| `battery 20` | Pil seviyesini 0–100 arasında ayarlar. Simülatörde %20 ve altı düşük pil sayılır. |
| `wait 2` / `wait 350ms` | Tam sayı olarak saniye / milisaniye ilerler. |
| `status` / `help` / `quit` | Durumu gösterir / komutları listeler / çıkar. |

Her açılışta yeni oturum başlar. Dokunma efekti satırı göz, gülümseme ve kalpler için geçici animasyon değerlerini gösterir. Simülatörü bir kez derledikten sonra terminal testlerini Ubuntu'daki Python 3 ile çalıştırabilirsin.

```powershell
wsl.exe -d Ubuntu --exec python3 test/check_simulator.py -v
```

## Ortak C++ motoru

```cpp
// Drive the same engine without sensors or real-time waits.
#include "engines/PersonalityEngine.hpp"

void example() {
    Pet pet;
    PersonalityEngine engine(pet);
    engine.handle({EventType::TOUCH_START, 0});
    engine.handle({EventType::TOUCH_END, 200});       // HAPPY
    engine.handle({EventType::SOUND_DETECTED, 300});  // SURPRISED
    engine.update(1800);                             // HAPPY
}
```

## Emoş’un dokunma tepkisi

![Emoş gözlerini kapatıp gülümser, üç kalp yükselir ve gözleri yavaşça açılır.](docs/touch-preview.svg)

[Animasyonu tarayıcıda aç](docs/touch-preview.svg). Altı saniyelik döngüde dokunma 750 ms'de başlar ve 2500 ms'de biter. Görsel, motorun 50 ms aralıklarla ürettiği değerleri kullanır. `engine.touchFrame()` güncel görsel tepkiyi verir. `pet.mood()` karakterin ruh halini döndürür.

## Windows ve VS Code

Proje klasörünü VS Code'da aç. PowerShell terminalinde Python, Git ve MinGW G++ erişimini kontrol et. PlatformIO Core için ilk kurulumda aşağıdaki komutları çalıştır. Bu çalışma klasöründe sanal ortam zaten oluşturuldu.

```powershell
python --version
git --version
g++ --version
python -m venv .venv
.\.venv\Scripts\python.exe -m pip install platformio==6.2.0
```

İlk derlemede paketler indirilir. Komutlar proje kökünden çalıştırılır.

```powershell
.\.venv\Scripts\python.exe test/check_config.py -v
.\.venv\Scripts\pio.exe test -e native
.\.venv\Scripts\pio.exe run -e esp32s3
```

İlk komut bellek yapılandırmasını sınar. İkincisi bilgisayarda Unity testini çalıştırır. Son komut yalnızca ürün yazılımını derler. Fiziksel bağlantı gerekmez. Windows çalıştırma kısıtlaması varsa yerel derlemeyi ayrı sınamak için `.\.venv\Scripts\pio.exe test -e native --without-testing` kullan. Bu komut testin geçtiğini göstermez.

## Ubuntu WSL ile yerel test

Windows uygulama denetimi yeni test programını engellerse aynı kaynakları Ubuntu üzerinde derleyebilirsin. Ubuntu WSL içinde GCC ve G++ gerekir. İlk komut Unity kaynaklarını PlatformIO ile hazırlar. İkinci komut Linux test programını oluşturup çalıştırır.

```powershell
.\.venv\Scripts\pio.exe test -e native --without-testing
wsl.exe -d Ubuntu --exec bash -c 'set -e; unity=.pio/libdeps/native/Unity/src; mkdir -p .pio/build/linux; gcc -c $unity/unity.c -o .pio/build/linux/unity.o; g++ -std=c++11 -Wall -Wextra -Werror -Iinclude -I$unity src/core/*.cpp src/engines/*.cpp test/test_native/test_main.cpp .pio/build/linux/unity.o -o .pio/build/linux/pet_tests; .pio/build/linux/pet_tests'
```

## Belgeler

- [Mimari ve bellek düzeni](docs/architecture.md)
- [Aşama planı](docs/roadmap.md)
- [Donanım beyanları ve fiziksel testler](docs/hardware.md)
- [Phase 5.2 pin haritası ve GPIO kısıtları](docs/pinout.md) · Henüz atamaya açık pin yok.
- [İlerleme ve test sonuçları](docs/progress.md)

`.gitignore` yerel Python ortamını, PlatformIO çıktılarını ve editör ayarlarını Git dışında tutar.
