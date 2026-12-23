# AI-Pocket-Pet

ESP32-S3 tabanlı dijital evcil hayvan için Phase 2 kişilik motoru. `Pet` modeli mutluluk, enerji ve sevgiyi 0–100 aralığında tutar. `PersonalityEngine` zaman damgalı dokunma, yüz, ses ve batarya olaylarını işler. Arduino giriş kodu henüz motoru veya çevre birimlerini çalıştırmaz.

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

## Mimo’nun dokunma tepkisi

![Mimo gözlerini kapatıp gülümser, üç kalp yükselir ve gözleri yavaşça açılır.](docs/touch-preview.svg)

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
- [İlerleme ve test sonuçları](docs/progress.md)

`.gitignore` yerel Python ortamını, PlatformIO çıktılarını ve editör ayarlarını Git dışında tutar.
