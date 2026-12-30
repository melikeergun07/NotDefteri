# NotDefteri — Öğrenci Not Yönetim Sistemi

Yazılım Geliştirme I (BILB2001), 2026–2027 Güz, Proje 1. C++20 konsol uygulaması.

Dersleri, öğrencileri ve değerlendirmeleri tutar; her değerlendirmeyi kendi türünün kuralıyla
puanlar; ağırlıklı ortalama, harf notu ve GANO hesaplar.

## Ekip

| Ad Soyad | Öğrenci no | Sorumlu olduğu bölüm |
|---|---|---|
| Berfin Dağdelen | 453714 | Öğrenci, değerlendirme türleri, ders kaydı, harf notu ve GANO, testler |
| Melike Ergün | 453750 | Liste ve diğer veri yapıları, NotDefteri sınıfı, menü, dosya kaydetme ve yükleme |

## Gereksinimler

CMake 3.20+, C++20 derleyici (g++ 11+, clang++ 14+ ya da Visual Studio 2022), Git.
Harici kütüphane yoktur.

## Derleme, çalıştırma, test

macOS / Linux:

```bash
cmake -S . -B build
cmake --build build
./build/uygulama
ctest --test-dir build --output-on-failure
```

Windows (Visual Studio 2022, PowerShell):

```powershell
cmake -S . -B build
cmake --build build --config Debug
chcp 65001
.\build\Debug\uygulama.exe
ctest --test-dir build -C Debug --output-on-failure
```

Sanitizer'lı derleme (g++ / clang++):

```bash
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer"
cmake --build build-asan
./build-asan/testler
```

### Denenen ortamlar

Ubuntu 24.04 üzerinde g++ 13.3 ve clang++ 18.1 ile (CMake 3.20.5 ve 4.5.1) derlendi ve test
edildi. **Windows/MSVC ve macOS üzerinde denenmedi.**

## Menü

| Seçim | İşlem |
|---|---|
| 1–6 | Öğrenci ekle, ders tanımla, derse kaydet, not gir, karne, ders raporu |
| 7 | Örnek veri yükle |
| 8 | Onur listesi (GANO'ya göre ilk N) |
| 9 | Soyada göre alfabetik liste |
| 10 | Ortalamaya göre liste, kalanlar, harf notu histogramı |
| 11, 12 | Dosyaya kaydet, dosyadan yükle |
| 13 | Öğrenci listesi (ekleme sırasıyla) |
| 0 | Çıkış |

## Örnek veri

Menüde 7 ile yüklenir.

| No | Öğrenci | BILB2001 (5 kredi) | MAT2001 (4 kredi) | GANO |
|---|---|---|---|---|
| 202612345 | Ayşe Yılmaz | 82.4 BB | — | 3.00 |
| 202612346 | Mehmet Çelik | 46.8 FF | — | 0.00 |
| 202612347 | Zeynep Şahin | 95.2 AA | 86.0 BA | 3.78 |

## Kurallar ve tasarım kararları

- Öğrenci no 9 rakamdır; ad ve soyad boş olamaz. Metinlerde `;` kullanılamaz (dosya ayırıcısı).
- Notlar 0–100 arasıdır. Ödevde gecikme günü başına 10 puan kırılır. Proje: rapor %40, sunum %60.
- Toplam ağırlık 100'den azsa uyarı verilir; 100'ü aşacak ekleme reddedilir (`AgirlikHatasi`).
- Ağırlığı tamamlanmamış dersin ortalaması, girilen notların ağırlıklı toplamıdır (geçicidir).
- Harf: AA 90+, BA 85+, BB 80+, CB 75+, CC 70+, DC 65+, DD 60+, FD 50+, FF.
  4'lük karşılıklar sırasıyla 4.0, 3.5, 3.0, 2.5, 2.0, 1.5, 1.0, 0.5, 0.0.
- Hiç notu olmayan ders GANO'ya katılmaz. "Kalan" = FD ya da FF alınan ders.

## Tamamlanan ek puan maddeleri (en çok +15 sayılır)

| Madde | Yer |
|---|---|
| E1 Öbek: onur listesi | `obek.hpp`, menü 8 |
| E2 İkili arama ağacı: alfabetik liste | `ikili_arama_agaci.hpp`, menü 9 |
| E3 Hash tablosu: O(1) arama | `hash_tablosu.hpp` |
| E4 İstisna sınıfları | `hatalar.hpp` |
| E5 Generic algoritmalar: raporlar | `algoritmalar.hpp`, menü 10 |
| E6 Dosyaya kaydetme ve yükleme | `dosya_islemleri.cpp`, menü 11–12 |

## Klasör yapısı

```
include/okul/   başlıklar ve şablonlar
src/            .cpp dosyaları, menü main.cpp
tests/          testler.cpp
docs/           rapor, sınıf diyagramı
```

## Bilinen sınırlar

- Kayıt silme ve not düzeltme yoktur (istenmedi).
- Kaydedilmeyen veri programdan çıkınca kaybolur.
- Windows konsolundan Türkçe harf **girişi** denenmedi; sorun olursa adları ASCII yazın.
