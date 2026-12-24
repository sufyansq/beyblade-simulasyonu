#ifndef BITBEAST_H
#define BITBEAST_H

#include <iostream>
#include <string>
using namespace std;

// soyut sinif, direkt nesne olusturulamaz
// alt siniflar ozelYetenekKullan'i kendileri yazacak
class BitBeast {
protected:
    string canavarAdi;
    string element;
    string ozelSaldiriAdi;

public:
    BitBeast(const string& ad, const string& el, const string& saldiri)
        : canavarAdi(ad), element(el), ozelSaldiriAdi(saldiri) {}

    virtual ~BitBeast() {} // virtual olmasa kalitimda bellek sizintisi olur

    string getAd()         const { return canavarAdi; }
    string getElement()    const { return element; }
    string getSaldiriAdi() const { return ozelSaldiriAdi; }

    virtual void ozelYetenekKullan(double& hiz, double& saldiriGucu,
                                   double& savunma, bool& rakipDondu) = 0;
};

// ----- turetilmis canavar siniflari -----

class Dragoon : public BitBeast {
public:
    Dragoon() : BitBeast("Dragoon", "Hava", "Storm Attack") {}

    void ozelYetenekKullan(double& hiz, double& saldiriGucu,
                           double& savunma, bool& rakipDondu) override {
        cout << "[YETENEK] Dragoon kukredi! Hiz gecici olarak +25 artti!" << endl;
        hiz += 25;
        rakipDondu = false;
    }
};

// saldiriyi 2 katina cikariyor
class Dranzer : public BitBeast {
public:
    Dranzer() : BitBeast("Dranzer", "Ates", "Flame Saber") {}

    void ozelYetenekKullan(double& hiz, double& saldiriGucu,
                           double& savunma, bool& rakipDondu) override {
        cout << "[YETENEK] Dranzer alev aldi! Saldiri gucu 2 katina cikti!" << endl;
        saldiriGucu *= 2;
        rakipDondu = false;
    }
};

class Draciel : public BitBeast {
public:
    Draciel() : BitBeast("Draciel", "Toprak", "Fortress Shield") {}

    void ozelYetenekKullan(double& hiz, double& saldiriGucu,
                           double& savunma, bool& rakipDondu) override {
        cout << "[YETENEK] Draciel kalkani yukseltti! Savunma +50 artti!" << endl;
        savunma += 50;
        rakipDondu = false;
    }
};

// rakibi 1 tur donduruyor, cok ise yariyor
class Driger : public BitBeast {
public:
    Driger() : BitBeast("Driger", "Yildirim", "Vulcan Claw") {}

    void ozelYetenekKullan(double& hiz, double& saldiriGucu,
                           double& savunma, bool& rakipDondu) override {
        cout << "[YETENEK] Driger caydi! Rakip bir tur donduruldu!" << endl;
        rakipDondu = true;
    }
};

// canavar adina gore nesne donduruyor
inline BitBeast* bitBeastOlustur(const string& ad) {
    if (ad == "Dragoon") return new Dragoon();
    if (ad == "Dranzer") return new Dranzer();
    if (ad == "Draciel") return new Draciel();
    if (ad == "Driger")  return new Driger();
    return NULL;
}

#endif
