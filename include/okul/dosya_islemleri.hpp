#pragma once
#include <string>

#include "okul/not_defteri.hpp"

namespace okul {

// Hata durumunda NotDefteriHatasi (veya alt sınıfı) fırlatır.
void kaydet(const NotDefteri& defter, const std::string& dosyaAdi);

// Yeni bir NotDefteri döndürür; dosya bozuksa çağıranın eski verisi değişmez.
NotDefteri yukle(const std::string& dosyaAdi);

}  // namespace okul
