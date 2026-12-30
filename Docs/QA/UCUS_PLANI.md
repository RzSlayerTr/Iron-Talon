# Faz 1 | Uçuş denemesi

İlk hedef, kalkıştan sonra serbestçe dönüp aynı piste geri gelebilen bir prototip. Otomatik denemelerdeki durum atamaları ayrı test başlatma koşullarıdır. Tam turda jetin koordinatlarını değiştirerek inişe yardım edilemez.

## Sınanacak davranış

| Deneme | Başlangıç ve girdi | Başarı kanıtı |
| --- | --- | --- |
| Taksi | İlk doğma noktasında motoru çalıştır, düşük gazla ilerle, sağa ve sola dön, frenle. | Açık bir geçitten piste çıkılır. Dururken aynı noktada kalınır. |
| Kalkış | Freni bırak, gazı artır. Önce düz git, sonra fareyle yukarı hedef ver. | Tekerler yüzeyden ayrılır. Pist sonundan önce pozitif tırmanış gözlenir. Tek karede hız ve irtifa sıçramaz. |
| Tırmanış ve dönüş | Aynı hızdan düz uçuş ve tırmanış dene. Yatış komutunu iki farklı hızda yinele. | İrtifa ve enerji farkı ölçülür. Yatış yönünde rota değişir. El serbest bakıştayken fare kumandaya sızmaz. |
| Düşük hız | Güvenli oyun içi irtifada gaz kesip kumanda isteğini sürdür. Ardından burnu aşağı yöneltip hız kazan. | Kaldırma yetersiz kaldığında irtifa azalır. Hız arttıktan sonra uçuş kontrolü geri gelir. |
| Dönüş ve iniş | Pist doğrultusuna dön, gazı azalt, takımları aç, alçal ve tekerlek frenini kullan. | Normal temas, teker üstünde yavaşlama ve pist içinde kontrollü duruş aynı durum geçmişinde izlenir. |
| Hatalı yaklaşma | Normal iniş, yüksek düşey hız, kapalı takım ve pist dışı teması ayrı koşullarda dene. | Hatalı iniş başarılı sayılmaz. Yüzey üzerinde kalan uçak aniden uzak bir noktaya taşınmaz. |
| Harita | Her iki kamerada taksi, kalkış, alçak geçiş ve yaklaşma. | Pist boyası, teker teması, uzaktaki tepeler ve yaklaşma doğrultusu tutarlı kalır. Başlangıçta ve rota boyunca yükleme ve çarpışma hataları aranır. |

## Kanıt kuralları

- Aynı kumanda kaydı farklı kare aralıklarıyla çalıştırılır. Hız, gaz, konum, yönelim, yatış, stall, iniş takımı, teker teması ve çarpışma sonucu kaydedilir.
- Fizik SI birimlerinde izlenir. Unreal dünya koordinatlarına aktarımda santimetre kullanılır. Eğim ve irtifa ölçümü yüzey yüksekliğini hesaba katar.
- Ölçülen simülasyon davranışı gerçek uçak performans sertifikası olarak yorumlanamaz. Eğitim amaçlı gerçek uçak prosedürü kapsam dışıdır.
- QA aday sürümün sonuçlarını [aşama kaydına](FAZ_1.md) işler. Görüntü veya insan pilot gözlemi eksikse açıkça belirtilir.
