#pragma once
#include "okul/degerlendirme.hpp"

namespace okul {

class Proje : public Degerlendirme {
public:
    Proje(std::string ad, double agirlik, double rapor, double sunum);
    double puan() const override;  // rapor %40 + sunum %60
    std::string tur() const override { return "Proje"; }
    std::string etiket() const override { return "PROJE"; }
    std::string veriler() const override;

private:
    double rapor_;
    double sunum_;
};

}  // namespace okul
