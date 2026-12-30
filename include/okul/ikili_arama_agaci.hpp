#pragma once
#include <memory>
#include <utility>

namespace okul {

// Dengesiz ikili arama ağacı; yalnız operator< gerektirir.
template <typename T>
class IkiliAramaAgaci {
public:
    void ekle(T deger) {
        std::unique_ptr<Dugum>* yer = &kok_;
        while (*yer) {
            yer = deger < (*yer)->deger ? &(*yer)->sol : &(*yer)->sag;
        }
        *yer = std::make_unique<Dugum>(Dugum{std::move(deger), nullptr, nullptr});
    }

    // İç sıra (sol, kök, sağ) gezinme: elemanlar küçükten büyüğe verilir.
    template <typename Islev>
    void icSiraGez(Islev islev) const {
        gez(kok_.get(), islev);
    }

private:
    struct Dugum {
        T deger;
        std::unique_ptr<Dugum> sol;
        std::unique_ptr<Dugum> sag;
    };

    template <typename Islev>
    static void gez(const Dugum* dugum, Islev& islev) {
        if (dugum == nullptr) return;
        gez(dugum->sol.get(), islev);
        islev(dugum->deger);
        gez(dugum->sag.get(), islev);
    }

    std::unique_ptr<Dugum> kok_;
};

}  // namespace okul
