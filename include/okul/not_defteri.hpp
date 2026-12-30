#pragma once
#include <array>
#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "okul/ders_tanimi.hpp"
#include "okul/harf_notu.hpp"
#include "okul/hash_tablosu.hpp"
#include "okul/karne.hpp"
#include "okul/liste.hpp"
#include "okul/ogrenci.hpp"

namespace okul {

struct DersRaporu {
    std::size_t ogrenciSayisi = 0;  // notu girilmiş öğrenci
    double ortalama = 0.0;
    double enYuksek = 0.0;
    double enDusuk = 0.0;
};

struct OrtalamaSatiri {
    Ogrenci ogrenci;
    double ortalama;  // kredi ağırlıklı, 100'lük
};

struct KalanSatiri {
    Ogrenci ogrenci;
    std::string dersKodu;
    double ortalama;
    std::string harf;
};

// Bütün iş kurallarının girişi. Menü ve testler aynı sınıfı kullanır.
class NotDefteri {
public:
    void ogrenciEkle(const Ogrenci& ogrenci);
    std::shared_ptr<const DersTanimi> dersEkle(const std::string& kod, const std::string& ad,
                                               int kredi);
    DersKaydi& derseKaydet(const std::string& no, std::shared_ptr<const DersTanimi> ders);
    void ornekVeriEkle();

    const Ogrenci& ogrenciBul(const std::string& no) const;  // O(1); yoksa OgrenciBulunamadi
    std::shared_ptr<const DersTanimi> dersBul(const std::string& kod) const;
    Karne& karne(const std::string& no);
    const Karne& karne(const std::string& no) const;
    DersKaydi& dersKaydi(const std::string& no, const std::string& kod);

    const Liste<Ogrenci>& ogrenciler() const { return ogrenciler_; }
    const std::vector<std::shared_ptr<const DersTanimi>>& dersler() const { return dersler_; }

    DersRaporu dersRaporu(const std::string& kod) const;
    std::vector<std::pair<double, std::string>> onurListesi(std::size_t n) const;
    std::vector<Ogrenci> alfabetikListe() const;  // soyada, sonra ada göre
    std::vector<OrtalamaSatiri> ortalamayaGoreListe() const;
    std::vector<KalanSatiri> kalanlar() const;  // FD ve FF alınan dersler
    std::array<std::size_t, kHarfTablosu.size()> harfHistogrami() const;

private:
    // Hash tablosunun değeri: listedeki öğrenci ve karnesinin sırası.
    struct DizinKaydi {
        const Ogrenci* ogrenci;
        std::size_t karneSirasi;
    };

    const DizinKaydi& dizinBul(const std::string& no) const;

    Liste<Ogrenci> ogrenciler_;
    std::vector<std::shared_ptr<const DersTanimi>> dersler_;
    std::vector<std::unique_ptr<Karne>> karneler_;
    HashTablosu<std::string, DizinKaydi> dizin_;
};

}  // namespace okul
