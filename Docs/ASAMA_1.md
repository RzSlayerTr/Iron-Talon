# Iron Talon | Aşama 1 hazırlıkları

**İlk inceleme · BLOCKED** · GDD v1.1 taslağı hazır. Tasarım onayı ve seçilen modelin kaynak paketi bekleniyor. Proje teknik temele geçmedi.

**Güncelleme** · Kullanıcı GDD v1.1’i onayladı ve eşdeğer F-16 kaynak seçimini ekibe verdi. Aşağıdaki ilk envanterin ardından güncel bulgular [Faz 1 kaydında](QA/FAZ_1.md) tutuluyor.

## İlk hazırlık kayıtları

| İş | Kanıt | Sonuç |
| --- | --- | --- |
| Çalışma alanı | [İlk envanter](../BASLANGIC_RAPORU.md) | İlk incelemede yalnızca Git verisi bulundu. Kök rapor başlangıç anını gösterir. Güncel durum bu sayfada. |
| Kaynak belge | [Ana metin](Baslangic_Metni.txt) | Gönderilen ek ve İndirilenler’deki v2.1 adlı dosyanın SHA-256 değerleri eşit. Ana metnin başlığı v2.0. Eski Jet Flight Simulator metni taslak için kullanılmadı. |
| Oyun tasarımı | [GDD v1.1](GDD_v1.1.md) | Önceki GDD eksikliği için kullanıcı yeni taslak oluşturulmasını onayladı. Taslağın içerik onayı ayrıca bekleniyor. |
| Ekip | Boss yönergesi ve altı mevcut uzman profili | Game Designer ile taslak yazıldı. Ajan ayarları proje dışında tutuldu. |
| Donanım ve araçlar | [Doğrulanan ortam ve MCP testi](../BASLANGIC_RAPORU.md) | Ryzen 5 5500, RTX 4060, 16 GB RAM, SSD ve Windows 11 Pro temel alındı. Blender 5.3, UE 5.9, UnrealBuildTool, MSVC ve Windows SDK bulundu. UE derlemesi ve performans ölçümleri bekliyor. |
| F-16 arşivi | [Kaynak kimlikleri, yerel dosya özeti ve kullanım koşulları](../SourceArt/Aircraft/F16/README.md) | Yerel dosyanın başka bir yayına ait olduğu doğrulandı. Seçilen modelin kaynak paketi ve lisans eki bekleniyor. |
| QA | [Bağımsız kontrol kaydı](QA/GDD_v1.1.md) | Belge incelemesi ile aşama geçişi ayrı değerlendirilir. |

## Klasör düzeni

| Yol | İçerik ve sorumlu |
| --- | --- |
| `Docs/` | Başlangıç belgesi, GDD, hazırlık ve karar kayıtları. Boss ile Game Designer yönetir. |
| `Docs/QA/` | QA incelemeleri ve sonraki aşama test sonuçları. |
| `SourceArt/Aircraft/F16/` | Kaynak envanteri ve onay sonrası özgün sanat dosyaları. 3D Artist, kaynak ile düzenlenebilir çalışma kopyasını ayrı tutar. |
| `Game/` | Aşama 2'de açılacak UE projesi için ayrıldı. Coder, proje açıldığında Config, Content ve gerekiyorsa Source dizinlerini motorun yapısına göre düzenler. |

## Geçiş koşulları

Teknik temele geçiş için onaylı GDD, kaynak kaydı, ücret ödemeden ticari kullanıma uygun dosya, 3D Artist incelemesi ve bağımsız QA sonucu gerekir. Bu koşulları Boss denetler. Projeye alınacak dosya ile teknik incelemesi yapılan sürüm aynı olmalıdır.

## Görev sırası

[GDD §11](GDD_v1.1.md) sekiz aşamayı tanımlar. Faz 1, uçuş döngüsüne öncelik verir. İlk altı aşama sırasıyla hazırlanır. UI, ses ve teslim testleri kendi aşamalarında değerlendirilir. Her kararda önceki kayıt korunur.
