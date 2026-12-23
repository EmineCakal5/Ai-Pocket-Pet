# AI-Pocket-Pet

ESP32-S3 tabanlı dijital evcil hayvan için Phase 0 geliştirme ortamı. Bu sürümde yalnızca derleme ve test altyapısı bulunur.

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

## Belgeler

- [Mimari ve bellek düzeni](docs/architecture.md)
- [Aşama planı](docs/roadmap.md)
- [Donanım beyanları ve fiziksel testler](docs/hardware.md)
- [İlerleme ve test sonuçları](docs/progress.md)

`.gitignore` yerel Python ortamını, PlatformIO çıktılarını ve editör ayarlarını Git dışında tutar.
