#include "okul/degerlendirme.hpp"

#include <utility>

#include "okul/hatalar.hpp"
#include "okul/metin.hpp"

namespace okul {

Degerlendirme::Degerlendirme(std::string ad, double agirlik)
    : ad_(std::move(ad)), agirlik_(agirlik) {
    if (!metinGecerliMi(ad_)) {
        throw NotDefteriHatasi("Değerlendirme adı boş olamaz, ';' içeremez.");
    }
    if (!(agirlik_ > 0.0 && agirlik_ <= 100.0)) {
        throw AgirlikHatasi("ağırlık 0'dan büyük, en çok 100 olmalı.");
    }
}

double Degerlendirme::notDogrula(double deger) {
    if (!(deger >= 0.0 && deger <= 100.0)) {
        throw GecersizNot("not 0 ile 100 arasında olmalı.");
    }
    return deger;
}

}  // namespace okul
