#include "okul/sinav.hpp"

#include <utility>

#include "okul/metin.hpp"

namespace okul {

Sinav::Sinav(std::string ad, double agirlik, double ham)
    : Degerlendirme(std::move(ad), agirlik), ham_(notDogrula(ham)) {}

std::string Sinav::veriler() const { return sayiMetni(ham_); }

}  // namespace okul
