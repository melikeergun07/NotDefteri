#include "okul/proje.hpp"

#include <utility>

#include "okul/metin.hpp"

namespace okul {

Proje::Proje(std::string ad, double agirlik, double rapor, double sunum)
    : Degerlendirme(std::move(ad), agirlik),
      rapor_(notDogrula(rapor)),
      sunum_(notDogrula(sunum)) {}

double Proje::puan() const { return (rapor_ * 40.0 + sunum_ * 60.0) / 100.0; }

std::string Proje::veriler() const { return sayiMetni(rapor_) + ';' + sayiMetni(sunum_); }

}  // namespace okul
