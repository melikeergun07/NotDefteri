#pragma once
#include <sstream>
#include <string>

namespace okul {

// Boş olmayan; ';' (dosya ayırıcısı) ve denetim karakteri içermeyen metin.
inline bool metinGecerliMi(const std::string& metin) {
    bool doluKarakterVar = false;
    for (char c : metin) {
        const auto u = static_cast<unsigned char>(c);
        if (c == ';' || u < 32 || u == 127) return false;
        if (c != ' ') doluKarakterVar = true;
    }
    return doluKarakterVar;
}

// 90.0 -> "90", 87.5 -> "87.5"
inline std::string sayiMetni(double sayi) {
    std::ostringstream akis;
    akis << sayi;
    return akis.str();
}

}  // namespace okul
