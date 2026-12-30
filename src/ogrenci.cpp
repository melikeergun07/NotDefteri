#include "okul/ogrenci.hpp"

#include <utility>

#include "okul/metin.hpp"

namespace okul {

namespace {

bool numaraGecerliMi(const std::string& no) {
    if (no.size() != 9) return false;
    for (char c : no) {
        if (c < '0' || c > '9') return false;
    }
    return true;
}

}  // namespace

Ogrenci::Ogrenci(std::string no, std::string ad, std::string soyad) {
    if (numaraGecerliMi(no) && metinGecerliMi(ad) && metinGecerliMi(soyad)) {
        no_ = std::move(no);
        ad_ = std::move(ad);
        soyad_ = std::move(soyad);
    }
}

std::ostream& operator<<(std::ostream& os, const Ogrenci& ogrenci) {
    return os << ogrenci.ad_ << ' ' << ogrenci.soyad_ << " (" << ogrenci.no_ << ')';
}

}  // namespace okul
