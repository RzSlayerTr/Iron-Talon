# Iron Talon | Faz 1 uçuş prototipi

[Onaylı GDD](../GDD_v1.1.md) · [Başlangıç envanteri](../ASAMA_1.md) · [Varlık kararları](../VARLIKLAR.md)

**Kabul sırası.** Kullanıcının GDD v1.1 onayı ile ilk belge engeli kalktı. Modelin marka ve varyantına bağlılık kaldırıldı. Tek uçak F-16. Hedef, tek haritada oyuncunun hangardan çıkıp havalanması, yön ve irtifa değiştirebilmesi, üsse geri dönüp kontrollü durabilmesidir.

Faz 1 ürün hedefidir. Aşağıdaki aşama numaraları GDD §11'e aittir. Önceki [belge incelemesi](GDD_v1.1.md) tarihsel kayıttır. Yeni bulgular bu sayfada tutulur.

## Aşama 1 · Kaynak ve hazırlık

- Kullanıcı GDD v1.1'i kabul etti. Model ve ücretsiz varlık seçimi, uçuş yardımları, kontroller, performans denemeleri ve klasör düzeni teknik ekibe bırakıldı. Ajan yönergeleri koruma altında.
- Coder, UE kurulumunu ve Win64 geliştirme ortamını kontrol etti. UBT platform doğrulaması VALID sonucunu verdi. MSVC C++20 denemesi Türkçe karakterli yolda derlenip çalıştı. UBT yardım çıktısının sonunda süre biçimlendirme hatası gözlendi. Gerçek proje derlenirken ayrıca kontrol edilecek.
- Kullanıcının ücret, hesap erişimi, önemli kapsam değişikliği veya geri dönüşü zor önemli işlem gerektiren kararları saklı. Prototipte savaş sistemleri bulunmuyor.

3D Artist'in [varlık incelemesi](../../SourceArt/Aircraft/F16/ADAY.md) ve Blender'da tekrar açılan GLB kontrolü, hareketli takımlar ve uçuş yüzeylerinin ayrı olduğunu gösterdi. [Blender önizlemesi](F16-Blender.png) dış form içindir. UE aktarımı ve kokpit görüşü Aşama 4'te ölçülecek.

**QA · PASS** · Kaynak ADAY.md ile envanter tek kimlikte eşleşti. QA dört SHA-256 kaydını doğruladı. Blender sahnesi, JSON ve GLB toplam 13 parça, 7.776 üçgen ve 10 materyalle eşleşti. İndeksler, pivotlar ve dejenere yüzler kontrol edildi. Dışarıdan bağlı Blender kütüphanesi veya dosya dokusu saptanmadı. Oyun içi kullanım Aşama 4'te yeniden denetlenecek.

## Aşama 2 · Teknik temel

Win64 Development Editor derlemesi kaydı `Game/Saved/Logs/Build.log` içinde Succeeded. .NET Framework SDK 4.6.2 başlıkları ve x64 kitaplıkları Microsoft paketinden yerel olarak çıkarıldı. Türkçe klasör adıyla PCH hatasını çözmek için geçici dizin bağlantısı kullanıldı.

İlk oyun oturumunda Enhanced Input sınıf çakışması görüldü. PlayerInput ve InputComponent sınıfları eşleştirilince son Controls.log hatasız kapandı. 13 bağ değişimi, dört yön, iki kamerada serbest bakış, C ile R ve kamera geçişi girdi testinden geçti. Render ve fizik ayrı doğrulanır.

**QA · PASS** · İlk inceleme KK-03'te yalnızca düz duruş buldu. Coder yatış denemesini ekledi. Yeniden derleme ve Controls sonucunda level ve bank30 ayrı ayrı PASS, toplam 13 bağ değişikliği PASS. QA yeniden inceleyip Aşama 3'e geçiş verdi. Başlatma gerçek UE oyun döngüsünde NullRHI ile doğrulandı.

## Aşama 3 · Uçuş prototipi

120 Hz sabit fizik adımı. İlk UE test koşusunda UF-01–05 ve görsel ayrışma kontrolleri geçti. QA başlangıçta görsel ayrışma denemesinde iki farklı kare süresi kullanıldığını ve teker temasında son düşey hızın ayrıca kanıtlanması gerektiğini belirledi. Coder'a daha güçlü regresyon kontrolü verildi. Fizik yaklaşımı [teknik notlarda](../TEKNIK.md).

**QA · PASS** · Yeniden derlenen motor testinde gaz kesildiğinde hız 105,91’den 96,99 m/s'ye indi. Tırmanma denemesi düz uçuşa göre 267,35 m yüksek, 22,86 m/s daha yavaş bitti. Farklı hızlarda dönüş, stall ve toparlama geçti. Test düzlemindeki kalkış 98,44 m tepe değerine ulaştı. Teker temasından önce düşey hız −2,72 m/s ölçüldü. Görsel test küpü ile ve küpsüz aynı girdi geçmişi eşleşti. 30/60 kare zamanlamasında aynı fizik durumu üretildi. Controls tekrar geçti. Bunlar uçuş mekaniği kanıtıdır, gerçek kullanıcı uçuşu henüz gözlenmedi.

