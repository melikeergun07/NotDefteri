#include "okul/harf_notu.hpp"

#include <cmath>

namespace okul {

namespace {

const HarfEsigi& esikBul(double ortalama) {
    const double yuvarlak = std::round(ortalama * 100.0) / 100.0;
    for (const auto& esik : kHarfTablosu) {
        if (yuvarlak >= esik.alt) return esik;
    }
    return kHarfTablosu.back();
}

}  // namespace

std::string harfNotu(double ortalama) { return esikBul(ortalama).harf; }

double dortlukKatsayi(double ortalama) { return esikBul(ortalama).katsayi; }

}  // namespace okul
