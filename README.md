# Beyblade Simülasyonu (C++ Nesne Yönelimli Programlama)

Atatürk Üniversitesi Mühendislik Fakültesi — Yazılım Mühendisliği  
**Geliştirici:** Sufian Samih Abedalqader ALQATAWNA (`230710077`)  
**Teknoloji:** C++11 (Standart Kütüphane / STL, harici bağımlılık yok)

Nesne Yönelimli Programlama (OOP) ilkeleri — **soyutlama, kalıtım, çok biçimlilik, kapsülleme ve kompozisyon** — kullanılarak geliştirilmiş, dosya tabanlı veri kalıcılığına sahip konsol tabanlı Beyblade savaş ve yönetim simülasyonudur.

---

## Temel Özellikler

- **Rol Tabanlı Giriş Sistemi:** Oyuncu ve Yönetici (Admin) için ayrı oturum ve menü akışları.
- **Sıra Tabanlı Savaş Motoru:** `YapayZeka_Bot` rakibine karşı saldırı, kutsal canavar çağırma ve kaçma (`-10 Para`) mekanikleri; galibiyette `+25 Para` ödülü.
- **Kutsal Canavar (BitBeast) Yetenekleri:** Savaş başına bir kez kullanılabilen, çalışma zamanı çok biçimliliği ile tetiklenen 4 farklı yetenek (`Dragoon`, `Dranzer`, `Draciel`, `Driger`).
- **Beyblade Modifikasyonu:** `25 Para` karşılığında Attack Ring (`AR`) veya Blade Base (`BB`) parçası değiştirme.
- **Yönetici Paneli:** Oyuncu ekleme/silme/listeleme/güncelleme ve parça (`WD`, `AR`, `BB`) ile kutsal canavar envanter yönetimi.
- **Dosya Tabanlı Kalıcılık:** `oyuncular.txt`, `beyblades.txt`, `parts.txt` ve `bitbeasts.txt` dosyalarından otomatik yükleme ve program kapanışında (destructor üzerinden) otomatik kaydetme.

---

## Sınıf Diyagramı (UML)

```mermaid
classDiagram
    class Kullanici {
        <<abstract>>
        #string kullaniciAdi
        #string isim
        #string sifre
        +bilgiGoster()* void
    }
    class Oyuncu {
        -int bakiye
        -Beyblade* beyblade
        +ekBakiye(int) void
        +azBakiye(int) void
        +bilgiGoster() void
    }
    class Admin {
        +bilgiGoster() void
    }
    class BitBeast {
        <<abstract>>
        #string canavarAdi
        #string element
        #string ozelSaldiriAdi
        +ozelYetenekKullan(hiz, saldiri, savunma, rakipDondu)* void
    }
    class Dragoon
    class Dranzer
    class Draciel
    class Driger
    class Beyblade {
        -string sahibi
        -double hp
        -AttackRing ar
        -WeightDisk wd
        -BladeBase bb
        -BitBeast* canavar
        -bool yetenekKullandi
        +saldiriGucuHesapla() double
        +hasarAl(double) void
        +ozelYetenekTetikle(bool&) void
    }
    class AttackRing {
        +string tipi
        +double temelGuc
    }
    class WeightDisk {
        +string tipi
        +double agirlik
        +double denge
    }
    class BladeBase {
        +string malzeme
        +double hiz
        +double savunma
    }
    class BeybladeSistemi {
        -vector~Oyuncu*~ oyuncular
        -Admin admin
        +anaMenu() void
        +savasYap(Oyuncu*) void
        +modifiyeEt(Oyuncu*) void
        +yoneticiMenusu() void
    }

    Kullanici <|-- Oyuncu
    Kullanici <|-- Admin
    BitBeast <|-- Dragoon
    BitBeast <|-- Dranzer
    BitBeast <|-- Draciel
    BitBeast <|-- Driger
    Oyuncu o-- Beyblade : sahip olur
    Beyblade *-- AttackRing
    Beyblade *-- WeightDisk
    Beyblade *-- BladeBase
    Beyblade o-- BitBeast : canavar
    BeybladeSistemi o-- Oyuncu
    BeybladeSistemi *-- Admin
```

---

## Savaş ve Hasar Formülleri

- **Saldırı Gücü:** `AR.temelGuc + (BB.hiz * 0.20)`
- **Net Hasar:** `max(0, karsiSaldiri - karsiSaldiri * (BB.savunma / 100.0))`

| Kutsal Canavar | Element | Özel Saldırı | Savaş Etkisi |
| :--- | :--- | :--- | :--- |
| **Dragoon** | Hava | Storm Attack | Hız `+25` artar |
| **Dranzer** | Ateş | Flame Saber | Saldırı gücü `2x` olur |
| **Draciel** | Toprak | Fortress Shield | Savunma `+50` artar |
| **Driger** | Yıldırım | Vulcan Claw | Rakip 1 tur donar |

---

## Kurulum ve Çalıştırma

Program veri dosyalarını (`*.txt`) çalışma dizininden okuduğu için derleme ve çalıştırma işlemlerini **proje kök klasöründe** yapınız.

### Windows (PowerShell + MinGW / g++)
```powershell
g++ -std=c++11 -Wall src/main.cpp src/BeybladeSistemi.cpp -o beyblade.exe
.eyblade.exe
```

### Linux / macOS
```bash
make
./beyblade
```

### Varsayılan Giriş Bilgileri

| Rol | Kullanıcı Adı | Şifre | Not |
| :--- | :--- | :--- | :--- |
| **Oyuncu** | `oyuncu1` .. `oyuncu6` | `1234` | `oyuncular.txt` içinde tanımlı |
| **Yönetici (Admin)** | — | `1234` | `utils.h` içinde `ADMIN_SIFRE` sabiti |

---

## Proje Dosya Yapısı

```text
beyblade-simulasyonu/
├── README.md
├── Makefile
├── .gitignore
├── beyblades.txt                  # Oyuncu Beyblade verileri
├── bitbeasts.txt                  # Kutsal canavar listesi
├── oyuncular.txt                  # Oyuncu hesap ve bakiye verileri
├── parts.txt                      # Parça envanteri (AR, WD, BB)
├── docs/
│   ├── Beyblade_Simulasyonu_Raporu.pdf
│   └── Beyblade_Simulasyonu_Raporu.docx
└── src/
    ├── main.cpp                   # Uygulama giriş noktası
    ├── BeybladeSistemi.h / .cpp   # Ana kontrolcü, menüler, savaş ve dosya I/O
    ├── Beyblade.h                 # Beyblade sınıfı ve parça yapıları (AR, WD, BB)
    ├── BitBeast.h                 # Soyut BitBeast ve Dragoon/Dranzer/Draciel/Driger
    ├── Kullanici.h                # Soyut Kullanici taban sınıfı
    ├── Oyuncu.h                   # Oyuncu alt sınıfı
    ├── Admin.h                    # Admin alt sınıfı
    └── utils.h                    # Sabitler, güvenli girdi okuma ve ROT47 yardımcısı
```

---

## Rapor ve Dokümantasyon

Projenin mimari tasarımını, OOP ilkelerinin kod üzerindeki karşılıklarını, veri formatlarını ve test senaryolarını içeren detaylı teknik rapor [`docs/Beyblade_Simulasyonu_Raporu.pdf`](docs/Beyblade_Simulasyonu_Raporu.pdf) dosyasında yer almaktadır.
