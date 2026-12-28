<div align="center">

<img src="./banner.png" alt="Oyun Modu Banner" width="100%" />

# ⚡ OYUN MODU `v1.0.0`

**Windows 11 için saf C ve Win32 API ile geliştirilmiş, kurulumsuz ve ultra hafif oyun modu aracı.**  
*A tiny, zero-bloat portable game-mode utility for Windows 11 (Turkish UI).*

<p>
  <a href="../../releases">
    <img src="https://img.shields.io/badge/Sürüm-v1.0.0-7c3aed?style=for-the-badge&logo=github&logoColor=white" alt="Release" />
  </a>
  <img src="https://img.shields.io/badge/Dil-Saf%20C%20%7C%20Win32-581c87?style=for-the-badge&logo=c&logoColor=white" alt="C Win32" />
  <img src="https://img.shields.io/badge/Platform-Windows%2011-3b0764?style=for-the-badge&logo=windows11&logoColor=white" alt="Windows 11" />
  <img src="https://img.shields.io/badge/Lisans-MIT-a855f7?style=for-the-badge" alt="MIT License" />
</p>

**[Özellikler](#-özellikler) • [Çalışma Mantığı](#%EF%B8%8F-nasıl-çalışır) • [Kurulum & Kullanım](#-kurulum-ve-kullanım) • [HizmetKapat](#%EF%B8%8F-hizmetkapat-ek-araç) • [Uyarılar](#%EF%B8%8F-uyarılar-ve-acil-kurtarma) • [Derleme](#%EF%B8%8F-kaynak-koddan-derleme)**

</div>

---

## 💜 Neden Oyun Modu?

Piyasadaki pek çok "game booster" aracı kendisi arka planda yüzlerce MB RAM tüketir ve gereksiz servisler çalıştırır. **Oyun Modu**, kurulum gerektirmeyen tek bir `.exe` dosyası olarak **saf C ve doğrudan Win32 API** kullanılarak yazıldı.

* **Sıfır Kurulum (Portable):** İndir, çalıştır, işin bitince kapat.
* **Tek Kısayolla Geri Dönüş:** **`Ctrl + Alt + G`** ile durdurulan her şey eski haline döner.
* **Şeffaf ve Kontrol Sende:** Hangi hizmetin ve sürecin etkilendiği açıktır; agresif mod varsayılan olarak **kapalıdır**.

---

## 🚀 Özellikler

| Modül | İşlem Türü | Ne Yapar? |
| :--- | :--- | :--- |
| **Windows Kabuğu** | Geçici durdurma | `explorer.exe` sürecini oyun süresince kapatır, çıkışta yeniden başlatır. |
| **Arama & İndeksleme** | Geçici durdurma | Windows Search ve dosya indeksleme yükünü durdurur. |
| **Arka Plan Uygulamaları** | Sonlandırma | OneDrive, Widget'lar ve Telefon Bağlantısı süreçlerini kapatır. |
| **Güç Yönetimi** | Profil değişimi | Sistemi otomatik olarak **Yüksek Performans** güç planına geçirir. |
| **Ağ & Sistem Servisleri** | Geçici durdurma | Windows Update, BITS, Teslim İyileştirme ve SysMain servislerini askıya alır. |
| **Canlı RAM Takibi** | İzleme | Anlık bellek (RAM) kullanımını arayüz üzerinden gösterir. |
| **Agresif Mod** | Opsiyonel (Kapalı) | Açıkken tarayıcıları, Teams, Copilot ve WebView2 süreçlerini zorla kapatır. |
| **Geri Yükleme Kısayolu** | Tek tuş | **`Ctrl + Alt + G`** ile durdurulan tüm servisleri ve masaüstünü geri açar. |

---

## ⚙️ Nasıl Çalışır?

```text
[1] OyunModu.exe çalıştırılır (Yönetici izni)
       │
       ▼
[2] "Oyun modunu başlat" -> Arka plan yükü ve servisler geçici durdurulur
       │                    Güç planı "Yüksek Performans" yapılır
       │                    (İsteğe bağlı) Agresif mod süreçleri kapatılır
       ▼
[3] Oyuna Alt + Tab ile geçilir -> Arka plan gürültüsü olmadan oyun deneyimi
       │
       ▼
[4] Ctrl + Alt + G -> explorer.exe, servisler ve güç planı eski haline döndürülür
