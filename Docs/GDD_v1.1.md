# Iron Talon | Oyun Tasarım Belgesi v1.1

**Durum · GDD v1.1 kullanıcı tarafından onaylandı.** İlk teslim hedefi Faz 1 uçuş prototipi. Oyun içi testlerin gerçek sonuçları [QA kayıtlarında](QA/FAZ_1.md) tutulur.

[Ana kaynak](Baslangic_Metni.txt) · [F-16 incelemesi](../SourceArt/Aircraft/F16/README.md) · [Hazırlık planı](ASAMA_1.md) · [QA raporu](QA/GDD_v1.1.md)

**Tasarımın dayanağı.** Boss ve Game Designer bu belgeyi kullanıcı tarafından gönderilen başlangıç metninden oluşturdu. GDD v1.1 onaylı ana tasarım belgesidir. [İlk taslak incelemesi](QA/GDD_v1.1.md) geçmişteki inceleme sonucunu gösterir. Oynanış kapsamını değiştiren kararlar kullanıcıya aittir.

## 1. Oyun kimliği ve kapsam

| Başlık | Tasarım hedefi |
| --- | --- |
| Proje ve marka | Iron Talon · JTF (Joint Task Force) |
| Tür ve platform | PC için tek oyunculu jet uçuş simülasyonu ve serbest uçuş |
| Motor | Unreal Engine 5 |
| İlk prototip | Yalnızca F-16 Fighting Falcon |
| Bakış açıları | Birinci şahıs kokpit ve üçüncü şahıs dış kamera |

Oyuncu hangardan kendi kumandasıyla çıkıp havalanır. İster kıyıyı izler, ister bir vadiyi takip eder. Ne zaman geri döneceğine kendisi karar verir. Uçuşun tatmini, jetin ağırlığını hissederek istediği rotayı çizebilmesinden ve aynı piste kontrollü biçimde inebilmesinden gelir.

Görev baskısı, tekrarlayan görev bildirimleri, düşman uçakları ve zorunlu savaş mekanikleri kapsam dışıdır. MiG-29 ve F-14 gelecek için değerlendirilebilir. İlk prototipin tek uçaklı seçim ekranında yalnızca F-16 yer alır.

## 2. Hangardan inişe oyuncu akışı

Aşağıdaki satırlar oyuncunun yaşayacağı akışı ve bunu sınamak için gözlenecek davranışları gösterir. Oyuncu havadayken bu sırayı izlemeye zorlanmaz.

| Durum | Oyuncu ne yapar? | Beklenen geri bildirim |
| --- | --- | --- |
| Ana menü ve seçim | F-16’yı seçip hangara geçer. | Seçim ile hangarda görülen uçak eşleşir. |
| Hangar | Kokpite geçer ve motoru çalıştırır. | Motorun çalışmaya başladığını anlayabilir. Uçak taksiye oyuncunun girdisiyle başlar. |
| Taksi | Yerde yön ve hızını ayarlayıp taksi yolundan piste çıkar. | Hangar çıkışı, taksi yolu ve pist girişi ayırt edilir. Yüzey hareketi hızdaki değişimi yansıtır. |
| Kalkış | Pist doğrultusunda hızlanır ve burnu kaldırmayı hedefler. | Hız artışı ve pistten ayrılma uçağın fiziksel durumunu izler. |
| Serbest uçuş | Rotasını, hızını, irtifasını ve bakış açısını değiştirir. | Yatış ufuktan, hız ve irtifa değişimi uçuş göstergelerinden izlenebilir. Görev istemi uçuşu kesmez. |
| Üsse dönüş | İstediği an geri döner, üssü bulur ve piste yaklaşır. | Arazi, kule ve pist çevresini ayırt edebilir. Yaklaşma sırasında pist görüşü korunur. |
| İniş | Teker koyar, doğrultuyu korur ve yavaşlar. | Yer teması ile yavaşlama hissedilir. Olağan iniş ve hasarlı çarpışma ayırt edilir. |

**AK-01 · Kesintisiz uçuş.** Ana menüden başla, F-16’yı seç, motoru çalıştır, taksi yap ve kalk. Havada planladığın rotayı değiştir, dönüş anını kendin seç ve aynı piste inerek kontrollü biçimde yavaşla. Test kaydında her geçişi ve oyuncunun kontrolünü kesen durumları işaretle. İniş sonrası zorunlu park, skor veya sonuç ekranı başlangıç metninde tanımlı değil.

