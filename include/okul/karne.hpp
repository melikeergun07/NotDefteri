#pragma once
#include <memory>
#include <string>
#include <vector>

#include "okul/ders_kaydi.hpp"

namespace okul {

// Bir öğrencinin ders kayıtları.
class Karne {
public:
    // Dönen referans, sonradan ders eklense de geçerli kalır (kayıtlar unique_ptr'da).
    DersKaydi& dersEkle(std::shared_ptr<const DersTanimi> ders);
    DersKaydi* bul(const std::string& kod);
    const DersKaydi* bul(const std::string& kod) const;

    bool notVarMi() const;
    double gano() const;           // kredi ağırlıklı, 4'lük; notsuz dersler sayılmaz
    double yuzlukOrtalama() const; // kredi ağırlıklı, 100'lük; notsuz dersler sayılmaz

    const std::vector<std::unique_ptr<DersKaydi>>& kayitlar() const { return kayitlar_; }

private:
    std::vector<std::unique_ptr<DersKaydi>> kayitlar_;
};

}  // namespace okul
