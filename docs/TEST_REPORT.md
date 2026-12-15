# Windows doğrulama kaydı

## Çalıştırılan testler

GitHub Actions windows-2022, MSVC x64 Release, CMake ve CTest. Çalıştırma numaraları belirli commitleri gösterir. Sonraki değişiklikler için sonuçlar otomatik olarak devralınmaz.

| Commit | Koşu | Kanıt |
|---|---|---|
| 6647814 | [49350240407](https://github.com/ajaroste/NativeIsland/actions/runs/49350240407) | Mevcut araçlar ve azaltılmış hareket için önceki başarılı derleme |
| 37da0e8 | [49350466705](https://github.com/ajaroste/NativeIsland/actions/runs/49350466705) | GPU ve disk görünürlük değişikliğinin önceki başarılı derlemesi |
| 64680d2 | [49371765143](https://github.com/ajaroste/NativeIsland/actions/runs/49371765143) | Windows derlemesi ve önceki CTest geçti |
| aea4bbe | [49372070017](https://github.com/ajaroste/NativeIsland/actions/runs/49372070017) | Yeni utilities testi dahil CTest geçti |
| c138ce5 | [49372850111](https://github.com/ajaroste/NativeIsland/actions/runs/49372850111) | CTest 2/2, 1,69 sn. Azaltılmış hareketle Win32 stres koşusu geçti |
| f0b5f22 | [49373505107](https://github.com/ajaroste/NativeIsland/actions/runs/49373505107) | OLE DB dahil derleme, CTest ve stres geçti. Canlı dosya dizini denenmedi |
| e129ff7 | [49374126546](https://github.com/ajaroste/NativeIsland/actions/runs/49374126546) | Widget yerleşimi, UTF-8 ve bozuk görsel fixture'ları dahil geçti |
| 2b55b66 | [49374766228](https://github.com/ajaroste/NativeIsland/actions/runs/49374766228) | Hava JSON fixture'ı ve pano kaynağı testleri dahil geçti |
| df88c22 | [49375218822](https://github.com/ajaroste/NativeIsland/actions/runs/49375218822) | PNG oluşturma, aynı dosyayı tekrar yazmayı reddetme, hover profili ve stres geçti |
| 7f93ff0 | [49375983674](https://github.com/ajaroste/NativeIsland/actions/runs/49375983674) | CTest 2/2, 1,74 sn. MSIX paketleme, Win32 önizleme, hover ve stres geçti. Önizleme artifact'ına 86 dosya gönderildi |
| de6dbff | [49377177412](https://github.com/ajaroste/NativeIsland/actions/runs/49377177412) | DPAPI, ICS, göreli hatırlatıcı, ekran süresi, UI ve stres kontrolleri geçti |
| 17fa8be | [49378064501](https://github.com/ajaroste/NativeIsland/actions/runs/49378064501) | Derleme, CTest ve imzasız paket olumsuz testleri geçti. Hover profili kod 5 ile başarısız oldu. Bu koşuda önizleme ve stres atlandı |

Kod 5, genişlemenin beklenen zamanda kararlı duruma ulaşmadığını bildirir. a055c07 bekleyen DXGI karesi için süre sınırı, DPI kesintisinde durum düzeltmesi ve ek tanılama getirdi. Kök neden kesinleşmedi. 500 ms denetimi korunuyor.

## Kapsam

* `core` yerel ayar dosyasını geçici bir profilde yeniden açar, bozuk JSON ve eski şemayı sınar. Başlangıç, bildirim, Google Tasks ve takvim senaryoları yerel fixture'lar kullanır. Gerçek OAuth oturumu açılmaz.
* `utilities` sıralama, LRC zaman damgası, albüm rengi, modül temizliği, uygulama süresi, yay hareketi ve tema hesaplarını sınar. Linux üzerinde `g++ -std=c++20 -O2 -Isrc tests/test_utilities.cpp` ile de çalıştırıldı. Linux sonucu Windows uygulama derlemesi sayılmaz.
* `--stress-ui` gerçek Win32 penceresine fare mesajları gönderir. 10.000 açma/kapatma yapar ve on döngüde bir sayfa ve tema değerini değiştirir. Böylece 1.000 sayfa ve 1.000 tema seçimi uygulanır. Bunlar fiziksel tıklamalar veya bağımsız widget süreçleri değildir. 100 döngüde bir process, GDI ve USER handle değerleri yazılır.
* `--render-previews` pencere boyutları, ayarlar, açılır listeler, üst üste pencereler, medya, pano, bildirim ve tema fixture'larını kontrol eder. Testler görsel tasarımın insan tarafından onaylandığını göstermez.
* `--profile-hover` normal hareketle ilk açılış, tekrar ve ters yönü ölçer. Sonuçlar [BENCHMARK.md](BENCHMARK.md) içinde.

## Tekrarlama

```powershell
cmake --preset vs2022-x64
cmake --build --preset release
ctest --preset release
$exe = Resolve-Path out/build/vs2022-x64/Release/NativeIsland.exe
./tests/measure-ci.ps1 -Exe $exe.Path
Start-Process $exe.Path -ArgumentList '--render-previews' -Wait -PassThru
Start-Process $exe.Path -ArgumentList '--stress-ui' -Wait -PassThru
```

168 saatlik test **çalıştırılmadı**. Ayrı ve etkileşimli bir Windows test hesabında diğer NativeIsland örneklerini kapatıp `./tests/soak.ps1 -Exe $exe.Path -Hours 168` komutunu çalıştırın. Betik her 10 saniyede çalışma kümesi, özel bellek, handle, CPU zamanı, iş parçacığı ve yanıt durumunu CSV'ye kaydeder. Erken çıkış ve kapanış zaman aşımı hatadır. Dosya, uzun süreli eğilim ve çökme kayıtları ayrıca incelenmelidir.

Canlı hesap, gerçek ağ kesintisi, fiziksel GPU sıfırlaması, çoklu monitör, gerçek uyku, USB/Bluetooth donanımı, üretim sertifikası, güncelleme geri alma ve temiz kaldırma doğrulanmadı. [Sınırlamalar](KNOWN_LIMITATIONS.md) ve [karşılaştırma](COMPETITOR_PARITY.md) ayrıca izlenir.