## 3. Uçuş hissi ve fizik

Oyuncu fareyle gitmek istediği yönü gösterir. Jetin bu yöne ne kadar sürede ve hangi hareketle döneceğini o andaki uçuş koşulları belirler. İlk denemede gaz ile hızın, yatış ile dönüşün ilişkisi anlaşılabilmeli. Aynı manevrayı farklı hızlarda deneyen oyuncu uçuş koşullarının etkisini hissedebilmeli.

| Davranış | Oyundaki karşılığı | Doğrulama senaryosu |
| --- | --- | --- |
| İtki, sürükleme, momentum | Gaz komutu değişince uçak ivmelenir veya yavaşlar. Mevcut hızını bir anda kaybetmez. | **UF-01** · Aynı başlangıç koşulunda gazı artırıp azalt. Gaz, itki ve hızın zamana göre değişimini karşılaştır. Hızın doğrudan gaz değerine sıçraması hatadır. |
| Kaldırma, ağırlık ve irtifa | Uçağın yükselmesi, alçalması ve hız değişimi birlikte hissedilir. | **UF-02** · Aynı hız, irtifa ve gazla başlayan iki denemede düz uçuş ile tırmanışı karşılaştır. Hız ve irtifa eğrilerindeki farkı kaydet. |
| Yunuslama, yatış ve sapma (pitch, roll, yaw) | Uçağın burnu, kanatları ve uçuş yolu fiziksel sınırlar içinde hareket eder. | **UF-03** · Her eksenin tepkisini ayrı gözle. Ardından farklı başlangıç hızlarında aynı dönüş komutuyla yatış, yön değişimi ve hız kaybını karşılaştır. |
| Taşıma kaybı (stall) | Yeterli kaldırma üretilemediğinde uçak istenen uçuş yolunu sürdürmekte zorlanır. | **UF-04** · Test sahnesinde taşıma kaybına yaklaş, duruma gir ve çık. Kumanda tepkisi, kaldırma ve irtifa değişimini kaydet. Sonucu onaylı uçuş modeliyle karşılaştır. |
| Yer ve hava geçişi | Kalkışta pist teması sona erer. İnişte teker temasıyla yerdeki hareket yeniden başlar. | **UF-05** · Pistte hızlan, havalan, geri dön ve in. Her iki geçişte hız, konum ve yönelim sürekliliğini kontrol et. |

Erişilebilirlik ölçütü, başlangıç metninde tarif edilen War Thunder benzeri Mouse Aim ile bir oyuncunun jetin ağırlığını hissederek uçabilmesi. DCS düzeyinde işlem yükü kapsam dışında. Uçuş yardımlarının derecesi, stall sınırları ve sayısal katsayılar denemelerle belirlenecek. Denemelerde başlangıç koşullarını, girdileri, uçuş verilerini ve oyuncunun gözlemini birlikte kaydet.

## 4. Kontroller ve kameralar

| Varsayılan girdi | Uçuş kontrolündeki karşılığı |
| --- | --- |
| W / S | Sırasıyla gazı artırır / azaltır. |
| Fare yukarı / aşağı | Burnu kaldırma / indirme yönünde hedef verir. |
| Fare sağa / sola | Sağa / sola yatış yönünde kontrol verir. |
| C basılıyken fare | Yalnızca bakış yönünü değiştirir. C bırakılınca fare tekrar uçuş yönünü kontrol eder. |

**Mouse Aim.** Hedef yön ile jetin gerçek yönü manevra boyunca farklı olabilir. Uçuş modeli, hedefe yaklaşırken mevcut hızı, ataleti ve kumanda sınırlarını hesaba katar. Serbest bakış sırasında uçağın mevcut hareketi sürer. Kamera hareketi yeni bir uçuş hedefi üretmez.

**Kokpit ve dış kamera.** Kokpitte pilotun görüşünden pist, ufuk ve uçuş bilgileri okunabilmeli. Dış kamerada uçağın çevreye göre hareketi ve yatışı görülebilmeli. Kamera değişimi uçağın konumunu, gazını veya fiziksel durumunu sıfırlamamalı. Bütün kontroller yeniden atanabilir olmalı.

