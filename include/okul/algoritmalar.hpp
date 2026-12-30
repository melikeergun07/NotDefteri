#pragma once
#include <cstddef>
#include <utility>
#include <vector>

namespace okul {

// Kararlı araya sokmalı sıralama. once(a, b): a, b'den önce gelmeli mi?
template <typename T, typename Karsilastir>
void sirala(std::vector<T>& dizi, Karsilastir once) {
    for (std::size_t i = 1; i < dizi.size(); ++i) {
        T aday = std::move(dizi[i]);
        std::size_t j = i;
        while (j > 0 && once(aday, dizi[j - 1])) {
            dizi[j] = std::move(dizi[j - 1]);
            --j;
        }
        dizi[j] = std::move(aday);
    }
}

// Koşulu sağlayan elemanların kopyalarını sırasını koruyarak döndürür.
template <typename T, typename Kosul>
std::vector<T> filtrele(const std::vector<T>& dizi, Kosul kosul) {
    std::vector<T> sonuc;
    for (const auto& eleman : dizi) {
        if (kosul(eleman)) sonuc.push_back(eleman);
    }
    return sonuc;
}

}  // namespace okul
