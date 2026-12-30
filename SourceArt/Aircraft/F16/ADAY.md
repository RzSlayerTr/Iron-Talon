# F-16 | Faz 1 için özgün uçuş modeli

**Aday kimliği IT-F16-P01.** 3D Artist, Iron Talon için tek motorlu F-16 siluetini Blender'da parametrik kesitlerden oluşturdu. Boss, bu alternatifi prototip için seçti. Bu kayıt [önceki iki dış modelin incelemesinden](README.md) bağımsızdır.

## Köken ve kullanım

| Alan | Kayıt |
| --- | --- |
| Üretim | Bu klasördeki [build_f16.py](build_f16.py) kaynak betiği Blender'ın boş sahnesinde geometriyi ve on materyali sıfırdan kurar. |
| Harici içerik | Üçüncü taraf model, tarama, oyun dosyası, doku, amblem, yazı tipi, ses, kütüphane kodu veya çevrimiçi geometri kullanılmadı. Önceki GLB'den geometri ve veri aktarılmadı. |
| Kullanım kararı | Proje içinde düzenleme, prototipe ekleme ve ticari oyunda kullanım için üçüncü taraf model ücreti, atıf veya paylaşım koşulu bulunmuyor. Proje sahibi adına kamuya açık lisans atanmadı. |
| Hak sınırı | Kullanıcı ile OpenAI arasındaki çıktı hakları, geçerli sözleşmeye ve uygulanabilir hukuka bağlıdır. [OpenAI kullanım koşulları, içerik sahipliği](https://openai.com/policies/terms-of-use/). Bu kayıt üreticinin marka haklarını, resmî onayını veya bir münhasırlık garantisini kapsamaz. Üzerinde gerçek üretici işareti bulunmuyor. |

### Elenen dış kaynaklar

- [GreenMotion, F16 jet fighter](https://blendswap.com/blend/16639) CC0 olarak listelendi. Erişim denemesi HTTP 403 döndürdü. Paket içi kanıt elde edilemedi.
- [Meshy F-16 arşivi](https://www.meshy.ai/tags/f16) ve [Pinshape CC0 örneği](https://pinshape.com/items/21832) indirme için hesap istiyor. Poly Pizza ve OpenGameArt aramasında doğrulanabilir doğrudan bir kaynak paketi saptanamadı.
- GDD'de geçen Sketchfab yayını ve İndirilenler'deki başka üreticinin GLB'si [ayrı kayıtta](README.md) incelendi. Bu klasördeki yeni modelin onlarla kaynak bağı bulunmuyor.

## Kaynaklar ve yeniden üretim

| Dosya | Kullanım |
| --- | --- |
| [F16.blend](F16.blend) | Düzenlenebilir, metrik sahne. Hareket parçaları ayrı mesh ve pivotlar olarak saklanır. |
| [F16.glb](F16.glb) | glTF 2.0 araçlarında görsel kontrol. Standart Y yukarı dönüşümü kullanır. |
| [F16.json](F16.json) | UE için proje içi konum, ayrık normal, pivot, üçgen ve malzeme verisi. |

Kaynakları yeniden üretmek için betiği ve boş bir çıktı dizinini birlikte kullan. Mevcut çıktının üstüne yazma. Blender 5.3 arka plan komutu:

```powershell
& 'C:/Program Files/Blender Foundation/Blender 5.3/blender.exe' --background --factory-startup --python-exit-code 2 --python build_f16.py
```

## Teknik inceleme

- **Koordinat sistemi.** Blender ve JSON metre kullanır. X buruna, Y pilotun soluna ve Z yukarıya bakar. Zemin düzlemi z=0. Mesh sınırları X −6,81…8,36 m, Y ±4,941 m, Z 0,00154…5,03 m. Tasarım ölçeği yaklaşık 15,17 × 9,88 × 5,03 m. Bu ölçüler prototip görseli içindir. Uçuş fiziği parametresi oluşturmaz.
- **Kokpit.** Göz noktası (3,8 / 0 / 2,73) m. Ayrı cam yüzeyi `Glass` için birinci şahısta gizleme, dış kamerada saydam materyal önerilir. Gösterge paneli, iki ekran, koltuk, çerçeve ve yan konsollar gövdede. HUD kullanımı UE testini bekliyor.
- **Fizikten ayrım.** Görsel yüzeyleri çarpışma kaynağı yapma. Pawn'ın basit gövde ve teker temaslarını ayrı tut. Ölçülen teker alt sınırları burunda 1,54 mm, iki ana tekerde 2,18 mm. Lastik kesitlerinin çokgen yaklaşımından kaynaklanan bu fark temas hesabına eklenmemeli.
- **Materyaller ve UV.** Renkler, metal ve pürüzlülük değerleri malzemeye gömülü. Doku, UV açılımı, ışık haritası veya özel LOD yok. Panel ayrıntıları geometriyle verilmiştir. UV gerekiyorsa ayrı türevde hazırlanmalı. Basit materyalle başla, ek LOD ve ışık haritasına ölçümle karar ver.
- **Hareket.** `Flaperon_L/R` ve `Tail_L/R` Y, `Rudder` yaklaşık Z, `Gear_N/L/R` Y ekseninde kendi kökünden dönebilir. `Wheel_N/L/R` kendi aksı çevresinde Y dönüşü kullanır. GLB'de tekerler ilgili takımın altındadır. JSON düz dünya koordinatı kullandığı için teker hareketi üst takım dönüşüyle birleştirilir. Model başlangıçta iniş takımları açık gelir. İçeri toplama boşlukları, kapaklar, mekanik limitler ve animasyon klipleri modellenmedi. Prototipte takımlar toplanınca görsel gizleme gerekir.
- **Sınırlar.** Gövde ve kanat birleşimleri ayrı kesişen yüzeylerdir. Mesh baskı ve ayrıntılı parçalanmaya yönelik kapalı bir katı değildir. Dış görünüş ve koltuk, uçuş prototipi seviyesindedir.

### JSON sözleşmesi

`units` değeri `m`. `pilot`, her `pivot` ve `vertices` değerleri Blender dünya koordinatlarındadır. `normals` aynı sıradaki birim vektörlerdir. `triangles` satırı üç sıfır tabanlı köşe indeksi ve bir global malzeme indeksinden oluşur. `materials` öğeleri ad, lineer RGBA, metallic ve roughness içerir. UE yerel konumu için önce kendi pivotunu çıkart, sonra (x, −y, z) × 100 uygula. Normalde sadece Y yönü değişir. El yönü değiştiğinde yüz sarımını UE ön yüz kuralıyla doğrula.

## Blender doğrulaması

| Test | Sonuç | Kanıt |
| --- | --- | --- |
| Boş sahneden üretim | PASS | Blender 5.3 başsız çalıştı. 13 grubun tümünde mesh doğrulandı, kaynak ve iki aktarım dosyası oluştu. |
| GLB dönüş turu | PASS | Yeni Blender sahnesine içe aktarıldı. 13 mesh, 10 materyal, 7.776 üçgen ve parça merkezleri korundu. |
| JSON yapısı | PASS | 8.082 normal ayrımlı köşe, 7.776 üçgen. Malzeme ve köşe indeksleri aralıkta. Birim normaller kontrol edildi. Sıfır alanlı üçgen sayısı 0. |
| Kamera | PASS, sınırlı | Pilot gözünden ileri doğrultuda ve −0,04, −0,08, −0,12 düşey eğimlerde ilk geometri saydam camdı. Dış görünüş Blender Cycles ile incelendi. |
| FM-01 | Bekliyor | UE ölçek, kamera, iniş takımı geçişleri ve HUD testi Aşama 4 kapsamındadır. |

Dosya SHA-256 kayıtları [SHA256SUMS](SHA256SUMS) içinde. Özetler aktarılan sürümü tanımlar.
