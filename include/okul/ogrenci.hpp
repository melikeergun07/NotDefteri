#pragma once
#include <compare>
#include <ostream>
#include <string>

namespace okul {

class Ogrenci {
public:
    // Geçersiz veri saklanmaz: nesnenin alanları boş kalır, gecerliMi() false döner.
    Ogrenci(std::string no, std::string ad, std::string soyad);

    const std::string& no() const { return no_; }
    const std::string& ad() const { return ad_; }
    const std::string& soyad() const { return soyad_; }
    bool gecerliMi() const { return !no_.empty(); }

    // İki öğrencinin aynılığı ve sırası yalnız numaraya bağlıdır.
    bool operator==(const Ogrenci& diger) const { return no_ == diger.no_; }
    std::strong_ordering operator<=>(const Ogrenci& diger) const { return no_ <=> diger.no_; }

    friend std::ostream& operator<<(std::ostream& os, const Ogrenci& ogrenci);

private:
    std::string no_;
    std::string ad_;
    std::string soyad_;
};

}  // namespace okul
