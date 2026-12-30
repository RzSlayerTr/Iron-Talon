# QA | Iron Talon GDD v1.1 ve Aşama 1

**Son karar · GDD belge kalitesi PASS · Aşama 1 BLOCKED.** İkinci bağımsız inceleme sonunda dört bulgu da kapandı. Tasarımın kabulü kullanıcıya ait.

**İnceleme türü** · Bağımsız belge ve hazırlık kontrolü. İnceleyen mevcut QA ajanı. Tasarım ekibi Boss ve Game Designer. Bulgu düzeltmeleri Coder'a iletildi.

[GDD v1.1](../GDD_v1.1.md) · [Ana metin](../Baslangic_Metni.txt) · [Hazırlık kaydı](../ASAMA_1.md) · [F-16 kaydı](../../SourceArt/Aircraft/F16/README.md)

## İnceleme kapsamı

| Ana metin | Karşılık | İnceleme yöntemi |
| --- | --- | --- |
| §1, §4–9 | GDD §1–7 ve §10 | PC, tek oyuncu, tek F-16, serbest uçuş, iki kamera, Mouse Aim, hasar, dünya, arayüz ve ses gereksinimlerini karşılaştır. |
| §2, §11, §13 | GDD §11–12 ve Aşama 1 kaydı | Ekip, onaylar, üç düzeltme sınırı, çalışma alanı, arşiv ve aşama geçişini denetle. |
| §3, §12, §14 | GDD §8–9 | Doğrulanmış donanımı, fizik ile görsel ayrımını ve render karşılaştırma yöntemini kontrol et. |
| §10 | GDD §11 | Sekiz aşamadaki çıkış koşullarını ve erken testlerin bağımlılıklarını izle. |

## İlk inceleme

**Belge FAIL · Aşama 1 BLOCKED.** QA ilk okumada dört bulgu bildirdi. Boss düzeltme görevini Coder'a verdi.

| Bulgu | Önem | Beklenen düzeltme |
| --- | --- | --- |
| B-01 | Yüksek | Erken kamera, HUD ve uçuş akışı kontrollerini tam KK-03, AS-02 ve AK-01 çalıştırmalarından ayır. Gerekli içerik ve menünün hazır olduğu aşamada tam senaryoyu tekrarla. |
| B-02 | Orta | GDD'nin içerik onayının beklendiğini açıkça belirt. |
| B-03 | Orta | HUD için iniş takımı göstergesini kullanıcı kararıyla ilişkilendir. |
| B-04 | Düşük | Kritik hasarda duman veya patlama gereksinimini koru. Onaylı çevre öğelerini dünya testine bağla. |

**Doğrulanan kanıtlar.** Başlangıç eki, indirilen ana metin ve proje referansının SHA-256 değerleri eşleşti. Yerel GLB'nin gömülü kaynak kimliği, dosya adı, üreticisi, lisansı ve SHA-256 değeri arşiv kaydına uydu. Ana metnin seçtiği model kimliği farklı. Kaynak dosya ve UE içerik taramasında projeye alınmış model bulunmadı.

**Oyun testleri · Çalıştırılmadı.** 22 test tanımı tasarım kanıtıdır. UE projesi, oynanabilir uçuş, kokpit, model aktarımı, ses ve performans için uygulama sonucu bekleniyor.

## İkinci inceleme

| Kontrol | Sonuç | Kanıt |
| --- | --- | --- |
| B-01 · Test sırası | PASS | GDD §11 ve hazırlık planında kısmi denemeler tanımlandı. Taksi ve yatışta KK-03 Aşama 6'da, menülü AK-01 ve tam AS-02 Aşama 7'de çalışır. Aşama 8'de teslim sürümünde tekrarlanır. |
| B-02 · Tasarım onayı | PASS | §12 taslak kabulünü ve F-16 kullanım kararını ayrı kullanıcı kararları olarak tutuyor. |
| B-03 · HUD | PASS | §7–8 gösterge kapsamını onaya bağlıyor. |
| B-04 · Hasar ve çevre | PASS | §5–6 onaylı çevre öğelerini ve kritik hasarın görünür sonucunu içeriyor. |
| Yapı ve kapsam | PASS | 14 kaynak bölümü, 12 GDD bölümü, 8 aşama, 22 benzersiz test tanımı ve 20 yerel bağlantı kontrol edildi. |
| Talimat bütünlüğü | PASS | Boss çalışma yönergesi, altı uzman TOML dosyası ve Codex yapılandırması için işlem öncesi ve sonrası SHA-256 değerleri aynı. |

## Aşama 1'in yeniden incelenmesi

**BLOCKED** · Kullanıcının GDD içerik kararı ile seçilen F-16E/F'nin kaynak paketi bekleniyor. Paket geldiğinde dosya kimliği, lisans, kullanım kararı ve 3D Artist incelemesi kayda geçmeli. QA bunları yeniden kontrol ettikten sonra aşama kararı güncellenir. Aşama 2–8 için oyun içi test sonucu yok.