| Test | Uygulama ve beklenen sonuç |
| --- | --- |
| **KK-01 · Yön** | Aynı başlangıç durumundan dört fare yönünü sırayla dene. Her komut doğru yönde tepki üretir. Ani fare hareketinde jet hedefe tek karede dönmez. |
| **KK-02 · Serbest bakış** | Her iki kamerada aynı uçuşu C basılıyken önce fare sabit, sonra fare hareketli olarak tekrarla. Bakışlar farklıyken fare kaynaklı uçuş komutları iki koşulda da sıfır kalır. C bırakılınca birikmiş fare hareketi komuta dönüşmez. |
| **KK-03 · Kamera geçişi** | Takside ve yatış sırasında iki kamera arasında geçiş yap. Geçiş anında fizik verilerinde sıçrama, görüşte gövde içine girme veya kontrol kesintisi olup olmadığını incele. |
| **KK-04 · Yeniden atama** | Her tanımlı eyleme farklı bir uygun girdi ata. Yeni girdinin doğru eylemi tetiklediğini, kaldırılan bağın artık tetiklemediğini ve serbest bakışın ayrıldığını doğrula. |

## 5. Dünya ve yön bulma

Kurgusal coğrafyada askerî hava üsleri, hangarlar, taksi yolları, pist ve hava trafik kontrol kulesi (ATC) bulunur. Dağlar, vadiler, ormanlar, deniz, kıyılar, şehir ve küçük kasaba farklı uçuş rotalarına görsel referans sağlar. İlk prototipte öncelik, hangar çıkışından piste ulaşılabilmesi ve havadan geri dönülebilmesi. Dünya boyutu, üs sayısı ve bu çevre öğelerinin ilk sürümdeki dağılımı prototip denemeleri ve performans ölçümlerine göre belirlenecek.

**DY-01 · İlk üs.** Onaylanan yerleşim planındaki üs, kule, arazi, kıyı, bitki örtüsü ve yerleşim öğelerini sahneyle karşılaştır. Eksik veya yanlış konumlanmış öğeleri kaydet. Hangardan piste taksi yaparken bağlantıları, kanat açıklığına yetecek geçişleri ve yüzeylerde takılma olup olmadığını kontrol et. Havadan dönüşte iki kameradan da pist ile çevreyi ayırt etmeyi dene. Yaklaşmada kaybolan pist, görüşü kapatan sis veya yanlış çarpışma yüzeyi varsa konumunu kaydet.

## 6. Çarpışma ve hasar

Çarpışmanın şiddeti uçuşu ne ölçüde sürdürebileceğini belirler. Hafif temasta hasar sınırlı kalır. Ağır çarpışmada kontrol kaybı yaşanır. Kritik hasarda duman veya patlama görülür ve gerektiğinde uçuş sonlanır. İlk prototip detaylı fiziksel parçalanma gerektirmez.

**HS-01 · Temas ayrımı.** Aynı uçak ve yüzeyle olağan teker temasını, hafif, ağır ve kritik çarpışmaları ayrı ayrı dene. Her kayıtta temas koşullarını, kontrol tepkisini, görsel sonucu ve uçuşun sürüp sürmediğini karşılaştır. Normal inişin ağır hasar üretmesi hatadır. Şiddet eşikleri, uçuşu bitiren koşullar ve sonrasındaki akış açık kararlardır.

## 7. Arayüz ve ses

Ana menüden uçak seçimine ve hangara geçilir. Uçuş sırasında baş üstü gösterge (HUD), oyuncunun uçağın durumunu okuyabilmesini sağlar. Duraklatma menüsü, ayarlar ve kontrol atamaları aynı sade, modern askerî havacılık dilini paylaşır. Motor, kokpit, rüzgâr, iniş takımı, pist ve çevre sesleri oyuncuya sağladıkları geri bildirim açısından değerlendirilir. Oyuncu kendi müziğini arka planda dinleyebilmelidir. Zorunlu müzik veya sürekli konuşma kullanılmaz.

