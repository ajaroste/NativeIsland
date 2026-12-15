# Yayın öncesi açık konular

**1.0 yayımlanmadı.** [Kaynak karşılaştırması](COMPETITOR_PARITY.md) uygulanmış yollarla kalan kapsamı ayırır.

## Ortam ve izinler

* Çalışma alanı Linux. GitHub Actions Windows Server sanal makineleri Win32 testi sağlıyor. Fiziksel Windows 10/11, Bluetooth bağlantı kesme, radyo yetkileri, parlaklık adaptörleri, harici GPU, çoklu monitör, yüksek yenileme ve gerçek uyku dönüşü doğrulanmadı.
* Google kimlik bilgileriyle canlı oturum, Outlook veya Todoist hesabı test edilmedi. Google fixture'ları gerçek hesaba bağlanmaz. Kullanıcı izni istemeden Windows radyo ve bildirim kısıtları değiştirilemez.
* Üretim imzası ve Store yayın kimliği doğrulanmadı. Mevcut geliştirme manifesti kısıtlı yetenekler ve yerel bir yayıncı adı içerir. MSIX paketleme Store kabulü anlamına gelmez. İmzasız CI paketini kurmayın. Yayın sertifikası, gerçek imza ile pozitif doğrulama, güvenli otomatik güncelleme, geri alma ve kaldırma testleri bekliyor.
* GitHub Actions artifact indirmesi bu çalışma alanından bulut depolama yönlendirmesinde HTTP 403 döndürdü. GitHub adım günlüklerinden sonuçlar doğrulanabiliyor. Görsel çıktıların elle kalite incelemesi yapılmadı.

## İşlev ve güvenilirlik

* Arama ve dosya önizleme sınırları [kılavuzda](competitive-utilities.md). OLE DB çağrısı sürerken iptal anlık değildir. Bazı dosya işlemleri, ICS içe aktarma, DPAPI ve aygıt listesi UI iş parçacığını bekletebilir.
* Pano işaretleri ve EXE filtresi eksiksiz bir sır algılayıcı değildir. DPAPI aynı kullanıcının oturumunda çalışan yazılımları birbirinden yalıtmaz. Kaydedilen sabit metinler toplam 65.536 UTF-16 kod birimiyle sınırlıdır. Disk hatası durumunda eski kayıt kalabilir. Notlar, ICS verileri ve hava önbelleği şifrelenmez.
* LRC için tam metadata ve geçerli Windows dosya adı gerekir. Ağdan şarkı sözü getirme yok. Zaman çizelgesi kalitesi oynatıcıya bağlıdır. Hava verisi UTC'dir, tahmin aralığı sağlayıcının verisine bağlıdır.
* Aktif pencere görüntüsü masaüstündeki görünür dikdörtgendir. Örtüşen pencereler ve bildirimler görüntüye girebilir. Korunan içerik siyah veya eksik görünebilir. PNG yazma sırasında disk hatası olursa yeni dosya yarım kalabilir.
* Arayüzün tüm metinleri henüz iki dilde değil. Cam efekti saydam zemin ve yansımadır. Arka plan bulanıklığı yok. Her servis ortak modül yaşam döngüsüne geçirilmedi.
* Kısa stres koşularında handle sayısı yükseldi. [Ölçümler](BENCHMARK.md) gerçek donanım, bellek sızıntısı veya 168 saat kararlılık onayı sağlamaz. Performans ve ürün eşitliği açık kabul maddeleridir.
