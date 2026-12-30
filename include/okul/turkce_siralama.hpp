#pragma once
#include <string>

namespace okul {

// UTF-8 metni Türk alfabesi sırasına göre karşılaştırılabilir anahtara çevirir
// (büyük/küçük harf farkı yok sayılır).
std::u32string siralamaAnahtari(const std::string& metin);

}  // namespace okul