## Aşama 4 · F-16 aktarımı

Arşiv özetiyle eşleşen F16.json yüklendi. İlk ölçüm kamera bileşenini içerdiği için 38,26 m uzunluk verdi. Coder gerçek mesh köşelerine geçince ölçümler kaynağa uydu. Yüzeyler, iniş takımı, iki kamera ve HUD veri dönüşümü tekrar sınandı. Özel malzeme grafiği M_Talon.uasset olarak kaydedildi. İlk üretimde shader derleme takılması görüldü. Yalnız ilgili materyal işlemi durduruldu ve çevrimdışı grafik kaydı kullanıldı. Ekran kontrolü sahneyle yapılacak.

QA görsel bağımsızlık koşusunun gerçek F-16 ile yinelenmesini istedi. Ardından Coder aynı başlangıç ve aynı girdiyle 120 karelik iki oynatım ekledi. 13 parça görünür ve gizli olarak sınandı. Test komutu uçuş verilerini iki koşul arasında karşılaştırdı.

**QA · PASS** · FM-01, AS-02 kısmi, KK-02/03 ve gerçek modelle iki koşulu TM-01 yeniden incelemede geçti. NullRHI testleri ekran görüntüsü üretmez.

## Aşama 5 · Test üssü

Level Designer, pist 09/27'yi +X doğrultusunda 3.400 × 60 metre, başlangıç hangarını pistten 150 metre uzakta +Y yönüne bakacak şekilde planladı. Boss çevre ve kontrol kodunu bu değerlerle eşleştirdi. Kurgusal pist ve üs ölçüleri test ayarlarıdır.

**QA · PASS** · Üs ve arazi teknik kontrolleri ile taksi ve kanat açıklığı için 1.230 örnek geçti. Altı UE görüntüsünde pist ve hangar çıkışı seçildi. Yaklaşmada sis kontrastı düşük. Tek karelik 2,76–4,73 ms değerleri ön ölçüm. Sürekli uçuş testi Aşama 6, kapsamlı performans ölçümü Aşama 7 kapsamında.

## Aşama 6 · Oynanabilir deneyim

Kesintisiz hangardan kalkış ve iniş test düzeneği hazırlanıyor.

UE otomasyonunda gerçek PlayerInput ile hangardan taksi, kalkış, 359,6° dönüş, pist teması ve frenleme kesintisiz uygulandı. Temas x=2478,67 m, düşey hız −3,09 m/s. Duruş x=3051,14 m, pist sonunda 348,86 m kaldı. İlk iki denemede uçak pist sonunu aştı. Üçüncü yaklaşım testi PASS verdi. Bağımsız QA aşama kararını incelemekte.

**QA · FAIL** · Son otomasyon normal, hafif, ağır ve kritik temasların mekanik tepkilerini, takside ve havada dört kamera geçişini geçti. Kritik hasar için GDD'de istenen duman veya patlama henüz yok. Kokpitten yaklaşma görüntüsü de eksik. Düzeltme Coder'a verildi.

**QA · PASS** · Dört hasar seviyesi ve tur sırasında kamera geçişleri UE testinden geçti. Kritik hasar sonrası geometrik duman ve R ile temizlenmesi gerçek D3D12 çekiminde doğrulandı. Kokpitten yaklaşma görüntüsünde pist seçiliyor. Sis kontrastı ve duman kalitesi Aşama 7'de iyileştirilecek.

## Aşama 7 · Arayüz, ses ve optimizasyon

Menü, ayarlar, ses ve performans karşılaştırmaları bekliyor.

**Ön QA · BLOCKED** · Ana menü, uçak seçimi, oyun içi yeniden atama ve işitsel testler bekliyor. Sis yaklaşma kontrastını azaltıyor. Duman geometrik kürelerden oluşuyor. Tek karelik süreler performans testi sayılmadı. 720p/1440p okunabilirlik ve uzun CPU/GPU/RAM ölçümleri açık.

UE derlemesinde duraklatma/devam ve ses düzeyi kontrolleri geçti. Prosedürel motor ve rüzgâr için PCM üretimi kontrol edildi. Bu test -nosound kullanır, dinleme yapılmadı. QA Escape ve ses tuşlarının sabit bağlandığını saptadı, yeniden atanabilir bağ düzeltmesi Coder'a verildi.

QA düzeltme sonucu PASS. Escape ve ses ayarları yapılandırılabilir eylemlere taşındı, 16 eşleme UE testinden geçti. Circuit duraklat/devam ve sayısal ses ayarı PASS. Aşama 7 BLOCKED sürüyor. Ana menü, uçak seçimi, oyun içi ayarlar, gerçek ses çıkışı, uzun performans ölçümü ve görsel iyileştirmeler eksik.
