#include "okul/ders_kaydi.hpp"

#include <cmath>
#include <utility>

#include "okul/hatalar.hpp"
#include "okul/metin.hpp"

namespace okul {

namespace {
constexpr double kTolerans = 1e-9;
}

DersKaydi::DersKaydi(std::shared_ptr<const DersTanimi> ders) : ders_(std::move(ders)) {
    if (!ders_) throw NotDefteriHatasi("Ders kaydı için ders tanımı gerekli.");
}

DersKaydi& DersKaydi::operator+=(std::unique_ptr<Degerlendirme> degerlendirme) {
    if (!degerlendirme) throw NotDefteriHatasi("Boş değerlendirme eklenemez.");
    if (toplamAgirlik() + degerlendirme->agirlik() > 100.0 + kTolerans) {
        throw AgirlikHatasi("toplam ağırlık 100'ü aşamaz (mevcut " +
                            sayiMetni(toplamAgirlik()) + ").");
    }
    bilesenler_.push_back(std::move(degerlendirme));
    return *this;
}

double DersKaydi::ortalama() const {
    double toplam = 0.0;
    for (const auto& d : bilesenler_) {
        toplam += d->puan() * d->agirlik() / 100.0;  // sanal çağrı
    }
    return toplam;
}

double DersKaydi::toplamAgirlik() const {
    double toplam = 0.0;
    for (const auto& d : bilesenler_) toplam += d->agirlik();
    return toplam;
}

std::string DersKaydi::agirlikUyarisi() const {
    if (std::abs(toplamAgirlik() - 100.0) <= kTolerans) return "";
    return "Uyarı: " + ders_->kod + " ağırlık toplamı " + sayiMetni(toplamAgirlik()) +
           " (100 olmalı).";
}

}  // namespace okul
