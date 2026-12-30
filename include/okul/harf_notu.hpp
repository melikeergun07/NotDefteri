#pragma once
#include <array>
#include <string>

namespace okul {

struct HarfEsigi {
    double alt;
    const char* harf;
    double katsayi;  // 4'lük sistem karşılığı
};

// Harf notu kuralının tek kaynağı (büyükten küçüğe).
inline constexpr std::array<HarfEsigi, 9> kHarfTablosu{{
    {90, "AA", 4.0}, {85, "BA", 3.5}, {80, "BB", 3.0}, {75, "CB", 2.5}, {70, "CC", 2.0},
    {65, "DC", 1.5}, {60, "DD", 1.0}, {50, "FD", 0.5}, {0, "FF", 0.0}}};

// Ortalama önce iki ondalığa yuvarlanır (89.99999999 -> 90.00).
std::string harfNotu(double ortalama);
double dortlukKatsayi(double ortalama);

}  // namespace okul
