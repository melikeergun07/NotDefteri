#pragma once
#include <stdexcept>
#include <string>

namespace okul {

// Uygulamadaki bütün iş kuralı hatalarının ortak tabanı.
class NotDefteriHatasi : public std::runtime_error {
public:
    explicit NotDefteriHatasi(const std::string& ileti) : std::runtime_error(ileti) {}
};

class GecersizNot : public NotDefteriHatasi {
public:
    explicit GecersizNot(const std::string& ileti)
        : NotDefteriHatasi("Geçersiz not: " + ileti) {}
};

class OgrenciBulunamadi : public NotDefteriHatasi {
public:
    explicit OgrenciBulunamadi(const std::string& no)
        : NotDefteriHatasi("Öğrenci bulunamadı: " + no) {}
};

class AgirlikHatasi : public NotDefteriHatasi {
public:
    explicit AgirlikHatasi(const std::string& ileti)
        : NotDefteriHatasi("Ağırlık hatası: " + ileti) {}
};

}  // namespace okul
