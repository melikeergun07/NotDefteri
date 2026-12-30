#pragma once
#include <string>

namespace okul {

// Bütün değerlendirme türlerinin soyut tabanı.
class Degerlendirme {
public:
    Degerlendirme(std::string ad, double agirlik);
    virtual ~Degerlendirme() = default;
    Degerlendirme(const Degerlendirme&) = delete;
    Degerlendirme& operator=(const Degerlendirme&) = delete;

    virtual double puan() const = 0;           // 0-100 arası
    virtual std::string tur() const = 0;       // ekranda görünen tür adı
    virtual std::string etiket() const = 0;    // dosyadaki tür etiketi
    virtual std::string veriler() const = 0;   // türe özgü dosya alanları (';' ayrılmış)
    virtual std::string ayrinti() const { return ""; }

    const std::string& ad() const { return ad_; }
    double agirlik() const { return agirlik_; }  // 40 = %40

protected:
    // 0-100 dışındaki (NaN dahil) notu GecersizNot ile reddeder.
    static double notDogrula(double deger);

private:
    std::string ad_;
    double agirlik_;
};

}  // namespace okul
