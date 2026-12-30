// NotDefteri konsol menüsü. Burada yalnız giriş/çıkış vardır; iş kuralları sınıflardadır.
#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <memory>
#include <string>

#include "okul/dosya_islemleri.hpp"
#include "okul/hatalar.hpp"
#include "okul/metin.hpp"
#include "okul/not_defteri.hpp"
#include "okul/odev.hpp"
#include "okul/proje.hpp"
#include "okul/sinav.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

struct GirdiBitti {};  // std::cin kapandı (Ctrl+D / Ctrl+Z)

std::string satirOku(const std::string& istem) {
    std::cout << istem << std::flush;
    std::string satir;
    if (!std::getline(std::cin, satir)) throw GirdiBitti{};
    const auto ilk = satir.find_first_not_of(" \t\r");
    if (ilk == std::string::npos) return "";
    const auto son = satir.find_last_not_of(" \t\r");
    return satir.substr(ilk, son - ilk + 1);
}

// Geçerli bir sayı girilene kadar yeniden sorar. Ondalık ayırıcı nokta ya da virgül.
double sayiOku(const std::string& istem) {
    while (true) {
        std::string metin = satirOku(istem);
        for (char& c : metin) {
            if (c == ',') c = '.';
        }
        try {
            std::size_t okunan = 0;
            const double deger = std::stod(metin, &okunan);
            if (okunan == metin.size()) return deger;
        } catch (const std::exception&) {
            // aşağıdaki ileti yazılır
        }
        std::cout << "Lütfen bir sayı girin.\n";
    }
}

int tamsayiOku(const std::string& istem) {
    while (true) {
        const std::string metin = satirOku(istem);
        try {
            std::size_t okunan = 0;
            const int deger = std::stoi(metin, &okunan);
            if (okunan == metin.size()) return deger;
        } catch (const std::exception&) {
            // aşağıdaki ileti yazılır
        }
        std::cout << "Lütfen bir tamsayı girin.\n";
    }
}

void menuYaz() {
    std::cout << "\n====== NotDefteri ======\n"
                 "1) Öğrenci ekle      2) Ders tanımla      3) Derse kaydet\n"
                 "4) Not gir           5) Karne göster      6) Ders raporu\n"
                 "7) Örnek veri yükle  8) Onur listesi      9) Alfabetik liste\n"
                 "10) Genel raporlar   11) Dosyaya kaydet   12) Dosyadan yükle\n"
                 "13) Öğrenci listesi  0) Çıkış\n";
}

void ogrenciEkle(okul::NotDefteri& defter) {
    const std::string no = satirOku("Öğrenci no (9 rakam): ");
    const std::string ad = satirOku("Ad: ");
    const std::string soyad = satirOku("Soyad: ");
    defter.ogrenciEkle(okul::Ogrenci(no, ad, soyad));
    std::cout << "Eklendi: " << defter.ogrenciBul(no) << '\n';
}

void dersTanimla(okul::NotDefteri& defter) {
    const std::string kod = satirOku("Ders kodu: ");
    const std::string ad = satirOku("Ders adı: ");
    const int kredi = tamsayiOku("Kredi: ");
    defter.dersEkle(kod, ad, kredi);
    std::cout << "Ders tanımlandı: " << kod << '\n';
}

void derseKaydet(okul::NotDefteri& defter) {
    const std::string no = satirOku("Öğrenci no: ");
    const std::string kod = satirOku("Ders kodu: ");
    defter.derseKaydet(no, defter.dersBul(kod));
    std::cout << "Kayıt yapıldı: " << defter.ogrenciBul(no) << " -> " << kod << '\n';
}

void notGir(okul::NotDefteri& defter) {
    const std::string no = satirOku("Öğrenci no: ");
    const std::string kod = satirOku("Ders kodu: ");
    okul::DersKaydi& kayit = defter.dersKaydi(no, kod);

    const int tur = tamsayiOku("Tür (1 Sınav, 2 Ödev, 3 Proje): ");
    if (tur < 1 || tur > 3) {
        std::cout << "Geçersiz tür.\n";
        return;
    }
    const std::string ad = satirOku("Değerlendirme adı: ");
    const double agirlik = sayiOku("Ağırlık (%): ");

    std::unique_ptr<okul::Degerlendirme> yeni;
    if (tur == 1) {
        const double ham = sayiOku("Not (0-100): ");
        yeni = std::make_unique<okul::Sinav>(ad, agirlik, ham);
    } else if (tur == 2) {
        const double ham = sayiOku("Ham not (0-100): ");
        const int gun = tamsayiOku("Gecikme (gün): ");
        yeni = std::make_unique<okul::Odev>(ad, agirlik, ham, gun);
    } else {
        const double rapor = sayiOku("Rapor notu (0-100): ");
        const double sunum = sayiOku("Sunum notu (0-100): ");
        yeni = std::make_unique<okul::Proje>(ad, agirlik, rapor, sunum);
    }
    kayit += std::move(yeni);
    std::cout << "Not eklendi.\n";
    if (!kayit.agirlikUyarisi().empty()) std::cout << kayit.agirlikUyarisi() << '\n';
}

