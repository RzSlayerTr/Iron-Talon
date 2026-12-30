# Faz 1.5 2A – Fizik çalışması

Durum: DEVAM EDİYOR. Deneysel fizik varsayılan değildir ve kabul edilmemiştir.

Mevcut FlightModel::GroundStep yönelimi doğrudan Euler değerleriyle hesaplar, yatış hedefini 68 derece ve uçuş yolu açısını −78/+70 derece ile sınırlar. TalonPawn fare hareketini biriken hedefe dönüştürür ve fizik adımını 120 Hz'de çalıştırır. Eski model gerçek moment ve gövde hızı simülasyonu değildir. Görsel güncelleme interpolasyonu yoktur.

I/K pitch, J/L roll klavye eksenleri eklendi. Eski uçuş varsayılandır. `-TalonExperimentalFlight` ile açılan deneysel mod, quaternion yönelim ve dünya hız vektörü kullanır. Aerodinamik katsayılar oyun için deneysel değerlerdir, gerçek uçak verisi değildir. Açısal model şimdilik hız hedeflerine yaklaşır, fiziksel atalet/moment modeli değildir. IAS, Mach, G göstergeleri, afterburner ve render interpolasyonu henüz uygulanmadı.

Deneysel fizik için 120 Hz, 10 s, 200 m/s ve 5000 m başlangıçta hesaplanan kümülatif yönelim değişimi roll 1098,6° ve pitch 466,9° idi. Quaternion ardışık adım farkları en fazla sırasıyla 0,955° ve 0,406° ölçüldü. Bu değerler loop yörüngesinin ya da uçuş hissinin doğrulanması anlamına gelmez.

Deneysel model ile mevcut Flight testinde dönüş ve stall toparlanması başarısız oldu. 1 kalkış ve 1 iniş sayıldı, temas düşey hızı −98,77 m/s ve kontrollü iniş FAIL. Varsayılan modelde Flight testi PASS, iniş düşey hızı −2,7195 m/s. Testleri ayrı çalıştırmak için `Tools/Test.ps1 -Check Flight` ve `Tools/Test.ps1 -Check Flight -ExperimentalFlight` kullanılır. Test sonucu başarısızsa süreç hata verir.

Kalan işler: deneysel modeli güvenilir kalkış, yaklaşma, iniş ve toparlanma için geliştirmek, moment/atalet modelini uygulamak, 30/60/144 FPS, manevra yörüngeleri ve gerçek grafik oturumunda giriş doğrulaması yapmak. Kullanıcı uçuş hissini onaylayana dek sonraki aşamaya geçilmez.

## Bağımsız QA — devam çalışması

Deneysel Flight testi FAIL. 120 Hz ve 10 saniyelik mevcut yönelim senaryosunda toplam roll yönelimi 1099,14 derece, pitch yönelimi 142,93 derece ölçüldü. Bu ölçüm gerçek 360 derece roll ekseni veya loop yörüngesi kanıtı değildir. UF-03 dönüş, UF-04 stall girişi/toparlanma ve UF-05 iniş kontrolleri FAIL. İnişte temas düşey hızı -103,50 m/s ölçüldü. UF-05 eski modele göre seçilmiş açık döngü komut dizisini kullanır, gerçek pilotlu yaklaşma denemesi değildir.

İki saniyelik aynı girişli deneysel koşuda 30 ve 60 FPS durumları eşleşti. 60 ve 144 FPS karşılaştırmasında konum, hız ve quaternion yönelim farkı altı ondalığa kadar sıfırdı. Bu kısa NullRHI koşusu uzun oturum performansı veya tüm manevralarda tutarlılık kanıtı değildir. Varsayılan model aynı Flight testinden PASS, iniş düşey hızı -2,7195 m/s. Deneysel ve varsayılan testler ayrı çalıştırıldı; gerçek grafik ve kullanıcı uçuşu test edilmedi.

