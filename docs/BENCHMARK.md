# NativeIsland performans kaydı

Bu sayılar GitHub Actions windows-2022 x64 sanal çalıştırıcısındaki Release derlemelerinden gelir. Gerçek Windows 10/11 masaüstüyle veya PixelPerch ile eşdeğer bir karşılaştırma yapılmadı. Sürücü, GPU ve ekran yenileme hızı sabitlenmedi. Uygulama donanım aygıtı oluşturamazsa WARP kullanabilir.

| Ölçüm | [df88c22](https://github.com/ajaroste/NativeIsland/actions/runs/49375218822) | [7f93ff0](https://github.com/ajaroste/NativeIsland/actions/runs/49375983674) |
|---|---:|---:|
| Boşta doğrulama, ortalama çalışma kümesi (MiB) | 33,991 | 34,077 |
| 4 mantıksal işlemciye göre CPU (%) | 0,000 | 0,000 |
| Stres sırasında ortalama / en yüksek örnek (MiB) | 29,947 / 46,746 | 29,166 / 46,898 |
| Animasyon kare örnekleri | 223 | 213 |
| Kare aralığı ortalama (ms) | 21,515 | 22,700 |
| P95 / P99 (ms) | 31,674 / 32,029 | 31,736 / 32,658 |
| Handle sayısı, 100. ve 10.000. döngü | 406 → 497 | 406 → 495 |
| GDI / USER, ilk ve son örnek | 40 / 9 → 40 / 9 | 40 / 9 → 40 / 9 |

## Yorum ve yöntem

* `tests/measure-ci.ps1` doğrulama modunda 5 saniye bekler ve 15 saniye boyunca çalışma kümesini saniyede bir örnekler. CPU, işlemci süresi farkının süreye ve çekirdek sayısına bölünmesiyle bulunur. Sıfır, sayaç çözünürlüğünde artış gözlenmediğini belirtir. Oturum açmış kullanıcı yükü ve gerçek hesaplar bu modda bulunmaz.
* `--profile-hover` iki şekli, ilk açılışı, tekrarları ve yön değişimini işler. `frame_ms` animasyon sırasındaki örnek aralığıdır. Fare hareketinden ekranda ilk piksele kadar olan gecikme ölçülmedi. Yüzdelikler sıralı örneklerin üst tam sayı sırasından hesaplandı. Ortalama 16,67 ms kare bütçesini aştı. Yüksek yenileme hedefleri doğrulanmadı.
* `--stress-ui` azaltılmış hareketle 10.000 aç/kapat, 1.000 sayfa ve 1.000 tema seçimi yapar. Çalışma kümesi 5 saniyede bir örneklenir. Bu kısa aralıklı ölçüm anlık tepe belleğini garanti etmez. Her iki çalıştırma tamamlandı. Handle sayısındaki artış için uzun süreli iz gerekir. Sızıntı bulunmadığı iddia edilemez.
* Sonraki optimizasyonlar pano verisinin ikinci kopyasını kaldırdı, mikser oturumlarını panelle sınırladı, Bluetooth taramasını aygıt olaylarına bağladı ve gölge katmanlarını birleştirdi. Farklı sanal makinelerin sonuçlarıyla nedensellik kurulamaz.

## Fiziksel kabul

Aynı kullanıcı profili, monitör, DPI, güç planı ve özelliklerle her uygulamayı ayrı çalıştırın. Başlangıç ve ısınma aralıklarını ayırın. WPR/WPA ile CPU, GPU, RAM, özel bellek, disk ve ağ sayaçlarını, PresentMon ile sunum aralıklarını kaydedin. 60/120/144/165 Hz için tekrarlayın. Soğuk başlangıç, gerçek hover gecikmesi, aygıt kaybı, çökme ve uzun süreli eğilim ayrıca kaydedilmeli. Hedefler boşta 20–35 MB, CPU en fazla %0,5, normal kullanımda 60 MB altı, başlangıç 1 saniye ve hover 50 ms altıdır. MiB ile ondalık MB ayrımına dikkat edin.

### Üçüncü örnek

[de6dbff / 49377177412](https://github.com/ajaroste/NativeIsland/actions/runs/49377177412) çalıştırmasında doğrulama modu ortalama 32,684 MiB ve %0 ölçülen CPU ile çalıştı. Stres sırasında ortalama 30,131 MiB ve örneklenmiş tepe 45,754 MiB idi. 211 karede ortalama 22,837 ms, P95 31,836 ms ve P99 33,181 ms ölçüldü. Handle sayısı 492’den 487’ye indi ve 483–492 aralığında kaldı. GDI 40, USER 8–9 aralığındaydı. Önceki iki makinedeki artış bu koşuda tekrarlanmadı.
