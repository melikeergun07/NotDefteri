#undef NDEBUG  // Release kipinde de assert çalışsın
#include <cassert>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "okul/algoritmalar.hpp"
#include "okul/dosya_islemleri.hpp"
#include "okul/hatalar.hpp"
#include "okul/ikili_arama_agaci.hpp"
#include "okul/not_defteri.hpp"
#include "okul/obek.hpp"
#include "okul/odev.hpp"
#include "okul/proje.hpp"
#include "okul/sinav.hpp"
#include "okul/turkce_siralama.hpp"

using okul::DersKaydi;
using okul::NotDefteri;
using okul::Ogrenci;

namespace {

bool yakin(double a, double b) { return std::abs(a - b) < 1e-9; }

// islev, Hata türünde bir istisna fırlatırsa true.
template <typename Hata, typename Islev>
bool firlatir(Islev islev) {
    try {
        islev();
    } catch (const Hata&) {
        return true;
    }
    return false;
}

std::shared_ptr<const okul::DersTanimi> ornekDers() {
    return std::make_shared<const okul::DersTanimi>(okul::DersTanimi{"D1", "Ders", 3});
}

void ogrenciTestleri() {
    assert(!Ogrenci("12", "", "Yılmaz").gecerliMi());
    assert(!Ogrenci("12345678a", "Ali", "Kaya").gecerliMi());
    assert(!Ogrenci("1234567890", "Ali", "Kaya").gecerliMi());
    assert(!Ogrenci("123456789", "   ", "Kaya").gecerliMi());
    assert(!Ogrenci("123456789", "Ali", "Ka;ya").gecerliMi());
    assert(Ogrenci("12", "Ali", "Kaya").no().empty());  // geçersiz veri saklanmaz

    const Ogrenci a("202612345", "Ayşe", "Yılmaz");
    const Ogrenci b("202612345", "Başka", "Ad");
    const Ogrenci c("202612346", "Ali", "Ak");
    assert(a.gecerliMi() && a == b && a != c && a < c && c > a);
    std::ostringstream akis;
    akis << a;
    assert(akis.str() == "Ayşe Yılmaz (202612345)");
}

void degerlendirmeTestleri() {
    assert(yakin(okul::Sinav("s", 40, 78).puan(), 78));
    assert(yakin(okul::Odev("o", 20, 90, 1).puan(), 80));
    assert(yakin(okul::Odev("o", 20, 15, 3).puan(), 0));  // eksiye düşmez
    assert(yakin(okul::Proje("p", 40, 85, 90).puan(), 88));

    using okul::AgirlikHatasi;
    using okul::GecersizNot;
    assert(firlatir<GecersizNot>([] { okul::Sinav("s", 40, 101); }));
    assert(firlatir<GecersizNot>([] { okul::Sinav("s", 40, -1); }));
    assert(firlatir<GecersizNot>([] { okul::Sinav("s", 40, std::nan("")); }));
    assert(firlatir<GecersizNot>([] { okul::Odev("o", 20, 90, -1); }));
    assert(firlatir<GecersizNot>([] { okul::Proje("p", 40, 85, 150); }));
    assert(firlatir<AgirlikHatasi>([] { okul::Sinav("s", 0, 50); }));
    assert(firlatir<AgirlikHatasi>([] { okul::Sinav("s", 101, 50); }));
}

void dersKaydiTestleri() {
    DersKaydi k(ornekDers());
    assert(!k.notVarMi() && yakin(k.ortalama(), 0));
    k += std::make_unique<okul::Sinav>("s", 40, 78);
    assert(!k.agirlikUyarisi().empty());
    k += std::make_unique<okul::Odev>("o", 20, 90, 1);
    k += std::make_unique<okul::Proje>("p", 40, 85, 90);
    assert(yakin(k.ortalama(), 82.4));
    assert(k.agirlikUyarisi().empty());
    assert(firlatir<okul::AgirlikHatasi>(
        [&k] { k += std::make_unique<okul::Sinav>("fazla", 1, 50); }));
    assert(k.bilesenler().size() == 3);  // reddedilen ekleme kaydı değiştirmez
}

void harfTestleri() {
    assert(okul::harfNotu(100) == "AA" && okul::harfNotu(90) == "AA");
    assert(okul::harfNotu(89.99999999) == "AA");  // yuvarlama
    assert(okul::harfNotu(89.99) == "BA" && okul::harfNotu(85) == "BA");
    assert(okul::harfNotu(82.4) == "BB" && okul::harfNotu(75) == "CB");
    assert(okul::harfNotu(70) == "CC" && okul::harfNotu(65) == "DC");
    assert(okul::harfNotu(60) == "DD" && okul::harfNotu(50) == "FD");
    assert(okul::harfNotu(49.9) == "FF" && okul::harfNotu(0) == "FF");
    assert(yakin(okul::dortlukKatsayi(82.4), 3.0));
}

void listeTestleri() {
    okul::Liste<int> liste;
    assert(liste.bosMu() && liste.begin() == liste.end());
    liste.ekleSona(1);
    assert(liste.boyut() == 1 && *liste.begin() == 1);
    liste.ekleSona(2);
    liste.ekleSona(3);
    for (int& x : liste) x *= 10;
    const okul::Liste<int>& sabit = liste;
    std::vector<int> gezilen;
    for (const auto& x : sabit) gezilen.push_back(x);
    assert((gezilen == std::vector<int>{10, 20, 30}));

    okul::Liste<int> tasinan = std::move(liste);
    assert(tasinan.boyut() == 3 && liste.boyut() == 0 && liste.begin() == liste.end());
    liste.ekleSona(7);  // taşınmış liste yeniden kullanılabilir
    assert(*liste.begin() == 7);
    liste = std::move(tasinan);
    liste.ekleSona(40);
    assert(liste.boyut() == 4);

    okul::Liste<int> uzun;  // yıkıcı yığını taşırmamalı
    for (int i = 0; i < 200000; ++i) uzun.ekleSona(i);
    assert(uzun.boyut() == 200000);
}

void kapTestleri() {
    okul::Obek<int> obek;
    assert(obek.bosMu());
    assert(firlatir<std::out_of_range>([&obek] { obek.tepe(); }));
    assert(firlatir<std::out_of_range>([&obek] { obek.cikar(); }));
    for (int x : {5, 1, 9, 3, 9, 2}) obek.ekle(x);
    std::vector<int> cikan;
    while (!obek.bosMu()) {
        cikan.push_back(obek.tepe());
        obek.cikar();
    }
    assert((cikan == std::vector<int>{9, 9, 5, 3, 2, 1}));

    okul::IkiliAramaAgaci<int> agac;
    for (int x : {5, 1, 9, 3, 2}) agac.ekle(x);
    std::vector<int> sirali;
    agac.icSiraGez([&sirali](int x) { sirali.push_back(x); });
    assert((sirali == std::vector<int>{1, 2, 3, 5, 9}));

    okul::HashTablosu<std::string, int> tablo;
    assert(tablo.bul("yok") == nullptr);
    for (int i = 0; i < 1000; ++i) assert(tablo.ekle(std::to_string(i), i));
    assert(!tablo.ekle("5", 99) && tablo.boyut() == 1000);
    for (int i = 0; i < 1000; ++i) assert(*tablo.bul(std::to_string(i)) == i);

    std::vector<int> d{3, 1, 2};
    okul::sirala(d, [](int a, int b) { return a < b; });
    assert((d == std::vector<int>{1, 2, 3}));
    assert((okul::filtrele(d, [](int x) { return x > 1; }) == std::vector<int>{2, 3}));
    std::vector<int> bos;
    okul::sirala(bos, [](int a, int b) { return a < b; });
    assert(bos.empty());

    using okul::siralamaAnahtari;
    assert(siralamaAnahtari("Can") < siralamaAnahtari("Çelik"));
    assert(siralamaAnahtari("Çelik") < siralamaAnahtari("Demir"));
    assert(siralamaAnahtari("Irmak") < siralamaAnahtari("İnce"));
    assert(siralamaAnahtari("Şahin") < siralamaAnahtari("Tan"));
}

void notDefteriTestleri() {
    NotDefteri bos;
    assert(bos.onurListesi(3).empty() && bos.alfabetikListe().empty());
    assert(bos.kalanlar().empty() && bos.ortalamayaGoreListe().empty());
    assert(firlatir<okul::OgrenciBulunamadi>([&bos] { bos.ogrenciBul("000000000"); }));

    NotDefteri defter;
    defter.ornekVeriEkle();
    assert(defter.ogrenciler().boyut() == 3 && defter.dersler().size() == 2);
    assert(firlatir<okul::NotDefteriHatasi>([&defter] { defter.ornekVeriEkle(); }));
    assert(defter.ogrenciler().boyut() == 3);
    assert(firlatir<okul::NotDefteriHatasi>(
        [&defter] { defter.ogrenciEkle(Ogrenci("12", "", "x")); }));
    assert(firlatir<okul::NotDefteriHatasi>(
        [&defter] { defter.ogrenciEkle(Ogrenci("202612345", "A", "B")); }));
    assert(firlatir<okul::NotDefteriHatasi>([&defter] { defter.dersEkle("BILB2001", "x", 3); }));
    assert(firlatir<okul::NotDefteriHatasi>([&defter] { defter.dersEkle("X", "x", 0); }));
    assert(firlatir<okul::NotDefteriHatasi>(
        [&defter] { defter.derseKaydet("202612345", defter.dersBul("BILB2001")); }));
    assert(firlatir<okul::NotDefteriHatasi>(
        [&defter] { defter.dersKaydi("202612345", "MAT2001"); }));

    // Ders tanımı kopyalanmaz, paylaşılır.
    assert(&defter.dersKaydi("202612345", "BILB2001").ders() ==
           &defter.dersKaydi("202612346", "BILB2001").ders());

    assert(yakin(defter.karne("202612345").gano(), 3.0));
    // Zeynep: YG 95.2 (AA, 5 kredi), MAT 86.0 (BA, 4 kredi)
    assert(yakin(defter.karne("202612347").gano(), (4.0 * 5 + 3.5 * 4) / 9));

    // YG: Ayşe 82.4, Mehmet 46.8, Zeynep 95.2
    const auto r = defter.dersRaporu("BILB2001");
    assert(r.ogrenciSayisi == 3 && yakin(r.enYuksek, 95.2) && yakin(r.enDusuk, 46.8));
    assert(yakin(r.ortalama, (82.4 + 46.8 + 95.2) / 3));

    const auto onur = defter.onurListesi(2);
    assert(onur.size() == 2 && onur[0].second.starts_with("Zeynep"));
    assert(onur[1].second.starts_with("Ayşe"));

    const auto alfa = defter.alfabetikListe();
    assert(alfa[0].soyad() == "Çelik" && alfa[1].soyad() == "Şahin" &&
           alfa[2].soyad() == "Yılmaz");

    const auto sirali = defter.ortalamayaGoreListe();
    assert(sirali.front().ogrenci.ad() == "Zeynep" && sirali.back().ogrenci.ad() == "Mehmet");

    const auto kalan = defter.kalanlar();
    assert(kalan.size() == 1 && kalan[0].ogrenci.ad() == "Mehmet" && kalan[0].harf == "FF");

    const auto h = defter.harfHistogrami();  // AA, BA, BB, ..., FF
    assert(h[0] == 1 && h[1] == 1 && h[2] == 1 && h[8] == 1);

    // Notsuz ders GANO'yu değiştirmez.
    defter.dersEkle("BOS1", "Notsuz", 6);
    defter.derseKaydet("202612345", defter.dersBul("BOS1"));
    assert(yakin(defter.karne("202612345").gano(), 3.0));
}

void dosyaTestleri() {
    const auto yol =
        (std::filesystem::temp_directory_path() / "notdefteri_test.ndf").string();
    NotDefteri defter;
    defter.ornekVeriEkle();
    okul::kaydet(defter, yol);
    okul::kaydet(defter, yol);  // var olan dosyanın üzerine yazılabilir

    NotDefteri okunan = okul::yukle(yol);
    assert(okunan.ogrenciler().boyut() == 3 && okunan.dersler().size() == 2);
    assert(yakin(okunan.dersKaydi("202612345", "BILB2001").ortalama(), 82.4));
    assert(okunan.dersKaydi("202612345", "BILB2001").bilesenler()[1]->tur() == "Ödev");
    assert(yakin(okunan.karne("202612347").gano(), defter.karne("202612347").gano()));

    for (const char* bozuk :
         {"yanlis\n", "NOTDEFTERI;1\nBILINMEYEN;x\n", "NOTDEFTERI;1\nDERS;K;Ad;uc\n",
          "NOTDEFTERI;1\nDERS;K;Ad\n", "NOTDEFTERI;1\nKAYIT;111111111;K\n"}) {
        std::ofstream(yol) << bozuk;
        assert(firlatir<okul::NotDefteriHatasi>([&yol] { okul::yukle(yol); }));
    }
    std::filesystem::remove(yol);
    assert(firlatir<okul::NotDefteriHatasi>([&yol] { okul::yukle(yol); }));
}

}  // namespace

int main() {
    ogrenciTestleri();
    degerlendirmeTestleri();
    dersKaydiTestleri();
    harfTestleri();
    listeTestleri();
    kapTestleri();
    notDefteriTestleri();
    dosyaTestleri();
    std::cout << "Tüm testler geçti\n";
}
