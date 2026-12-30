#pragma once
#include <cstddef>
#include <memory>
#include <utility>

namespace okul {

template <typename T>
struct Dugum {
    T deger;
    std::unique_ptr<Dugum<T>> sonraki;
};

// V = T ise değiştirilebilir, V = const T ise salt okunur yineleyici.
template <typename T, typename V = T>
class ListeYineleyici {
public:
    explicit ListeYineleyici(Dugum<T>* dugum) : dugum_(dugum) {}
    V& operator*() const { return dugum_->deger; }
    V* operator->() const { return &dugum_->deger; }
    ListeYineleyici& operator++() {
        dugum_ = dugum_->sonraki.get();
        return *this;
    }
    bool operator==(const ListeYineleyici& diger) const { return dugum_ == diger.dugum_; }

private:
    Dugum<T>* dugum_;  // gözlemci, sahiplik almaz
};

// Tek bağlı liste. Düğümler yer değiştirmediği için eleman adresleri kalıcıdır.
template <typename T>
class Liste {
public:
    using iterator = ListeYineleyici<T>;
    using const_iterator = ListeYineleyici<T, const T>;

    Liste() = default;
    Liste(const Liste&) = delete;
    Liste& operator=(const Liste&) = delete;
    Liste(Liste&& diger) noexcept
        : bas_(std::move(diger.bas_)),
          son_(std::exchange(diger.son_, nullptr)),
          boyut_(std::exchange(diger.boyut_, 0)) {}
    Liste& operator=(Liste&& diger) noexcept {
        if (this != &diger) {
            temizle();
            bas_ = std::move(diger.bas_);
            son_ = std::exchange(diger.son_, nullptr);
            boyut_ = std::exchange(diger.boyut_, 0);
        }
        return *this;
    }
    ~Liste() { temizle(); }

    T& ekleSona(T deger) {  // O(1)
        auto yeni = std::unique_ptr<Dugum<T>>(new Dugum<T>{std::move(deger), nullptr});
        Dugum<T>* ham = yeni.get();  // taşımadan önce adresi al
        if (son_ == nullptr) {
            bas_ = std::move(yeni);
        } else {
            son_->sonraki = std::move(yeni);
        }
        son_ = ham;
        ++boyut_;
        return ham->deger;
    }

    // Düğümleri döngüyle siler; uzun listede özyinelemeli yıkım yığını taşırmaz.
    void temizle() noexcept {
        while (bas_) bas_ = std::move(bas_->sonraki);
        son_ = nullptr;
        boyut_ = 0;
    }

    std::size_t boyut() const { return boyut_; }
    bool bosMu() const { return boyut_ == 0; }

    iterator begin() { return iterator(bas_.get()); }
    iterator end() { return iterator(nullptr); }
    const_iterator begin() const { return const_iterator(bas_.get()); }
    const_iterator end() const { return const_iterator(nullptr); }

private:
    std::unique_ptr<Dugum<T>> bas_;
    Dugum<T>* son_ = nullptr;
    std::size_t boyut_ = 0;
};

}  // namespace okul
