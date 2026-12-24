#ifndef OYUNCU_H
#define OYUNCU_H

#include "Kullanici.h"
#include "Beyblade.h"

// Kullanici'dan turetildi, oyuna ozgu alanlari ekliyor
class Oyuncu : public Kullanici {
private:
    int       bakiye;
    Beyblade* beyblade;

public:
    Oyuncu(const string& kAd, const string& i, const string& s, int b)
        : Kullanici(kAd, i, s), bakiye(b), beyblade(NULL) {}

    ~Oyuncu() { delete beyblade; }

    int       getBakiye()   const { return bakiye; }
    Beyblade* getBeyblade() const { return beyblade; }

    void setBakiye(int b)         { bakiye = b; }
    void setBeyblade(Beyblade* b) { beyblade = b; }

    void ekBakiye(int m) { bakiye += m; }
    void azBakiye(int m) { bakiye = (bakiye >= m) ? bakiye - m : 0; }

    void bilgiGoster() const override {
        cout << kullaniciAdi << " | " << isim
             << " | Bakiye: " << bakiye << endl;
    }
};

#endif
