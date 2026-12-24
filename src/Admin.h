#ifndef ADMIN_H
#define ADMIN_H

#include "Kullanici.h"

// Kullanici'dan turetildi, yonetici islemlerini temsil ediyor
class Admin : public Kullanici {
public:
    Admin(const string& kAd, const string& i, const string& s)
        : Kullanici(kAd, i, s) {}

    void bilgiGoster() const override {
        cout << "[ADMIN] " << kullaniciAdi << " (" << isim << ")" << endl;
    }
};

#endif
