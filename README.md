<div align="center">

<img src="./src/banner.png" alt="Oyun Modu Banner" width="100%" />

# ⚡ OYUN MODU `v1.0.0`

**Windows 11 için saf C & Win32 ile yazılmış kurulumsuz, hafif oyun modu aracı.**  
*A tiny portable game-mode utility for Windows 11 (Turkish UI).*

[![Release](https://img.shields.io/badge/release-v1.0.0-7c3aed?style=for-the-badge)](../../releases)
[![Language](https://img.shields.io/badge/stack-C%20%7C%20Win32-581c87?style=for-the-badge)](#-derleme)
[![Platform](https://img.shields.io/badge/OS-Windows%2011-3b0764?style=for-the-badge)](#uyarılar)
[![License](https://img.shields.io/badge/license-MIT-a855f7?style=for-the-badge)](#-lisans)

[Hızlı Başlangıç](#-kullanım) • [Özellikler](#-özellikler) • [HizmetKapat](#-hizmetkapat-ek-araç) • [Uyarılar](#-uyarılar) • [Derleme](#-derleme)

</div>

---

## 💜 Özellikler

| Kategori | Davranış | Detay |
| :--- | :--- | :--- |
| **Kabuk** | Geçici durdurma | `explorer.exe` kapatılır, oyun bitince geri gelir |
| **Arama & İndeks** | Geçici durdurma | Arama ve indeksleme servisleri askıya alınır |
| **Arka Plan Uçları** | Sonlandırma | OneDrive, Widget ve Telefon Bağlantısı kapatılır |
| **Güç Profili** | Yüksek Performans | Oyun süresince maksimum güç planına geçer |
| **Sistem Servisleri** | Geçici durdurma | Windows Update, BITS, Teslim İyileştirme ve SysMain |
| **Telemetri & RAM** | Canlı izleme | Anlık RAM kullanımı takibi |
| **Agresif Mod** | Opsiyonel (Kapalı) | Tarayıcı, Teams, Copilot ve WebView2 zorla kapatılır |
| **Acil / Çıkış** | Tek kısayol | **`Ctrl + Alt + G`** ile her şey geri açılır |

---

## 🚀 Kullanım

1. [Releases](../../releases) sayfasından **`OyunModu.exe`** dosyasını indir.
2. Çalıştır ve **Yönetici (UAC)** iznini onayla.
3. Oyun başlatıcını aç, **Oyun modunu başlat** butonuna bas.
4. `Alt + Tab` ile oyuna geç; oturum bitince **`Ctrl + Alt + G`** ile sistemi eski haline döndür.

---

## 🛡️ HizmetKapat (Ek Araç)

Gereksiz sayılan servisleri **kalıcı olarak** devre dışı bırakan konsol aracıdır.

* **Etkilenen alanlar:** Yazdırma, Xbox, konum, arama indeksi, ağ paylaşımı, tanılama.
* **Ön koşul:** İşlem öncesi mutlaka **Sistem Geri Yükleme Noktası** oluştur.
* **Yedek & Geri Alma:** Eski başlangıç değerleri `%ProgramData%\servis_yedek.txt` dosyasına yazılır; menüden **`2`** tuşlayıp yeniden başlatarak geri alabilirsin.

---

## ⚠️ Uyarılar

> [!CAUTION]
> **Agresif mod** tarayıcı, Teams, Copilot ve WebView2 süreçlerini zorla sonlandırır; kaydedilmemiş veriler kaybolur.

* **Masaüstü gelmezse:** `Ctrl + Shift + Esc` → *Yeni görev çalıştır* → `explorer.exe`
* **Performans notu:** FPS artışı garanti edilmez; etki donanım ve arka plan yüküne bağlıdır.
* **İmza & Test:** İmzasızdır (SmartScreen uyarısı verebilir) ve farklı sistemlerde kapsamlı test edilmemiştir; sorumluluk kullanıcıya aittir.

---

## 🛠️ Derleme

**MinGW-w64** gerekir:

```sh
sh build.sh
