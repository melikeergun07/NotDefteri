#include "okul/turkce_siralama.hpp"

#include <cstddef>

namespace okul {

namespace {

// Aynı indisteki küçük ve büyük harf aynı sıradadır. q, w, x yabancı adlar için eklendi.
const std::u32string kKucuk = U"abcçdefgğhıijklmnoöpqrsştuüvwxyz";
const std::u32string kBuyuk = U"ABCÇDEFGĞHIİJKLMNOÖPQRSŞTUÜVWXYZ";

char32_t siraDegeri(char32_t harf) {
    auto konum = kKucuk.find(harf);
    if (konum == std::u32string::npos) konum = kBuyuk.find(harf);
    if (konum != std::u32string::npos) return static_cast<char32_t>(0x1000 + konum);
    return harf;  // boşluk, tire vb. harflerden önce gelir
}

}  // namespace

std::u32string siralamaAnahtari(const std::string& metin) {
    std::u32string anahtar;
    std::size_t i = 0;
    while (i < metin.size()) {
        const auto ilk = static_cast<unsigned char>(metin[i]);
        std::size_t uzunluk = 1;
        char32_t kod = ilk;
        if ((ilk & 0xE0) == 0xC0) { uzunluk = 2; kod = ilk & 0x1F; }
        else if ((ilk & 0xF0) == 0xE0) { uzunluk = 3; kod = ilk & 0x0F; }
        else if ((ilk & 0xF8) == 0xF0) { uzunluk = 4; kod = ilk & 0x07; }
        for (std::size_t j = 1; j < uzunluk && i + j < metin.size(); ++j) {
            kod = (kod << 6) | (static_cast<unsigned char>(metin[i + j]) & 0x3F);
        }
        anahtar.push_back(siraDegeri(kod));
        i += uzunluk;
    }
    return anahtar;
}

}  // namespace okul