| Test | Uygulama ve beklenen sonuç |
| --- | --- |
| **AS-01 · Menüden uçuşa** | Kontrol ayarını değiştir, F-16’yı seç, hangardan uçuşa geç. Duraklatma menüsünde fareyi gezdir ve oyuna dön. Menüyü kullanırken uçuş komutu oluşmadığını ve yeni atamanın çalıştığını doğrula. |
| **AS-02 · Okunabilirlik** | Hangardan aydınlık piste çıkıp havalan, iki kamerayı dene ve yaklaşmaya dön. Onaylanan göstergeleri uçuş verileriyle karşılaştır. Pist, ufuk veya göstergelerin okunamadığı anları kaydet. |
| **AS-03 · İşitsel geri bildirim** | Motor çalıştırma, taksi, hızlanma, kamera değişimi, iniş takımı hareketi ve piste teması dinle. Kullanılan sesler ilgili olayla örtüşmeli. Oyuncunun seçtiği arka plan müziğiyle denemeyi tekrarla ve zorunlu müzik veya kesintisiz diyalog olup olmadığını kontrol et. |

### Uygulama öncesi açık tasarım kararları

- Motor çalıştırmanın işlem sayısı, yerde yönlendirme, fren, iniş takımı ve kamera değiştirme tuşları açık. Varsayılan W/S, fare ve C düzeni başlangıç metninden gelir.
- Serbest bakıştan çıkışta kameranın dönüş biçimi, uçuş yardımlarının düzeyi ve HUD içeriği için prototip testi gerekir.
- İnişten sonra oturumun nasıl sürdüğü, kritik hasar sonrası oyuncunun seçenekleri ve kendi müziğini dinleme yönteminin kapsamı henüz belirlenmedi.

## 8. Teknik temel ve sistem sınırları

Uçuş prototipi, F-16 görseli hazır olmadan da sınanabilmeli. Uçağın görünümü değiştiğinde aynı fizik tanımı ve aynı girdilerle elde edilen uçuş kaydı korunmalı. İleride eklenebilecek uçakların fizik verileri ayrı tanımlanabilmeli.

| Sorumluluk | Beklenen davranış | Kontrol |
| --- | --- | --- |
| Oyuncu girdisi | Atanmış eylemler gazı, hedef yönü ve bakışı ayrı iletir. | Etkin tuşu değiştir ve KK-02 ile KK-04'ü yinele. |
| Aircraft Pawn ve uçuş fiziği | Pawn, oyuncu komutlarını uçuş modeline aktarır. Fizik görsel modeli yüklemeye gerek duymadan konum, hız ve yönelim üretir. | **TM-01** · Aynı kayıtlı girdiyi görsel bileşen açık ve kapalıyken çalıştır. Aşama 3'te basit bir test geometrisi, Aşama 4'te yalnızca onaylı modeli kullan. Aynı başlangıç durumu ve zaman adımlarında uçuş verilerini karşılaştır. Görünüşe bağlı fizik farkını hata olarak kaydet. |
| Kamera, HUD ve ses | Üçü de aynı uçuş durumunu kullanır. Kameranın bakışı uçağın yönünü değiştirmez. | KK-03 ve AS-02 sırasında uçuş verilerini kamera geçişinin iki tarafında kaydet. İniş takımı hareketini uçuş verileriyle karşılaştır. Gösterge veya ses onaylanmışsa her birinin bu hareketle eşleştiğini doğrula. |

Blueprint ve C++ dağılımı açık. Coder, motorun mevcut olanaklarını ve hangi sorunu çözeceklerini değerlendirir. Yeniden atama için Enhanced Input, fizik için Chaos Physics, efektler için Niagara, ses için MetaSounds, arayüz için UMG, arazi için Landscape ve dünya yükleme ihtiyacı için World Partition adaydır. Her seçimde en basit test edilebilir çözüm, bakım yükü ve ölçülen maliyet kaydedilir.

## 9. Görsel kalite ve performans

[Doğrulanan geliştirme bilgisayarı](../BASLANGIC_RAPORU.md) Ryzen 5 5500, GeForce RTX 4060, 16 GB RAM, SSD ve Windows 11 Pro kullanıyor. Blender 5.3 ve UE 5.9 kurulumu tespit edildi. Bu donanım ölçüm için referans alınacak. Çözünürlük, hedef kare süresi, kalite profilleri ve bellek bütçesi ölçümlerle belirlenecek.

**Görsel öncelik.** Oyuncu hangarın gölgesinden güneşli piste çıktığında yüzey sınırlarını görebilmeli. Kokpit camının yansıması yaklaşmada pisti örtmemeli. Uzakta üs ve kıyı çizgisi okunurken yakındaki panel ve kaplamalar malzeme farkını hissettirmeli.

