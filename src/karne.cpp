#include "okul/karne.hpp"

#include <utility>

#include "okul/harf_notu.hpp"
#include "okul/hatalar.hpp"

namespace okul {

DersKaydi& Karne::dersEkle(std::shared_ptr<const DersTanimi> ders) {
    if (ders && bul(ders->kod) != nullptr) {
        throw NotDefteriHatasi("Öğrenci bu derse zaten kayıtlı: " + ders->kod);
    }
    kayitlar_.push_back(std::make_unique<DersKaydi>(std::move(ders)));
    return *kayitlar_.back();
}

const DersKaydi* Karne::bul(const std::string& kod) const {
    for (const auto& k : kayitlar_) {
        if (k->ders().kod == kod) return k.get();
    }
    return nullptr;
}

DersKaydi* Karne::bul(const std::string& kod) {
    for (const auto& k : kayitlar_) {
        if (k->ders().kod == kod) return k.get();
    }
    return nullptr;
}

bool Karne::notVarMi() const {
    for (const auto& k : kayitlar_) {
        if (k->notVarMi()) return true;
    }
    return false;
}

double Karne::gano() const {
    double toplam = 0.0;
    int kredi = 0;
    for (const auto& k : kayitlar_) {
        if (!k->notVarMi()) continue;
        toplam += dortlukKatsayi(k->ortalama()) * k->ders().kredi;
        kredi += k->ders().kredi;
    }
    return kredi == 0 ? 0.0 : toplam / kredi;
}

double Karne::yuzlukOrtalama() const {
    double toplam = 0.0;
    int kredi = 0;
    for (const auto& k : kayitlar_) {
        if (!k->notVarMi()) continue;
        toplam += k->ortalama() * k->ders().kredi;
        kredi += k->ders().kredi;
    }
    return kredi == 0 ? 0.0 : toplam / kredi;
}

}  // namespace okul
