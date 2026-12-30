# Faz 1.5 Aşama 1 — model QA

30 Aralık 2026. Unreal Engine 5 gerçek GPU çıktısı ve mevcut otomatik testler incelendi.

| Kontrol | Sonuç |
| --- | --- |
| Controls | PASS |
| Flight | PASS |
| Model | PASS — varlık yükleme ve uçuş fiziğinden bağımsızlık |
| Airfield | PASS |
| Circuit | PASS |
| Üçüncü şahıs görsel | Kısmi — model ve dış gövde dokusu görünüyor. Farklı yönlerden ve teker temasından kesin kabul yapılmadı. |
| Kokpit görsel | FAIL — iki yanda görüşü kapatan siyah yüzeyler ve opak yeşil HUD gözlendi. |
| Hareketli parçalar | Test edilmedi — aktarılan model statik ve animasyonsuz. |

Gerçek görüntüler Game/Saved/QA klasöründe Runway.png, Cockpit.png, Taxi.png, Hangar.png, Coast.png ve Approach.png dosyalarındadır. Bunlar test çıktısıdır ve Saved klasörü Git dışında tutulur. Otomatik test geçişi görsel kabul anlamına gelmez. Önden, yandan ve tekerlek hizasından görüntüleme, kokpit düzeltmesi ve kullanıcı görsel onayı gereklidir.

Yeniden kontrol: HUD camı saydam materyalle düzeltildi. Kokpitin iki yanında geniş yüzeyler devam ediyor, bu nedenle kokpit görsel kontrolü henüz başarısız. Güncel görüntü Cockpit.png dosyasındadır.

Son kontrol: ayrı gövde ve iniş takımı bağlantısından sonra Controls, Flight, Model, Airfield ve Circuit yeniden PASS. Güncel Cockpit.png görüntüsünde kamerayı kapatan yan yüzeyler giderildi ve HUD saydam. Teker-pist teması, kapalı takımın gerçek görüntüsü ve önden/yandan inceleme henüz doğrulanmadı. Bunlar ve kullanıcı görsel kabulü açık kalır. Son hata kaydı değişikliği bu testlerden sonra derlenecektir.

Son kaynakla derleme ve Model testi tekrar PASS. Önceki beş regresyon testinden sonra yalnızca eksik varlık hata mesajı değiştirildi. İniş takımı açık ve kapalı statik varlıklar arasında anlık geçiş yapar; katlanma, teker dönmesi ve kontrol yüzeyi animasyonları yoktur. Görsel kullanıcı onayı bekleniyor.