| İnceleme | Sahne ve karar ölçütü |
| --- | --- |
| **GR-01 · Malzeme** | Gövde metali, boya, cam, kauçuk, plastik, pist ve hangarı aynı ışıkta karşılaştır. PBR için Base Color, Metallic ve Roughness değerlerini ayrı incele. Normal Mapping ile panel ve perçin ayrıntılarını yakın ve uzak çekimlerde karşılaştır. Geometri kusurunu materyal kusurundan ayrı kaydet. |
| **GR-02 · Işık ve gölge** | Hangar çıkışında ve kokpitte dolaylı ışığı, panel birleşimlerinde ve teker temasında Ambient Occlusion etkisini kontrol et. Lumen, Virtual Shadow Maps ve daha ucuz seçeneklerde gölge kararlılığını, okunabilirliği ve kare süresini karşılaştır. |
| **GR-03 · Görüş ve yansıma** | Kıyı, vadi ve son yaklaşmada Sky Atmosphere, Volumetric Clouds ve hacimsel sis maliyetini ayrı ölç. Yansıtıcı test yüzeyinde SSR ile Lumen yansımalarını karşılaştır. Yansıyan nesneyi ekran dışına taşı ve kaybı kaydet. Islak zemin örneği yalnızca materyal testidir. |
| **GR-04 · Hareket ve uzaklık** | Üssün üzerinden geçip geri dön. LOD geçişi, Nanite, TSR ve post-processing seçeneklerinin pist çizgileri, ince yüzeyler, HUD ve uzak silüetler üzerindeki etkisini incele. Titreme, iz bırakma, aniden beliren yapılar ve bellek artışlarını kaydet. |

**PF-01 · Tekrarlanabilir ölçüm.** Önce UE projesindeki etkin render ayarlarını kaydet. Aynı sürüm, çözünürlük, rota, kamera, ışık ve giriş kaydıyla hangar, pist, alçak geçiş ve dönüşü tekrarla. Her karşılaştırmada tek özelliği değiştir. CPU ve GPU kare sürelerini, RAM ve ekran belleği kullanımını, takılmaları ve eşleşen ekran görüntülerini sakla. Okunabilirliği koruyan daha düşük maliyetli yöntemi seç. Harita genelinde pahalı bir özellik açmadan önce farkı ölç. Gerekçeyle elenen teknolojileri kayda geçir. Grafik kalite seçeneklerini ölçümlerle değerlendir.

## 10. F-16 için kabul koşulları

Faz 1 yalnızca F-16 Fighting Falcon içerir. Kullanıcı, ücretsiz ve ticari kullanıma uygun bir model seçme yetkisini ekibe verdi. [İlk iki adayın incelemesi](../SourceArt/Aircraft/F16/README.md) arşiv kaydıdır. Kaynak kimliği, ticari kullanım hakkı ve teknik inceleme birlikte doğrulanır. İncelenen sürümün özeti arşivle eşleşmeden UE aktarımı yapılamaz.

**FM-01 · Entegrasyon testi.** Ön koşullar sağlandığında aynı uçak için Blender ve UE kayıtlarını karşılaştır. Ölçek, yön, kokpit görüşü, materyaller, iniş takımı ve hareketli yüzeylerin eksenlerini incele. Hareket sırasında üst üste binen takımlar, görüşü kapatan geometri veya ters çalışan yüzeyler hata sayılır. HUD ile uçuş verilerini eşleştir ve TM-01'i yeniden çalıştır.

## 11. Aşamalar ve kabul ölçütleri

Her satır bir aşamanın çıkış koşuludur. Kısmi kontroller yalnızca belirtilen alt davranışı doğrular. QA, tam senaryo için bütün adımlar uygulanana kadar PASS vermez. Test sahnesinde alınan sonuçlar oynanabilir sürümde tekrar sınanır.