void karneGoster(const okul::NotDefteri& defter) {
    const std::string no = satirOku("Öğrenci no: ");
    const okul::Ogrenci& ogrenci = defter.ogrenciBul(no);
    const okul::Karne& karne = defter.karne(no);
    std::cout << "--- Karne: " << ogrenci << " ---\n" << std::fixed;
    if (karne.kayitlar().empty()) std::cout << "Ders kaydı yok.\n";
    for (const auto& k : karne.kayitlar()) {
        std::cout << k->ders().kod << ' ' << k->ders().ad << " (" << k->ders().kredi
                  << " kredi)\n";
        if (!k->notVarMi()) {
            std::cout << "  Henüz not girilmedi.\n";
            continue;
        }
        for (const auto& d : k->bilesenler()) {
            std::cout << "  " << d->tur() << ' ' << d->ad() << " %" << okul::sayiMetni(d->agirlik())
                      << ' ' << std::fixed << std::setprecision(1) << d->puan();
            if (!d->ayrinti().empty()) std::cout << ' ' << d->ayrinti();
            std::cout << '\n';
        }
        std::cout << "  Ortalama: " << std::setprecision(1) << k->ortalama()
                  << "  Harf: " << okul::harfNotu(k->ortalama()) << '\n';
        if (!k->agirlikUyarisi().empty()) std::cout << "  " << k->agirlikUyarisi() << '\n';
    }
    if (karne.notVarMi()) {
        std::cout << "GANO: " << std::setprecision(2) << karne.gano() << '\n';
    } else {
        std::cout << "GANO: -\n";
    }
}

void dersRaporu(const okul::NotDefteri& defter) {
    const std::string kod = satirOku("Ders kodu: ");
    const okul::DersRaporu r = defter.dersRaporu(kod);
    if (r.ogrenciSayisi == 0) {
        std::cout << "Bu derste henüz not yok.\n";
        return;
    }
    std::cout << std::fixed << std::setprecision(1) << "--- Ders raporu: " << kod << " ---\n"
              << "Notu olan öğrenci: " << r.ogrenciSayisi << '\n'
              << "Ortalama: " << r.ortalama << "  En yüksek: " << r.enYuksek
              << "  En düşük: " << r.enDusuk << '\n';
}

void onurListesi(const okul::NotDefteri& defter) {
    const int n = tamsayiOku("Kaç öğrenci: ");
    if (n <= 0) {
        std::cout << "Sayı pozitif olmalı.\n";
        return;
    }
    const auto liste = defter.onurListesi(static_cast<std::size_t>(n));
    if (liste.empty()) std::cout << "Notu olan öğrenci yok.\n";
    int sira = 1;
    for (const auto& [gano, ogrenci] : liste) {
        std::cout << sira++ << ". " << ogrenci << "  GANO " << std::fixed
                  << std::setprecision(2) << gano << '\n';
    }
}

void genelRaporlar(const okul::NotDefteri& defter) {
    std::cout << std::fixed << std::setprecision(1) << "--- Ortalamaya göre ---\n";
    for (const auto& s : defter.ortalamayaGoreListe()) {
        std::cout << s.ogrenci << "  " << s.ortalama << '\n';
    }
    std::cout << "--- Kalanlar (FD/FF) ---\n";
    const auto kalanlar = defter.kalanlar();
    if (kalanlar.empty()) std::cout << "Kalan yok.\n";
    for (const auto& s : kalanlar) {
        std::cout << s.ogrenci << "  " << s.dersKodu << "  " << s.ortalama << ' ' << s.harf
                  << '\n';
    }
    std::cout << "--- Harf notu dağılımı (ders kaydı sayısı) ---\n";
    const auto sayilar = defter.harfHistogrami();
    for (std::size_t i = 0; i < sayilar.size(); ++i) {
        std::cout << okul::kHarfTablosu[i].harf << " | " << std::string(sayilar[i], '#') << ' '
                  << sayilar[i] << '\n';
    }
}

std::string dosyaAdiOku() {
    const std::string ad = satirOku("Dosya adı (boş: notlar.ndf): ");
    return ad.empty() ? "notlar.ndf" : ad;
}

void secimUygula(okul::NotDefteri& defter, int secim) {
    switch (secim) {
        case 1: ogrenciEkle(defter); break;
        case 2: dersTanimla(defter); break;
        case 3: derseKaydet(defter); break;
        case 4: notGir(defter); break;
        case 5: karneGoster(defter); break;
        case 6: dersRaporu(defter); break;
        case 7:
            defter.ornekVeriEkle();
            std::cout << "Örnek veri yüklendi (3 öğrenci, 2 ders).\n";
            break;
        case 8: onurListesi(defter); break;
        case 9:
            for (const auto& o : defter.alfabetikListe()) {
                std::cout << o.soyad() << ", " << o.ad() << " (" << o.no() << ")\n";
            }
            break;
        case 10: genelRaporlar(defter); break;
        case 11:
            okul::kaydet(defter, dosyaAdiOku());
            std::cout << "Kaydedildi.\n";
            break;
        case 12:
            defter = okul::yukle(dosyaAdiOku());
            std::cout << "Yüklendi (" << defter.ogrenciler().boyut() << " öğrenci).\n";
            break;
        case 13:
            for (const auto& o : defter.ogrenciler()) std::cout << o << '\n';
            break;
        default: std::cout << "Geçersiz seçim.\n"; break;
    }
}

}  // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    okul::NotDefteri defter;
    try {
        while (true) {
            menuYaz();
            const int secim = tamsayiOku("Seçiminiz: ");
            if (secim == 0) break;
            try {
                secimUygula(defter, secim);
            } catch (const okul::NotDefteriHatasi& hata) {
                std::cout << hata.what() << '\n';
            }
        }
    } catch (const GirdiBitti&) {
        std::cout << '\n';
    }
    std::cout << "Güle güle.\n";
}
