# Geliştirme dalının kullanım kılavuzu

Bu dal yayımlanmış kurulum paketinden farklı olabilir. [Özellik matrisi](COMPETITOR_PARITY.md) ve [teknik sınırlamalar](KNOWN_LIMITATIONS.md) doğrulama kapsamını belirtir.

## Arama ve dosyalar

Tepsiden Hızlı araçlar'ı açın veya Ctrl+Alt+Space kullanın. Ayarlar → Pano altında Alt+Space, Ctrl+Shift+Space veya Kapalı seçilebilir. Alt+Space Windows pencere menüsüyle çakışabilir. Kayıt başarısızsa tepsi menüsü bunu gösterir. Başlat kısayolları ve paketli uygulamalar arka planda taranır. Ctrl+D oturumluk favoriyi değiştirir. Enter seçileni açar, Esc gizler.

Dosya için `/rapor` yazın. Yerel Windows Search dizini gereklidir. Aşağı okla sonuçlara geçin. Space önizleme yapar, Enter konumu açar. Raftaki dosyaya tıklayarak da önizleyebilirsiniz. PNG, JPEG, BMP için 16 MiB ve 4 megapiksel, UTF-8 TXT, MD, JSON, CSV ve LOG için 256 KiB sınırı vardır. Çevrimdışı dosyalar ve yeniden ayrıştırma noktaları açılmaz.

## Not, zaman ve takvim

Dört not yuvası vardır. İlk yuva eski `quick-note.utf8` dosyasını kullanır. Yazma durduktan 900 ms sonra veya Ctrl+S ile düz metin kaydedilir. Hassas bilgi yazmayın. Zamanlayıcı 1–180 dakikayı destekler. Kronometre duraklatılabilir.

Hatırlatıcı başlığına `10 dakika sonra çay` ya da `tea in 10 min` yazın. Hesaplanan saati kontrol edin. ICS al düğmesiyle en çok 512 KiB ve 500 uygun etkinlik içeren bir dosya seçin. UID, SUMMARY, DTSTART ve DTEND gereklidir. UTC veya tam gün etkinlikleri yerel kopya olarak eklenir. Yinelenen UID mevcut kaydı değiştirmez. Tekrarlayan veya saat dilimi tanımlı kayıtlar için canlı takvim kullanın. Google bağlantınız ayrı kalır.

## Görünüm, medya ve hava

Ayarlar → Modüller altında medya, ses mikseri ve sistem monitörü bağımsız olarak kapatılabilir. Windows bildirimlerini Bildirimler sayfasından yönetin.

Ayarlar → Widget’lar altında kartları taşıyın veya Boş seçin. Cam yansıması yüksek karşıtlıkta kullanılmaz. Sistem diline göre Türkçe ve İngilizce etiketler yüklenir.

`%LOCALAPPDATA%\NativeIsland\lyrics` içine UTF-8 `Sanatçı - Başlık.lrc` koyun. Oynatıcıdan gelen sanatçı ve başlık birebir eşleşmelidir. Örnek satır `[00:12.50]İlk dize`. Parça değiştiğinde dosya okunur. Tepside Sonraki oynatıcı / otomatik seçeneği oturumlar arasında geçer.

Hızlı araçlarda şehir seçip Hava durumu düğmesine basın. Onayla birlikte şehir merkezi koordinatları ve IP adresi MET Norway tarafından görülebilir. Saatler UTC'dir. Tahmin en az bir saat önbellekte tutulur. Bağlantı hatasında eski tahmin etiketlenir. [Veri lisansı ve dönüşümler](THIRD_PARTY.md).

## Gizlilik ve denetimler

Pano izleme başlangıçta kapalıdır. `%LOCALAPPDATA%\NativeIsland\clipboard-exclude.txt` içine her satıra bir EXE adı yazıp izlemeyi yeniden başlatın. Örneğin `private.exe`. Pano sahibi bir aracı olabilir. Gizli veri işlenirken izlemeyi kapatın. Ayarlar → Pano altında süre sınırı olmayan sabit metinleri isteğe bağlı olarak kullanıcıya özel DPAPI ile saklayabilirsiniz. Görseller bellekte kalır. İzleme kapanınca kayıtların silinmesi denenir. Disk hatasında uyarı gösterilir.

Sistem denetimleri menüsündeki Wi-Fi ve Bluetooth işlemleri için Windows izni ve değişiklik onayı gerekir. Hızlı araçlardaki ayar bağlantıları yalnızca Windows ayarlarını açar. Bellek listesinden seçili uygulama penceresine onayla normal kapatma isteği gönderilir. Süre takibi başlangıçta kapalıdır. Açılırsa yalnız ön plandaki EXE adına göre yaklaşık saniye sayısı bellekte tutulur. Bir dakika kullanıcı girişi olmazsa sayım durur. Takip kapanınca sayaçlar sıfırlanır.

Ekran görüntüsü menüsünde üç saniye içinde hedef pencereye geçin. Görünür dikdörtgen diğer pencereleri içerebilir. Görüntü panoya kopyalanır. PNG için yeni bir dosya seçin. Alan seçimi Windows Ekran Alıntısı Aracı'nı açar.

## Odaklanma ve görüntü dönüşümü

Pomodoro düğmesi dört adet 25 dakikalık çalışma turu başlatır. İlk üç mola beşer, son mola 15 dakikadır. Durdur düğmesi diziyi sonlandırır. Normal zamanlayıcı ile aynı anda çalışmaz.

JPEG / BMP → PNG ile en fazla 32 görsel seçin. Önizleme boyut sınırları burada da geçerlidir. Örneğin `gezi.jpg` yanında `gezi.jpg.png` oluşturulur. Hedef varsa işlem o dosyayı atlar. İptal devam eden dosya tamamlandıktan sonra etkili olabilir. Önceden oluşturulan dosyalar kalır.

Tarayıcıdaki yapay zekâ kısayolları yalnız seçtiğiniz hizmetin ana sayfasını açar. Arama, not ve pano verileri bağlantıya eklenmez.
