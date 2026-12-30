# Faz 1 | Kaynak ve kullanım kaydı

Üçüncü taraf lisansları sürüm ve kaynak bazında değerlendirilir. Bu envanter, projenin oyun olarak dağıtılmasında kullanılacak varlıkları kaynak dosyaların ayrı dağıtımından ayırır.

| Aday | Kanıt | Karar |
| --- | --- | --- |
| İlk Sketchfab F-16E/F | [Yayın ve API incelemesi](../SourceArt/Aircraft/F16/README.md) · yayında CC BY 4.0, indirme için oturum gerekiyor. | Erişim kısıtı ve dosya doğrulaması nedeniyle elendi. |
| Yerel F-16 GLB | [Kayıtlı kaynak kimliği](../SourceArt/Aircraft/F16/README.md) ve [BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/) | Ticari kullanım koşulunu karşılamıyor. Dosya çalışma alanı dışında. |
| [FlightGear F-16](https://github.com/NikolaiVChr/f16) | Depo GPL-2.0 etiketi taşıyor. [Epic EULA §6(c)](https://www.unrealengine.com/eula/unreal) GPL için uyumluluk sınırı koyuyor. | UE içeriğine alınmadı. |
| [BlendSwap](https://blendswap.com/blend/30441), Poly Pizza ve OpenGameArt | Açık indirme ile doğrulanabilir kaynak ve uygun lisans tek pakette doğrulanamadı. | Erişim veya kaynak kaydı eksik adaylar elendi. |
| Özgün uçak ve arazi | Proje için üretilen geometri, boya, pist işaretleri ve çevre geometrisi. Kullanım kaydı dosya bazında tutulur. | Prototipte üçüncü taraf doku, ses, müzik ya da uçak paketi gereksinimini azaltır. |
| Unreal Engine 5 | [Epic UE lisansı](https://www.unrealengine.com/eula/unreal) §1, §4 ve §6. Yerleşik motor sınıfları, temel motor materyalleri ve eklentileri. | Oyuna gömülü kullanım. Motor içeriği bağımsız varlık paketi olarak dağıtılmaz. Ticari ürün teslimi öncesi geçerli ürün bildirim ve ödeme koşulları ayrıca değerlendirilir. |

Model geometrisinin kaynağı, gövde üzerindeki işaretler ve markalar ayrı kontrol edilir. Prototip için üçüncü taraf logoları, gerçek birlik armaları veya başka oyunlardan çıkarılmış içerik kullanılmaz.

## Seçilen varlık

**IT-F16-P01** · 3D Artist tarafından bu çalışma alanında özgün olarak oluşturuldu. [Kaynak ve kullanım belgesi](../SourceArt/Aircraft/F16/ADAY.md) ile [üretim betiği](../SourceArt/Aircraft/F16/build_f16.py) birlikte saklanır. Boss, bu sürümün proje içi prototip ve ilerideki ticari oyun kullanımı için teknik seçimini yaptı. Aşama 4 öncesinde aktarım kopyasının SHA-256 eşleşmesi kontrol edilecek.

Hangar, pist, kule, pist numaraları ve çevre için proje içinde üretilecek temel geometriler kullanılacak. Faz 1 için kaplama paketi, harici ses kütüphanesi veya ücretli eklenti gerekmiyor.
