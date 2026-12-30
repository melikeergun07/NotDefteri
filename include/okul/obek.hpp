#pragma once
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace okul {

// En büyük öbek (max-heap): tepe() her zaman en büyük elemandır.
template <typename T>
class Obek {
public:
    void ekle(T deger) {
        veri_.push_back(std::move(deger));
        std::size_t i = veri_.size() - 1;
        while (i > 0) {  // yukarı taşı
            const std::size_t ust = (i - 1) / 2;
            if (!(veri_[ust] < veri_[i])) break;
            std::swap(veri_[ust], veri_[i]);
            i = ust;
        }
    }

    const T& tepe() const {
        if (bosMu()) throw std::out_of_range("Öbek boş.");
        return veri_.front();
    }

    void cikar() {
        if (bosMu()) throw std::out_of_range("Öbek boş.");
        std::swap(veri_.front(), veri_.back());
        veri_.pop_back();
        std::size_t i = 0;
        while (true) {  // aşağı indir
            std::size_t buyuk = i;
            const std::size_t sol = 2 * i + 1;
            const std::size_t sag = 2 * i + 2;
            if (sol < veri_.size() && veri_[buyuk] < veri_[sol]) buyuk = sol;
            if (sag < veri_.size() && veri_[buyuk] < veri_[sag]) buyuk = sag;
            if (buyuk == i) break;
            std::swap(veri_[i], veri_[buyuk]);
            i = buyuk;
        }
    }

    bool bosMu() const { return veri_.empty(); }
    std::size_t boyut() const { return veri_.size(); }

private:
    std::vector<T> veri_;
};

}  // namespace okul
