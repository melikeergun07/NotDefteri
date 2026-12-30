#pragma once
#include <memory>
#include <string>
#include <vector>

#include "okul/degerlendirme.hpp"
#include "okul/ders_tanimi.hpp"

namespace okul {

// Bir öğrenci x bir ders. Ders tanımını paylaşır, değerlendirmelerine tek başına sahiptir.
class DersKaydi {
public:
    explicit DersKaydi(std::shared_ptr<const DersTanimi> ders);

    // Toplam ağırlık 100'ü aşacaksa AgirlikHatasi fırlatır; kayıt değişmez.
    DersKaydi& operator+=(std::unique_ptr<Degerlendirme> degerlendirme);

    double ortalama() const;  // ağırlıklı toplam
    double toplamAgirlik() const;
    std::string agirlikUyarisi() const;  // toplam 100 ise boş metin
    bool notVarMi() const { return !bilesenler_.empty(); }

    const DersTanimi& ders() const { return *ders_; }
    const std::vector<std::unique_ptr<Degerlendirme>>& bilesenler() const { return bilesenler_; }

private:
    std::shared_ptr<const DersTanimi> ders_;
    std::vector<std::unique_ptr<Degerlendirme>> bilesenler_;
};

}  // namespace okul
