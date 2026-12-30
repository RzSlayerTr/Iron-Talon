# Iron Talon | Faz 1

Tek oyunculu F-16 serbest uçuş prototipi. Öncelik hangardan çıkış, kalkış, serbest uçuş, üsse dönüş ve kontrollü iniş. [Aşama kayıtları](Docs/QA/FAZ_1.md) hangi testlerin çalıştığını gösterir.

## Windows geliştirme ortamı

Unreal Engine 5.9, Visual Studio 2022 C++ Build Tools, Windows SDK ve PowerShell 7 gereklidir. [Proje dosyası](Game/IronTalon.uproject), yerleşik Procedural Mesh Component eklentisini kullanır. Aşağıdaki komutları bu klasörde çalıştır.

```powershell
pwsh -File Tools/Build.ps1 -LocalNetFx
pwsh -File Tools/Test.ps1 -Check Controls
pwsh -File Tools/Test.ps1 -Check Flight
pwsh -File Tools/Test.ps1 -Check Model
pwsh -File Tools/Play.ps1 -Windowed
```

Motor dizini farklı bir konumdaysa komutlara `-Engine "D:\Epic Games\UE_5.9\Engine"` gibi kendi kurulum yolunu ekle. SDK sistemde kayıtlıysa derleme sırasında `-LocalNetFx` gerekmiyor. Bu seçenek eksik başlık ve kitaplıkları Visual Studio kataloğundaki doğrulanmış Microsoft paketinden geçici kullanıcı dizinine çıkarır. MSVC'nin Türkçe klasör sorununu önlemek için derleme sırasında aynı proje klasörüne bir dizin bağlantısı kullanılır.

## Kumandalar

| Tuş | İşlev |
| --- | --- |
| E | Motor açma ve kapama |
| W / S | Kademeli gaz artırma ve azaltma |
| Fare | Yukarı ve aşağı hareket uçuş yolunu, sağ ve sol hareket yatışı hedefler. |
| A / D | Yerde yön, havada sapma |
| Boşluk | Teker freni |
| C basılı | Kumandadan bağımsız bakış |
| V | Kokpit ve takip kamerası |
| G | Havada iniş takımını topla veya aç |
| F1 · R | Yardım · Uçağı başlangıca al |
| Escape | Duraklat ve devam et |
| Sol / sağ ok | Duraklatma ekranında ses seviyesini değiştir |

Gaz kolu bıraktığın yerde kalır. S ile gazı azaltıp teker freniyle dur. Hız göstergesi km/sa cinsinden çalışır. İlk denemede yaklaşık 300 km/sa hıza ulaştığında fareyi hafifçe kaldır. İrtifa aldıktan sonra hedefi ufka yaklaştır. İniş denemesinde yaklaşma boyunca düşey hızını izle. İniş takımlarını açıp düşük yatışla piste yaklaş.

## Proje belgeleri

- [Onaylı GDD v1.1](Docs/GDD_v1.1.md)
- [Kullanım hakları ve varlık envanteri](Docs/VARLIKLAR.md)
- [F-16 üretim ve aktarım kaydı](SourceArt/Aircraft/F16/ADAY.md)
- [Teknik tasarım](Docs/TEKNIK.md)
- [Uçuş deneme planı](Docs/QA/UCUS_PLANI.md)
