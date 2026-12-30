# Faz 1 | Tasarım ve ölçüm notları

## Girdiden görüntüye

Eylem eşlemeleri [DefaultInput.ini](../Game/Config/DefaultInput.ini) içindedir. Prototipte oyuncunun hangi tuşa bastığı ile oyundaki eylemi ayrı tutmak için UE PlayerInput kullanılır. Yeniden eşlemek için eylemin Key alanını değiştirip oyunu yeniden aç. Yeni bağın aynı bağlamdaki başka bir eylemle çakışmadığını kontrol et. Oyun içi tuş ayar ekranı Aşama 7 kapsamındadır.

Klavye gaz hedefini değiştirir. Fare hareketi, uçuş için yatış ve yükseliş hedefi veya yalnızca kamera bakışı üretir. Başlangıçta kameralar uçağın köküne bağlıdır. Kontrol doğrulamasında yatış açısı test düzeneğinden verilir. Görsel modelin sahnede bulunması bu kontrolün ön koşulu değildir.

## İnceleme ortamı

UE5 Editor hedefi ile Windows Development sürümü esas alınır. Referans donanım [ilk raporda](../BASLANGIC_RAPORU.md) kaydedildi. Uygulama ile [onaylı tasarım](GDD_v1.1.md) arasındaki farklar [QA günlüğüne](QA/FAZ_1.md) eklenir. Kaynak kontrolünde üretilebilir Intermediate, Binaries ve Saved çıktıları hariç tutulur.

**İlk görüntü ayarları.** [DefaultEngine.ini](../Game/Config/DefaultEngine.ini) ilk teknik aşamada dinamik dolaylı ışığı, pahalı yansımaları, sanal gölge haritalarını, hareket bulanıklığını ve otomatik pozlamayı kapatır. Kenar yumuşatma için başlangıçta TAA kullanılır. İlk sahne küçük tutulur. PF-01 için aynı rota, çözünürlük ve kamera kullanılacaktır. NullRHI ile yapılan doğrulamalar yalnızca uygulama mantığını ölçer.

## Test kaynakları

- [NASA Glenn · Kaldırma](https://www1.grc.nasa.gov/beginners-guide-to-aeronautics/lift-equation/) ve [sürükleme](https://www1.grc.nasa.gov/beginners-guide-to-aeronautics/drag-equation/) denklemleri, simülasyonda hız ve yoğunluk değişiminin yönünü sınamak için temel oluşturur. Oyun katsayıları deneysel prototip değerleridir.
- [Uçuş kontrol listesi](QA/UCUS_PLANI.md) karşılaştırmalı denemeleri ve tekrarlanabilir uçuş döngüsünü tanımlar.

## Uçuş simülasyonu

Fizik motoru FlightModel.cpp içinde, görsel kökten bağımsız çalışır. Konum metre, hız m/s, açılar derece. ATalonPawn uçuş durumunu UE santimetresine çevirir. Kontroller 1/120 saniye aralıkla uygulanır. Uzun bir takılmada aynı karede aşırı mesafe atlamamak için en fazla 0,25 saniye işlenir.

W/S itki hedefini kademeli değiştirir. Fare imleci bir hedef belirler. Dönüş tamamlandıkça yatay hata küçülür. Aerodinamik basıncın belirlediği kumanda yetkisi ve sınırlı yatış hızı, hedefe anında yönelmeyi engeller. C basılıyken yeni fare girdisi yalnızca kameraya gider. Hız düştüğünde yeterli kaldırma üretilemez ve uçak irtifa kaybeder. Negatif yunuslama ve gazla tekrar hız kazanılabilir.

Yerde teker sürtünmesi, fren komutu ve hıza bağlı yönlendirme uygulanır. Kapalı takım, aşırı düşey temas hızı veya aşırı yatış kontrollü inişi engeller. Bütün değerler oyun için ayarlanır. Test verileri ve kabul sonuçları QA günlüğündedir.

## Prototip uçağın sahneye alınması

3D Artist'in [Blender kaydı](../SourceArt/Aircraft/F16/ADAY.md) özgün kaynağı açıklar. UE verisi [F16.json](../Game/Content/Data/F16.json) dosyasıdır. Bu sürüm için SHA-256 değeri `0c8c1d7635faa7dca1fbc72cae78c734ec3f9cf4641ede2822bb1494a87ed57d`. Tek oyuncu için yükleme oturum başında gerçekleşir. Ham Blender dosyası ve GLB kaynak arşivinde kalır. Paketleme sırasında Content/Data UFS olarak sahnelenir.

Aktarımda metre santimetreye dönüştürülür ve Y ekseni ters çevrilir. Üçgenlerin grup pivotları korunur. Kameranın pilot gözü veriden gelir. Birinci şahısta kanopi geometrisi gizlenir. Tekerlerin gövdeye doğru katlanması görünürlük değişimiyle tamamlanır. Ayrıntılı hidrolik yuvaları kapsam dışıdır. Materyal üretimi için [UE Python betiği](../Tools/CreateMaterial.py) vertex rengini, metalik ve pürüzlülük parametrelerini kullanır.
