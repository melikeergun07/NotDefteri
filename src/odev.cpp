#include "okul/odev.hpp"

#include <algorithm>
#include <utility>

#include "okul/hatalar.hpp"
#include "okul/metin.hpp"

namespace okul {

Odev::Odev(std::string ad, double agirlik, double ham, int gecikmeGun)
    : Degerlendirme(std::move(ad), agirlik), ham_(notDogrula(ham)), gecikmeGun_(gecikmeGun) {
    if (gecikmeGun_ < 0) throw GecersizNot("gecikme günü negatif olamaz.");
}

double Odev::puan() const {
    return std::max(0.0, ham_ - kGunlukCeza * gecikmeGun_);
}

std::string Odev::veriler() const {
    return sayiMetni(ham_) + ';' + std::to_string(gecikmeGun_);
}

std::string Odev::ayrinti() const {
    if (gecikmeGun_ == 0) return "";
    return "(ham " + sayiMetni(ham_) + ", " + std::to_string(gecikmeGun_) + " gün gecikme)";
}

}  // namespace okul
