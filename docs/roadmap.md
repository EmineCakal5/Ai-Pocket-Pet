# AI-Pocket-Pet geliştirme sırası

Her aşamanın sonunda test sonuçlarını ve açık noktaları kaydet. Sonraki aşamaya kullanıcı onayıyla geç.

| Aşama | Çıktı ve tamamlanma ölçütü |
| --- | --- |
| 0 · Başlangıç | Ayrı derleme ve test ortamları, Flash düzeni, mimari ve doğrulama günlüğü. Güncel sonuçlar [ilerleme kaydında](progress.md). |
| 1 · Çekirdek | Mood ve Pet, başlangıç değerleri, seviye sınırları, durum geçişleri ve sınır testleri |
| 2 · Kişilik ve etkileşim | Zaman damgalı olaylar, kısa ve uzun dokunma, bırakma, hareketsizlik ve çakışma testleri |
| 3 · Terminal simülatörü | Aynı motorla dokunma, yüz, ses, batarya ve sanal saat senaryoları |
| 4 · Animasyon | Altı ruh hali, göz kırpma, göz ve ağız geometrisi, yumuşak geçişler ve çözünürlükten bağımsız çizim testleri |
| 5 · Donanım | Malzemeler ve kesin bağlantılar hazır olduğunda kartı, bellekleri, ekranı ve dokunmayı ayrı ayrı doğrula. [Donanım günlüğünü](hardware.md) güncelle. |
| 6 · Görüntü ve ses | Sensör ve model uyumluluğu doğrulandıktan sonra yüz takibi, ses tepkisi ve kaynak ölçümleri |
| 7 · Kalıcılık ve güç | Preferences/NVS kayıt ve geri okuma, yazma sıklığı, batarya ölçümü ve güç modları |
| 8 · Son kontrol | Entegrasyon, hata durumları, bellek ve hız ölçümleri, şema ve kullanıcı kılavuzu |
