# Iron Talon | Başlangıç raporu

**Blender MCP kurulumu PASS · Aşama 1 BLOCKED**

Başlangıç yönergesinin 13. bölümü uyarınca ilk inceleme tamamlandı. Aşama 1 hazırlıklarını sürdürmek için GDD v1.1 ve başlangıç raporuna kullanıcı onayı gerekiyor.

## Mevcut proje durumu

İlk incelemede çalışma alanı yalnızca Git verisi içeriyordu. İlk commit henüz oluşturulmamış. Iron Talon için Unreal projesi, kaynak kod, içerik arşivi ve render ayarları bulunamadı.

| Bileşen | Doğrulanan durum |
| --- | --- |
| Bilgisayar | Ryzen 5 5500, GeForce RTX 4060, 16 GB RAM, SSD, Windows 11 Pro |
| Unreal Engine | 5.9.0 kurulu. UnrealEditor ve UnrealBuildTool dosyaları mevcut. |
| C++ araçları | Visual Studio 2022 Build Tools, MSVC ve Windows SDK 10.0.26100.0 bulundu. Derleme testi Aşama 2 kapsamında. |
| Blender | 5.3.0 açıldı ve eklentiyi yükledi. |
| Codex | Kullanıcı hesabına `blender` adlı MCP sunucusu eklendi. |

### Blender bağlantı testi

[Blender Codex MCP](https://github.com/webita/blender-codex-mcp) deposundan kurulan sunucuyu Codex yapılandırmasındaki komut ve ortam değişkenleriyle çalıştırdım. Blender eklentisi ve sunucu tarafında telemetri kapalı. Adres `127.0.0.1:9876`.

| Kontrol | Sonuç |
| --- | --- |
| MCP başlatma ve araç sorgusu | PASS · 25 araç |
| `blender_health_check` | PASS · Geçici Blender oturumuna bağlandı. |
| `get_scene_info` | PASS · Varsayılan sahnede Cube, Light ve Camera okundu. |
| Kapanış | Test oturumu kapandı. Blender çıkış kodu 0. |

Sonraki kullanım için Codex’i yeniden başlat. Blender’da 3B görünümde **N → BlenderCodexMCP → Connect to MCP server** seçeneğini kullan. Eklenti bağlıyken yerel programlar Blender içinde Python çalıştırabilir. İş bitince aynı panelden **Disconnect from MCP server** ile bağlantıyı kapatabilirsin.

Kurulum öncesi Codex ve Blender tercih yedekleri kullanıcı dizinindeki `.codex/backups/blender-codex-mcp` klasöründe. Codex kaydını kaldırmak için `codex mcp remove blender` komutu, Blender tarafında ise eklenti tercihleri kullanılabilir.

## Bulunan belgeler

- Gönderilen ana başlangıç metninin iç başlığı v2.0. İndirilenler’deki `Iron_Talon_Master_Project_Prompt_v2.1.txt` ile SHA-256 değerleri eşleşiyor. İkisi aynı içeriğe sahip.
- `Jet_Flight_Simulator_Master_Prompt_v2.0.txt` daha eski proje adını taşıyor. Iron Talon yönergesi, GDD v1.1'i ana tasarım referansı olarak belirliyor.
- Başlangıç kapsamı PC için tek oyunculu, serbest uçuş odaklı bir F-16 prototipi. Hedef akış hangarda başlama, motor çalıştırma, taksi, kalkış, serbest uçuş, üsse dönüş ve iniş.

## Ajan ekibinin durumu

Patron talimatı `~/.codex/AGENTS.md` içinde. Codex yapılandırmasında altı uzman kayıtlı. 3D Artist yerel GLB dosyasını inceledi. QA eklentinin kaynakla eşleştiğini, sunucu yolunu ve mevcut ajan kayıtlarını kontrol etti. Kurulum öncesi ve sonrası yapılandırma karşılaştırmasında önceki değerler eşleşti. Ajan talimat dosyaları korundu.

## Eksik dosyalar

- **GDD v1.1** çalışma alanında, eklerde ve taranan kişisel belge ve indirme klasörlerinde bulunamadı.
- Seçilen F-16E/F modelinin kaynak paketi ve ona ait indirme sırasındaki lisans kaydı eksik.
- Projeye özel klasörler ve varlık arşivi Aşama 1 hazırlıklarına, Unreal proje dosyası Aşama 2'ye ait.

## Teknik riskler

- Yerel GLB incelemesinde 9 mesh, 30.272 üçgen, 4 materyal ve üç adet 4096 × 4096 doku görüldü. Açık ve kapalı iniş takımları aynı sahnede. İskelet ve animasyon kaydı bulunamadı. Bu bulgular yalnızca yerel dosya için geçerli.
- Seçilen F-16E/F üzerinde kokpit okunabilirliği, ölçek, yüzeylerin hareket eksenleri, iniş takımı ve materyaller teknik inceleme bekliyor. Unreal aktarımı ve performans testleri henüz yapılmadı.
- 16 GB RAM ile ilk denemede küçük bir test sahnesinde CPU, GPU ve bellek kullanımı ölçülmeli. Render özellikleri bu ölçümlere göre seçilmeli.

## Lisans sorunları

| Kaynak | Lisans kaydı | İşlem |
| --- | --- | --- |
| [andertan tarafından yayımlanan F-16E/F](https://sketchfab.com/3d-models/lockheed-martin-f-16ef-fighting-falcon-d54c72e055a647ad9173e01548e50db3) | [Sketchfab kaydı](https://api.sketchfab.com/v3/models/d54c72e055a647ad9173e01548e50db3) ve model sayfası [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) gösteriyor. Başlangıç metninde CC BY-NC-SA yazıyor. | Kaynak paket edinildiğinde lisans belgesini eşleştir. Atıf, kaynak, lisans bağlantısı ve değişiklik kaydını sakla. |
| İndirilenler’deki `f-16_fighting_falcon_-_fighter_jet_-_free.glb` | Gömülü kaynak kimliği farklı. Dosya [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/) taşıyor. | Ticari kullanım için ayrıca izin gerekir. Bu dosya proje varlıklarına aktarılmadı. |

## Önerilen ilk geliştirme görevleri

| Sorumlu | Onay sonrası Aşama 1 görevi | Kabul ölçütü |
| --- | --- | --- |
| Patron ve Game Designer | GDD v1.1 ile başlangıç yönergesini karşılaştırmak | İlk uçuş döngüsü, kapsam ve karara ihtiyaç duyan farklar kayıtlı. |
| 3D Artist | Seçilen paketin kaynağını, lisansını ve Blender yapısını incelemek | Model kimliği eşleşiyor. Ölçek, kokpit, materyaller, UV ve hareketli parçalar için bulgular belgeli. |
| Coder | Proje klasörlerini ve araç zincirini hazırlamak | Kaynak varlıklar ile Unreal içeriğinin konumları tanımlı. Derleme önkoşulları kontrol edilmiş. |
| Level Designer | İlk pist ve taksi güzergâhının gereksinimlerini çıkarmak | Hangardan piste ve inişten hangara dönüş akışı tanımlı. |
| UI/UX Designer | Uçuş ve kamera kontrollerini GDD ile eşleştirmek | Mouse Aim, C ile serbest bakış, gaz ve tuş atama senaryoları belgeli. |
| QA | Hazırlık çıktılarını bağımsız kontrol etmek | Belgeler, klasörler, varlık kaynağı ve teknik önkoşullar için kanıtlı aşama kararı mevcut. |

QA hazırlık aşamasına PASS verdiğinde teknik temele geçilebilir. Oyun kodu ve uçuş testleri sonraki aşamalara ait.
