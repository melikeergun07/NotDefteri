#pragma once
#include <cstddef>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

namespace okul {

// Zincirlemeli hash tablosu; ortalama O(1) ekleme ve arama.
template <typename Anahtar, typename Deger>
class HashTablosu {
public:
    // Anahtar zaten varsa false döner, tablo değişmez.
    bool ekle(const Anahtar& anahtar, Deger deger) {
        if (bul(anahtar) != nullptr) return false;
        if (boyut_ + 1 > kovalar_.size() * 3 / 4) buyut();
        auto& bas = kovalar_[indis(anahtar, kovalar_.size())];
        bas = std::make_unique<Dugum>(Dugum{anahtar, std::move(deger), std::move(bas)});
        ++boyut_;
        return true;
    }

    const Deger* bul(const Anahtar& anahtar) const {
        if (kovalar_.empty()) return nullptr;
        const Dugum* d = kovalar_[indis(anahtar, kovalar_.size())].get();
        for (; d != nullptr; d = d->sonraki.get()) {
            if (d->anahtar == anahtar) return &d->deger;
        }
        return nullptr;
    }

    std::size_t boyut() const { return boyut_; }

private:
    struct Dugum {
        Anahtar anahtar;
        Deger deger;
        std::unique_ptr<Dugum> sonraki;
    };

    static std::size_t indis(const Anahtar& anahtar, std::size_t kovaSayisi) {
        return std::hash<Anahtar>{}(anahtar) % kovaSayisi;
    }

    void buyut() {
        const std::size_t yeniBoyut = kovalar_.empty() ? 16 : kovalar_.size() * 2;
        std::vector<std::unique_ptr<Dugum>> yeni(yeniBoyut);
        for (auto& bas : kovalar_) {
            while (bas) {
                auto dugum = std::move(bas);
                bas = std::move(dugum->sonraki);
                auto& hedef = yeni[indis(dugum->anahtar, yeniBoyut)];
                dugum->sonraki = std::move(hedef);
                hedef = std::move(dugum);
            }
        }
        kovalar_ = std::move(yeni);
    }

    std::vector<std::unique_ptr<Dugum>> kovalar_;
    std::size_t boyut_ = 0;
};

}  // namespace okul
