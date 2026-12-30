#include "okul/not_defteri.hpp"

#include <algorithm>
#include <utility>

#include "okul/algoritmalar.hpp"
#include "okul/hatalar.hpp"
#include "okul/ikili_arama_agaci.hpp"
#include "okul/metin.hpp"
#include "okul/obek.hpp"
#include "okul/odev.hpp"
#include "okul/proje.hpp"
#include "okul/sinav.hpp"
#include "okul/turkce_siralama.hpp"

namespace okul {

namespace {

// Ağaçta sıralama ölçütü; Ogrenci sınıfının <=> kuralına dokunmaz.
struct SoyadSirasi {
    const Ogrenci* ogrenci;
};

bool operator<(const SoyadSirasi& a, const SoyadSirasi& b) {
    const auto soyadA = siralamaAnahtari(a.ogrenci->soyad());
    const auto soyadB = siralamaAnahtari(b.ogrenci->soyad());
    if (soyadA != soyadB) return soyadA < soyadB;
    const auto adA = siralamaAnahtari(a.ogrenci->ad());
    const auto adB = siralamaAnahtari(b.ogrenci->ad());
    if (adA != adB) return adA < adB;
    return a.ogrenci->no() < b.ogrenci->no();
}

}  // namespace

void NotDefteri::ogrenciEkle(const Ogrenci& ogrenci) {
    if (!ogrenci.gecerliMi()) {
        throw NotDefteriHatasi(
            "Geçersiz öğrenci: numara 9 rakam olmalı; ad ve soyad boş olamaz, ';' içeremez.");
    }
    if (dizin_.bul(ogrenci.no()) != nullptr) {
        throw NotDefteriHatasi("Bu numara zaten kayıtlı: " + ogrenci.no());
    }
    karneler_.push_back(std::make_unique<Karne>());
    const Ogrenci& eklenen = ogrenciler_.ekleSona(ogrenci);
    dizin_.ekle(eklenen.no(), DizinKaydi{&eklenen, karneler_.size() - 1});
}

std::shared_ptr<const DersTanimi> NotDefteri::dersEkle(const std::string& kod,
                                                       const std::string& ad, int kredi) {
    if (!metinGecerliMi(kod) || !metinGecerliMi(ad)) {
        throw NotDefteriHatasi("Ders kodu ve adı boş olamaz, ';' içeremez.");
    }
    if (kredi < 1 || kredi > 30) throw NotDefteriHatasi("Kredi 1 ile 30 arasında olmalı.");
    for (const auto& d : dersler_) {
        if (d->kod == kod) throw NotDefteriHatasi("Bu ders kodu zaten tanımlı: " + kod);
    }
    dersler_.push_back(std::make_shared<const DersTanimi>(DersTanimi{kod, ad, kredi}));
    return dersler_.back();
}

const NotDefteri::DizinKaydi& NotDefteri::dizinBul(const std::string& no) const {
    const DizinKaydi* kayit = dizin_.bul(no);
    if (kayit == nullptr) throw OgrenciBulunamadi(no);
    return *kayit;
}

const Ogrenci& NotDefteri::ogrenciBul(const std::string& no) const {
    return *dizinBul(no).ogrenci;
}

std::shared_ptr<const DersTanimi> NotDefteri::dersBul(const std::string& kod) const {
    for (const auto& d : dersler_) {
        if (d->kod == kod) return d;
    }
    throw NotDefteriHatasi("Ders bulunamadı: " + kod);
}

Karne& NotDefteri::karne(const std::string& no) { return *karneler_[dizinBul(no).karneSirasi]; }

const Karne& NotDefteri::karne(const std::string& no) const {
    return *karneler_[dizinBul(no).karneSirasi];
}

DersKaydi& NotDefteri::derseKaydet(const std::string& no,
                                   std::shared_ptr<const DersTanimi> ders) {
    return karne(no).dersEkle(std::move(ders));
}

DersKaydi& NotDefteri::dersKaydi(const std::string& no, const std::string& kod) {
    DersKaydi* kayit = karne(no).bul(kod);
    if (kayit == nullptr) throw NotDefteriHatasi("Öğrenci bu derse kayıtlı değil: " + kod);
    return *kayit;
}

void NotDefteri::ornekVeriEkle() {
    // Çakışma varsa hiçbir şey eklenmeden reddedilir.
    for (const char* no : {"202612345", "202612346", "202612347"}) {
        if (dizin_.bul(no) != nullptr) {
            throw NotDefteriHatasi("Örnek veri yüklenemedi: numara zaten kayıtlı.");
        }
    }
    for (const auto& d : dersler_) {
        if (d->kod == "BILB2001" || d->kod == "MAT2001") {
            throw NotDefteriHatasi("Örnek veri yüklenemedi: ders kodu zaten tanımlı.");
        }
    }
    const auto yg = dersEkle("BILB2001", "Yazılım Geliştirme I", 5);
    const auto mat = dersEkle("MAT2001", "Ayrık Matematik", 4);
    ogrenciEkle(Ogrenci("202612345", "Ayşe", "Yılmaz"));
    ogrenciEkle(Ogrenci("202612346", "Mehmet", "Çelik"));
    ogrenciEkle(Ogrenci("202612347", "Zeynep", "Şahin"));

    DersKaydi& ayse = derseKaydet("202612345", yg);
    ayse += std::make_unique<Sinav>("Ara Sınav", 40, 78);
    ayse += std::make_unique<Odev>("Lab Ödevleri", 20, 90, 1);
    ayse += std::make_unique<Proje>("Dönem Projesi", 40, 85, 90);

    DersKaydi& mehmet = derseKaydet("202612346", yg);
    mehmet += std::make_unique<Sinav>("Ara Sınav", 40, 45);
    mehmet += std::make_unique<Odev>("Lab Ödevleri", 20, 60, 2);
    mehmet += std::make_unique<Proje>("Dönem Projesi", 40, 55, 50);

    DersKaydi& zeynepYg = derseKaydet("202612347", yg);
    zeynepYg += std::make_unique<Sinav>("Ara Sınav", 40, 95);
    zeynepYg += std::make_unique<Odev>("Lab Ödevleri", 20, 100, 0);
    zeynepYg += std::make_unique<Proje>("Dönem Projesi", 40, 90, 95);

    DersKaydi& zeynepMat = derseKaydet("202612347", mat);
    zeynepMat += std::make_unique<Sinav>("Ara Sınav", 40, 80);
    zeynepMat += std::make_unique<Sinav>("Final", 60, 90);
}

DersRaporu NotDefteri::dersRaporu(const std::string& kod) const {
    dersBul(kod);  // ders yoksa hata
    DersRaporu rapor;
    double toplam = 0.0;
    for (const auto& k : karneler_) {
        const DersKaydi* kayit = k->bul(kod);
        if (kayit == nullptr || !kayit->notVarMi()) continue;
        const double ort = kayit->ortalama();
        rapor.enYuksek = rapor.ogrenciSayisi == 0 ? ort : std::max(rapor.enYuksek, ort);
        rapor.enDusuk = rapor.ogrenciSayisi == 0 ? ort : std::min(rapor.enDusuk, ort);
        toplam += ort;
        ++rapor.ogrenciSayisi;
    }
    if (rapor.ogrenciSayisi > 0) rapor.ortalama = toplam / static_cast<double>(rapor.ogrenciSayisi);
    return rapor;
}

std::vector<std::pair<double, std::string>> NotDefteri::onurListesi(std::size_t n) const {
    Obek<std::pair<double, std::string>> obek;
    for (const auto& o : ogrenciler_) {
        const Karne& k = karne(o.no());
        if (k.notVarMi()) obek.ekle({k.gano(), o.ad() + ' ' + o.soyad() + " (" + o.no() + ')'});
    }
    std::vector<std::pair<double, std::string>> sonuc;
    while (sonuc.size() < n && !obek.bosMu()) {
        sonuc.push_back(obek.tepe());
        obek.cikar();
    }
    return sonuc;
}

std::vector<Ogrenci> NotDefteri::alfabetikListe() const {
    IkiliAramaAgaci<SoyadSirasi> agac;
    for (const auto& o : ogrenciler_) agac.ekle(SoyadSirasi{&o});
    std::vector<Ogrenci> sonuc;
    agac.icSiraGez([&sonuc](const SoyadSirasi& s) { sonuc.push_back(*s.ogrenci); });
    return sonuc;
}

std::vector<OrtalamaSatiri> NotDefteri::ortalamayaGoreListe() const {
    std::vector<OrtalamaSatiri> satirlar;
    for (const auto& o : ogrenciler_) {
        const Karne& k = karne(o.no());
        if (k.notVarMi()) satirlar.push_back({o, k.yuzlukOrtalama()});
    }
    sirala(satirlar, [](const OrtalamaSatiri& a, const OrtalamaSatiri& b) {
        return a.ortalama > b.ortalama;
    });
    return satirlar;
}

std::vector<KalanSatiri> NotDefteri::kalanlar() const {
    std::vector<KalanSatiri> hepsi;
    for (const auto& o : ogrenciler_) {
        for (const auto& k : karne(o.no()).kayitlar()) {
            if (!k->notVarMi()) continue;
            hepsi.push_back({o, k->ders().kod, k->ortalama(), harfNotu(k->ortalama())});
        }
    }
    return filtrele(hepsi,
                    [](const KalanSatiri& s) { return dortlukKatsayi(s.ortalama) < 1.0; });
}

std::array<std::size_t, kHarfTablosu.size()> NotDefteri::harfHistogrami() const {
    std::array<std::size_t, kHarfTablosu.size()> sayilar{};
    for (const auto& karnem : karneler_) {
        for (const auto& k : karnem->kayitlar()) {
            if (!k->notVarMi()) continue;
            const std::string harf = harfNotu(k->ortalama());
            for (std::size_t i = 0; i < kHarfTablosu.size(); ++i) {
                if (harf == kHarfTablosu[i].harf) ++sayilar[i];
            }
        }
    }
    return sayilar;
}

}  // namespace okul
