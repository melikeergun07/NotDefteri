#pragma once
#include <string>

namespace okul {

// Aynı ders tanımı bütün ders kayıtlarınca shared_ptr<const DersTanimi> ile paylaşılır.
struct DersTanimi {
    std::string kod;
    std::string ad;
    int kredi = 0;
};

}  // namespace okul
