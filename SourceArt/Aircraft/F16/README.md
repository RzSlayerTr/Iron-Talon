# F-16 | Kaynak ve lisans incelemesi

**Karar · Entegrasyon beklemede.** Seçilen yayının kimliği ve ilan edilen lisansı doğrulandı. Bu klasörde yalnızca inceleme kaydı var. Kullanıcıdan alınacak kaynak paketi ve kullanım onayı bekleniyor.

Kontrol anı `2026-12-29T21:34:34+03:00`. Başlangıç metninin 4. bölümündeki bağlantı ile yerel GLB'nin `asset.extras.source` değeri ayrı ayrı kontrol edildi. İlk sayfa kontrolünde her iki yayın başlığı ile lisans bağlantısı da Sketchfab API kayıtlarıyla eşleşti. Son sorguda HTML sayfaları HTTP 202 döndürdü. Aşağıdaki tabloda API kayıtları kullanıldı.

| Alan | A · Başlangıç metninde seçilen | B · İndirilenler’deki GLB |
| --- | --- | --- |
| Yayın | [Lockheed Martin F-16e/f "Fighting Falcon"](https://sketchfab.com/3d-models/lockheed-martin-f-16ef-fighting-falcon-d54c72e055a647ad9173e01548e50db3) | [F-16 Fighting Falcon - Fighter Jet - Free](https://sketchfab.com/3d-models/f-16-fighting-falcon-fighter-jet-free-f0b00989e5634764848ef2c235c64db5) |
| Yayıncı | [andertan](https://sketchfab.com/andertan) | [bohmerang](https://sketchfab.com/bohmerang) |
| Kaynak kimliği | [`d54c72e055a647ad9173e01548e50db3`](https://api.sketchfab.com/v3/models/d54c72e055a647ad9173e01548e50db3) | [`f0b00989e5634764848ef2c235c64db5`](https://api.sketchfab.com/v3/models/f0b00989e5634764848ef2c235c64db5) |
| Yayındaki lisans | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) | [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/) |
| Yayımlanan yüz sayısı | 35.478 | 30.272 |
| Dosya düzeyinde kanıt | Kaynak paket eksik | GLB başlığı, gömülü üretici, URL ve lisans okundu. |
| Kullanım durumu | Paketi incele, onay bekle | Farklı eser. Proje dışında tutuluyor. |

**Bulgular.** Ana metin A için CC BY-NC-SA belirtiyor. İncelenen tarihte A'nın yayın kaydı CC BY 4.0 gösteriyor. B'nin gömülü lisansı kendi yayınıyla tutarlı. Yayın kimlikleri farklı olduğu için B'nin dosyası, kokpit bulguları veya lisansı A'ya aktarılamaz. İlk belgedeki lisans ifadesinin neden farklı olduğu bilinmiyor.

**Yerel dosya.** `f-16_fighting_falcon_-_fighter_jet_-_free.glb` · 24998704 bayt. SHA-256 değeri aşağıda. Yeniden inceleme sırasında GLB kimliği ile bu özeti birlikte kontrol et.

`ac9ad41f22133ff930a7be1421dd6f0335fa4c28e6c3c8efc5ea73dbe1ebf53c`

**Kaynağa erişim.** A için Sketchfab kaydında `isDownloadable=true`. Oturumsuz [indirme isteği](https://api.sketchfab.com/v3/models/d54c72e055a647ad9173e01548e50db3/download) HTTP 401 döndürdü. [Sketchfab indirme akışı](https://sketchfab.com/developers/download-api/downloading-models) oturum gerektiriyor. Taranan proje, indirilenler, belgeler, tasarım klasörleri ve eklerde A ile eşleştirilebilen bir paket bulunamadı. Özgün dosya biçimi ve paket içeriği bilinmiyor.

## Kabul için gerekli kanıtlar

1. **Kullanıcı ve Boss** · A’nın yayın sayfasından edinilmiş orijinal paketi, varsa lisans ve atıf dosyalarıyla birlikte proje dışında incelemeye alır. İndirme tarihi, URL ve SHA-256 kaydedilir. Dönüştürülmüş tek bir GLB sunuluyorsa orijinal paketle bağlantısı ayrıca belgelenir.
2. **Boss** · Paket, yayıncı, model kimliği ve lisans kaydını karşılaştırır. CC BY 4.0, koşullarıyla ticari kullanıma izin verir. Atıfta eser adı, üretici, kaynak, lisans bağlantısı ve yapılan değişiklikler kaydedilir. Ek haklar ve üçüncü taraf içerikleri ayrıca kontrol edilir. B'nin CC BY-NC-SA 4.0 kaydı ticari kullanımı kapsamıyor. Uyarlamalar paylaşılırsa aynı lisans koşulları gözetilir.
3. **3D Artist** · Kimlik ve inceleme izni netleşince orijinali korur. Ayrı çalışma kopyasında geometri, ölçek, eksen, UV, dokular, PBR, kokpit, görüş, yüzeylerin ayrımı, pivotlar, iniş takımı ve animasyon uygunluğunu inceler. UE aktarım risklerini ve değişiklik listesini kaydeder. Teknik uygunluk, sahne ve aktarım testiyle doğrulanır.
4. **QA ve Boss** · Eşleşme ve hak kaydı incelenir. Her uyuşmazlıkta aktarım durur. Kaynak yönergedeki ticari kullanım kısıtını kaldırmak, modeli değiştirmek veya ticari sürüme almak için kullanıcı kararı gerekir. Aşama 4'teki entegrasyon öncesinde önceki aşamaların PASS sonucu da aranır.

[Lisans koşulları · BY 4.0](https://creativecommons.org/licenses/by/4.0/) · [BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/) · [GDD](../../../Docs/GDD_v1.1.md) · [Aşama 1](../../../Docs/ASAMA_1.md)
