<p align="center">
  <img src="./assets/banner.png" alt="Oyun Modu Banner" width="100%" />
</p>

# Oyun Modu

# Oyun Modu

Windows 11 için küçük, kurulumsuz oyun modu aracı. Saf C ve Win32 ile yazıldı.

*A tiny portable game-mode tool for Windows 11 (Turkish UI).*

## Özellikler

- Gezgini (explorer.exe) geçici kapatır
- Aramayı ve indekslemeyi durdurur
- OneDrive, Widget ve Telefon Bağlantısı'nı sonlandırır
- Yüksek performans güç planına geçer
- Windows Update, BITS, Teslim İyileştirme ve SysMain'i geçici durdurur
- İsteğe bağlı agresif mod (varsayılan kapalı)
- Anlık RAM kullanımı
- **Ctrl+Alt+G** ile her şeyi geri açar

## Kullanım

1. [Releases](../../releases) sayfasından `OyunModu.exe` indirin.
2. Çalıştırın ve yönetici iznini onaylayın.
3. Oyun başlatıcınızı açın, **Oyun modunu başlat**'a basın.
4. Oyuna Alt+Tab ile geçin. Bitince Ctrl+Alt+G.

## Uyarılar

- **Agresif mod** tarayıcıları, Teams, Copilot ve WebView2 süreçlerini zorla kapatır. Kaydedilmemiş veriler kaybolur.
- Masaüstü geri gelmezse: Ctrl+Shift+Esc > Yeni görev çalıştır > `explorer.exe`
- FPS artışı garanti edilmez. Etki donanıma ve arka plandaki yüke bağlıdır.
- Exe imzasızdır, SmartScreen uyarı verebilir.
- Henüz farklı bilgisayarlarda kapsamlı test edilmedi. Risk size aittir.

## HizmetKapat (ek araç)

Gereksiz sayılan hizmetleri **kalıcı olarak** devre dışı bırakan konsol aracı. Yazdırma, Xbox, konum, arama indeksi, ağ paylaşımı, tanılama gibi özellikler çalışmaz. Önce geri yükleme noktası oluşturun. Eski başlangıç ayarları `%ProgramData%\servis_yedek.txt` dosyasına kaydedilir; menüden **2** ile geri alınır (ardından yeniden başlatın).

## Derleme

MinGW-w64 gerekir:

```sh
sh build.sh
```

Çıktılar `dist/` klasörüne gelir.

## Lisans

MIT. Windows, Microsoft'un ticari markasıdır; bu proje Microsoft ile bağlantılı değildir.
