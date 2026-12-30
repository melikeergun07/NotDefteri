#include "okul/dosya_islemleri.hpp"

#include <cstddef>
#include <filesystem>
#include <fstream>
#include <memory>
#include <system_error>
#include <vector>

#include "okul/hatalar.hpp"
#include "okul/odev.hpp"
#include "okul/proje.hpp"
#include "okul/sinav.hpp"

namespace okul {

namespace {

const std::string kBaslik = "NOTDEFTERI;1";

std::vector<std::string> alanlaraBol(const std::string& satir) {
    std::vector<std::string> alanlar(1);
    for (char c : satir) {
        if (c == ';') alanlar.emplace_back();
        else alanlar.back() += c;
    }
    return alanlar;
}

void alanSayisiDenetle(const std::vector<std::string>& alanlar, std::size_t beklenen) {
    if (alanlar.size() != beklenen) throw NotDefteriHatasi("alan sayısı hatalı");
}

double ondalik(const std::string& metin) {
    std::size_t okunan = 0;
    const double deger = std::stod(metin, &okunan);
    if (okunan != metin.size()) throw NotDefteriHatasi("sayı hatalı: " + metin);
    return deger;
}

int tamsayi(const std::string& metin) {
    std::size_t okunan = 0;
    const int deger = std::stoi(metin, &okunan);
    if (okunan != metin.size()) throw NotDefteriHatasi("tamsayı hatalı: " + metin);
    return deger;
}

// Satır düzeni: ETIKET;no;kod;ad;agirlik;<türe özgü alanlar>
void satirIsle(NotDefteri& defter, const std::vector<std::string>& a) {
    const std::string& etiket = a[0];
    if (etiket == "DERS") {
        alanSayisiDenetle(a, 4);
        defter.dersEkle(a[1], a[2], tamsayi(a[3]));
    } else if (etiket == "OGRENCI") {
        alanSayisiDenetle(a, 4);
        defter.ogrenciEkle(Ogrenci(a[1], a[2], a[3]));
    } else if (etiket == "KAYIT") {
        alanSayisiDenetle(a, 3);
        defter.derseKaydet(a[1], defter.dersBul(a[2]));
    } else if (etiket == "SINAV") {
        alanSayisiDenetle(a, 6);
        defter.dersKaydi(a[1], a[2]) +=
            std::make_unique<Sinav>(a[3], ondalik(a[4]), ondalik(a[5]));
    } else if (etiket == "ODEV") {
        alanSayisiDenetle(a, 7);
        defter.dersKaydi(a[1], a[2]) +=
            std::make_unique<Odev>(a[3], ondalik(a[4]), ondalik(a[5]), tamsayi(a[6]));
    } else if (etiket == "PROJE") {
        alanSayisiDenetle(a, 7);
        defter.dersKaydi(a[1], a[2]) +=
            std::make_unique<Proje>(a[3], ondalik(a[4]), ondalik(a[5]), ondalik(a[6]));
    } else {
        throw NotDefteriHatasi("bilinmeyen etiket: " + etiket);
    }
}

}  // namespace

void kaydet(const NotDefteri& defter, const std::string& dosyaAdi) {
    // Önce geçici dosyaya yazılır; yazma yarıda kalırsa eski dosya bozulmaz.
    const std::string gecici = dosyaAdi + ".tmp";
    {
        std::ofstream dosya(gecici);
        if (!dosya) throw NotDefteriHatasi("Dosya açılamadı: " + dosyaAdi);
        dosya.precision(17);
        dosya << kBaslik << '\n';
        for (const auto& d : defter.dersler()) {
            dosya << "DERS;" << d->kod << ';' << d->ad << ';' << d->kredi << '\n';
        }
        for (const auto& o : defter.ogrenciler()) {
            dosya << "OGRENCI;" << o.no() << ';' << o.ad() << ';' << o.soyad() << '\n';
        }
        for (const auto& o : defter.ogrenciler()) {
            for (const auto& k : defter.karne(o.no()).kayitlar()) {
                dosya << "KAYIT;" << o.no() << ';' << k->ders().kod << '\n';
                for (const auto& d : k->bilesenler()) {
                    dosya << d->etiket() << ';' << o.no() << ';' << k->ders().kod << ';'
                          << d->ad() << ';' << d->agirlik() << ';' << d->veriler() << '\n';
                }
            }
        }
        dosya.flush();
        if (!dosya) throw NotDefteriHatasi("Dosyaya yazılamadı: " + dosyaAdi);
    }
    std::error_code hata;
    std::filesystem::rename(gecici, dosyaAdi, hata);
    if (hata) throw NotDefteriHatasi("Dosya kaydedilemedi: " + dosyaAdi);
}

NotDefteri yukle(const std::string& dosyaAdi) {
    std::ifstream dosya(dosyaAdi);
    if (!dosya) throw NotDefteriHatasi("Dosya açılamadı: " + dosyaAdi);

    std::string satir;
    auto satirOku = [&dosya, &satir] {
        if (!std::getline(dosya, satir)) return false;
        if (!satir.empty() && satir.back() == '\r') satir.pop_back();  // Windows satır sonu
        return true;
    };
    if (!satirOku() || satir != kBaslik) {
        throw NotDefteriHatasi("Bu bir NotDefteri dosyası değil: " + dosyaAdi);
    }

    NotDefteri defter;
    int satirNo = 1;
    while (satirOku()) {
        ++satirNo;
        if (satir.empty()) continue;
        try {
            satirIsle(defter, alanlaraBol(satir));
        } catch (const std::exception& hata) {  // stod/stoi hataları da buraya düşer
            throw NotDefteriHatasi("Dosya satır " + std::to_string(satirNo) + ": " +
                                   hata.what());
        }
    }
    return defter;
}

}  // namespace okul