| Aşama | QA'nın arayacağı kanıt |
| --- | --- |
| 1 · Proje analizi ve hazırlık | [Hazırlık planındaki](ASAMA_1.md) belgeler, ekip, donanım ve klasörler denetlenir. GDD onayı ve seçilen dosyanın kaynak ve kullanım kaydı kontrol edilir. Eksik bağımlılıklar açıkça raporlanır. |
| 2 · Teknik temel | UE5 projesi derlenip açılır. Test sahnesinde Aircraft Pawn'a düz ve yatık pozlar verilir. Fizik veya pist gerektirmeden KK-01'in girdi yönleri, KK-02'nin bakış ayrımı, KK-03'ün kamera geçişinde poz ve girdiyi koruması ve KK-04'ün mevcut eylemleri sınanır. İlk render ayarları saklanır. |
| 3 · Uçuş prototipi | UF-01–05, KK-01–02 ve TM-01 basit test geometrisiyle çalıştırılır. UF-05 için düz bir test yüzeyi kullanılır. Gaz, üç eksen, stall, hız ve irtifa kayıtları onaylı uçuş davranışıyla karşılaştırılır. |
| 4 · F-16 entegrasyonu | Dosya ve izin kaydı incelenen sürümle eşleşir. FM-01 ve KK-02 onaylı modelde çalıştırılır. Test sahnesinde KK-03 için kamera geçişinde gövdeye girme, AS-02 için HUD verilerinin uçuşla eşleşmesi kontrol edilir. |
| 5 · Hava üssü ve çevre | DY-01 için hangar, taksi yolu, pist ve onaylı çevre öğeleri incelenir. Kayıtlı kamera rotasıyla AS-02'nin hangar çıkışı ve pist görüşü kontrol edilir. Hazır sahnelerde ilgili GR ve PF-01 ön ölçümleri kaydedilir. |
| 6 · Oynanabilir deneyim | Test düzeneği uçağı hangarda başlatır. AK-01'in motor çalıştırmadan inişe kadar olan bölümü menüden bağımsız sınanır. Taksi ve yatışta KK-03, üsse dönüşte DY-01 tam uygulanır. HS-01 ayrı denemelerde doğrulanır. Olağan iniş ile kritik çarpışma farklı sonuç verir. |
| 7 · Arayüz, ses ve optimizasyon | Ana menü ve uçak seçimi dâhil AK-01, AS-01–03 ve KK-04 oynanabilir sürümde tam uygulanır. GR-01–04 sonuçları ve PF-01 ölçümleri, kararlaştırılan görüntü ve performans hedefleriyle karşılaştırılır. |
| 8 · QA ve prototip teslimi | Teslim adayı aynı donanımda başlatılır. AK-01, KK-03 ve AS-01–03 dâhil tüm sistem, uçuş, kamera, kontrol, hasar ve performans senaryoları tekrar çalıştırılır. Düzeltmeler yeniden sınanır. Sürümle birlikte sonuçlar ve kalan bilinen sorunlar teslim edilir. |

**Sonuç kaydı.** QA her test için sürüm, koşullar, girdi, beklenen ve gözlenen sonuç, kanıt ve açık sorunları kaydeder. **PASS** kabul ölçütleri sağlandığında, **FAIL** önemli hata veya karşılanmayan gereksinim bulunduğunda, **BLOCKED** dosya, bağımlılık veya karar eksikliği testi durdurduğunda verilir. Çalıştırılmayan test ayrı işaretlenir. Boss bulguyu ilgili uzmana verir. QA düzeltmeyi yeniden sınar. Aynı sorun üç düzeltmede çözülmezse engel kullanıcıya bildirilir. Yalnızca aşama PASS aldığında sonraki aşamaya geçilir.

## 12. Karar ve sorumluluklar

Kullanıcı GDD v1.1’i ve Faz 1 uçuş prototipini onayladı. Boss ve uzmanlar prototipin teknik seçimlerini, uçuş yardımlarını, test haritası ölçeğini ve geçici gösterge düzenini ölçümle belirler. Önemli kapsam değişikliği, ücretli işlem, hesap erişimi ve geri alınması güç önemli işlemler kullanıcı onayına bağlıdır. Radar, mühimmat, füze, yeni uçaklar ve savaş modu bu teslimin dışındadır.

Boss kararları, entegrasyonu ve kapsamı izler. Game Designer uçuş hissini ve deneyim senaryolarını, Coder mimariyi ve ölçüm altyapısını, 3D Artist geometri ve materyalleri, Level Designer arazi ve aydınlatmayı, UI/UX Designer ekranları ve HUD'ı, QA bağımsız doğrulamayı üstlenir. Proje kararları bu çalışma alanında tutulur.