Son kaynak QA: 250 m irtifa, 100 m/s hız ve -2 derece uçuş yolu ile başlayan basit geri beslemeli deneysel yaklaşma ilk temasta -1,7071 m/s sonucu verdi. Test ilk temasla biter, pistte kalma, frenleme, gerçek pilot davranışı veya iniş sonrası duruşu kanıtlamaz. Aynı derlemede eski UF-05 204 yer/hava geçişi ile FAIL; bu yer temasında ciddi kararsızlık işaretidir. Pitch yönelim senaryosu 159,24 derecede kaldı. Dönüş ve stall testleri de FAIL. 30/60/144 FPS iki saniyelik aynı giriş koşulu PASS. Deneysel testin toplam sonucu FAIL.

Sonraki derlemede geri beslemeli yaklaşmada ilk temas -1,7071 m/s ve sonrasında frenli duruş 0,4922 m/s, teker temasını kaybetme 0 kez, PASS. Bu yalnız başlangıcı havada olan tek senaryodur. Aynı sürümde UF-05 hiç kalkış üretmedi (0 kalkış, 0 iniş), dolayısıyla deneysel kalkış ve genel Flight sonucu FAIL. Pitch yönelim, dönüş ve stall testleri de FAIL. Varsayılan Flight ve kısa FPS karşılaştırması PASS.

Son zemin düzeltmesinden sonraki bağımsız tekrar: deneysel geri beslemeli tek yaklaşma -1,7071 m/s, frenli duruş 0,4578 m/s ve sıfır sekme PASS. UF-05 tek kalkış ve iniş saydı ama eski açık çevrim komutuyla -102,6692 m/s temas ve FAIL. Dönüş, stall ve pitch yönelim FAIL. Kısa FPS karşılaştırması PASS. Varsayılan Flight PASS, temas -2,7195 m/s. Gerçek pilotlu pist yaklaşması ve tam manevralar doğrulanmadı.

Roll işareti düzeltmesinden sonraki derlemede bağımsız deneysel Flight testi genel FAIL, dönüş ve stall FAIL, pitch toplam yönelim 159,24 derece. Açık çevrim temas -102,6692 m/s. Tek geri beslemeli yaklaşma ve frenli duruş PASS (-1,7071 m/s temas, 0,4578 m/s duruş, 0 sekme). Kısa 30/60/144 FPS karşılaştırması ve varsayılan Flight PASS. Coder ölçümüne göre 200 m/s başlangıçta tam pitch komutunda 1. saniyede 199,2 m/s, 28,4 derece gövde açısı, 6,8 derece uçuş yolu ve stall; 5. saniyede 135,7 m/s, 10. saniyede 54,4 m/s gözlenmiştir. Bu iz bağımsız QA tarafından tekrar ölçülmemiştir.

Son derleme için varsayılan Controls, Model, Airfield ve Circuit regresyonları da bağımsız olarak sırayla PASS. Bu kontroller NullRHI ile yürütüldü, gerçek görüntü veya pilot değerlendirmesi değildir.

Gerçek grafik oturumu -TalonExperimentalFlight ile açıldı, 25 saniye sonunda oyun penceresinin çalıştığı gözlendi ve kapatıldı. İnsan kontrollü uçuş veya görsel manevra doğrulaması yapılmadı.

## Kontroller ve kamera — kullanıcı testi sonrası

Q/E pitch, A/D roll, Z/X yaw, fare tekeri kademeli gaz, W motor, C serbest bakış, Space fren, G takım ve V kamera. Fare hassasiyeti ve yatay/dikey ters eksen DefaultInput.ini içinde. Klavye eksenleri ilgili fare komutuna önceliklidir. Hedef işareti ve uçak yönü HUD üzerinde ayrı gösterilir.

Son derleme PASS; Controls ve Circuit PASS (Circuit temas −3,05 m/s), varsayılan Flight PASS. Deneysel Flight FAIL: dönüş/stall ve eski açık çevrim iniş, pitch 159,24 derece; eski test girdilerinin kumanda semantiği farklıdır. Deneysel mod varsayılan yapılmadı.

Kamera yer kontrolü beş sabit duruşta PASS, açıklık 614,89–749,44 cm, uçak durumunda değişiklik yok. GPU görüntülerinde Runway ve Taxi gözlendi. Hareketli kalkış, iniş, roll/loop, engel çarpışması ve insan kontrollü fare hissi doğrulanmadı. Ekran görüntüleri Game/Saved/QA klasöründe.
