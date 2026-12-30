#pragma once
#include "okul/degerlendirme.hpp"

namespace okul {

class Odev : public Degerlendirme {
public:
    static constexpr double kGunlukCeza = 10.0;

    Odev(std::string ad, double agirlik, double ham, int gecikmeGun);
    double puan() const override;  // gecikme günü başına 10 puan kırılır, en az 0
    std::string tur() const override { return "Ödev"; }
    std::string etiket() const override { return "ODEV"; }
    std::string veriler() const override;
    std::string ayrinti() const override;

private:
    double ham_;
    int gecikmeGun_;
};

}  // namespace okul
