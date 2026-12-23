# AI-Pocket-Pet çalışma talimatları

## Her yeni sohbetin başında

1. Önce proje hafızası olan [docs/progress.md](docs/progress.md) dosyasını oku.
2. İlgili kaynakları, testleri ve belgeleri incele. Güncel durumu `git status`, son commit'ler ve çalışma ağacındaki değişikliklerle karşılaştır. Commit edilmemiş çalışmaları da dikkate al.
3. Kayıt ile proje arasında fark varsa doğrulanabilen durumu esas al ve kaydı düzelt. Tamamlanan işi tekrarlama. Yarım kalan onaylı aşamadan devam et. Aşama tamamlanmışsa sonraki aşama için kullanıcı onayını bekle.

## Geliştirme

- Aşamaya başlamadan önce amacı, öğrenilecek kavramları, değişecek dosyaları ve yaklaşımın gerekçesini Türkçe açıkla. Kod yorumlarını İngilizce yaz.
- [Yol haritasındaki](docs/roadmap.md) kapsamı ve [mimariyi](docs/architecture.md) koru. Mevcut adlandırmayı sürdür. Türlerde ve ilgili dosya adlarında PascalCase, işlevlerde camelCase, özel üye değişkenlerinde sondaki alt çizgi ve olay sabitlerinde UPPER_SNAKE_CASE kullan.
- Ortak C++ mantığını Arduino ve donanım sürücülerinden bağımsız tut. Simülatörde aynı motorları kullan. Doğrulanmış kart şeması olmadan GPIO atama. Satıcı beyanlarını ve fiziksel ölçümleri [donanım günlüğünde](docs/hardware.md) ayrı tut.

## Her aşamanın sonunda zorunlu kayıt

**Her aşama sonunda `docs/progress.md` dosyasını güncelle.** En üstteki güncel özeti yenile ve geçmiş sonuçları koruyarak tarihli aşama kaydına aşağıdakileri işle.

1. Projenin amacı ve mevcut mimari, bileşenler arasındaki veri akışı
2. Tamamlanan, devam eden ve onay bekleyen aşamalar
3. Oluşturulan veya değiştirilen dosyalar ve sorumlulukları
4. Teknik kararlar ve gerekçeleri
5. Derleme ve test ortamları, beklenen ve gerçekleşen sonuçlar
6. Bilinen hatalar, eksikler, donanım kısıtları ve doğrulanamayan noktalar
7. Bir sonraki aşamada yapılacak işler

Başarılı, başarısız, engellenmiş ve yapılmamış kontrolleri ayır. Doğrulanmamış işlemleri tamamlanmış gösterme. Derleme başarısını fiziksel test olarak kaydetme. Çalışma yarım kalırsa engeli ve devam noktasını da kaydet.

Kullanıcıya dosyaların görevlerini, veri akışını, test sonuçlarını ve açık noktaları özetle. Uygun bir Git commit mesajı öner. **Bir sonraki aşamaya geçmeden önce kullanıcının onayını bekle.**
