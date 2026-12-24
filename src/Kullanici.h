#ifndef KULLANICI_H
#define KULLANICI_H

#include <iostream>
#include <string>
using namespace std;

// soyut taban sinif — Admin ve Oyuncu buradan turetiliyor
class Kullanici {
protected:
    string kullaniciAdi;
    string isim;
    string sifre;

public:
    Kullanici(const string& kAd, const string& i, const string& s)
        : kullaniciAdi(kAd), isim(i), sifre(s) {}

    virtual ~Kullanici() {}

    string getKullaniciAdi() const { return kullaniciAdi; }
    string getIsim()         const { return isim; }
    string getSifre()        const { return sifre; }

    void setIsim(const string& i)  { isim = i; }
    void setSifre(const string& s) { sifre = s; }

    // her alt sinif kendi bilgisini farkli gosterecek
    virtual void bilgiGoster() const = 0;
};

#endif
