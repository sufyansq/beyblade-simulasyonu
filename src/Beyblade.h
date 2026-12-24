#ifndef BEYBLADE_H
#define BEYBLADE_H

#include <iostream>
#include <string>
#include "BitBeast.h"
using namespace std;

// beyblade parcalari - kompozisyon ile kullaniliyor

struct AttackRing {
    string tipi;     // guclu / orta / zayif
    double temelGuc; // tipine gore 90, 40 veya 10
};

struct WeightDisk {
    string tipi;    // agir / orta / hafif
    double agirlik;
    double denge;
};

struct BladeBase {
    string malzeme; // plastik / metal / kaucuk
    double hiz;
    double savunma;
};

// ana beyblade sinifi
// AttackRing, WeightDisk, BladeBase icinde tutuyorum (kompozisyon)
// BitBeast pointer var, canavar atanmadiysa NULL kalıyor
class Beyblade {
private:
    string     sahibi;
    double     hp;
    AttackRing ar;
    WeightDisk wd;
    BladeBase  bb;
    BitBeast*  canavar;
    bool       yetenekKullandi; // savas boyunca 1 kez kullanilabilir

public:
    Beyblade(const string& sah, double can, const string& arTip,
             const string& wdTip, const string& bbMalz, const string& beastAd)
        : sahibi(sah), hp(can), canavar(NULL), yetenekKullandi(false)
    {
        setAR(arTip);
        setWD(wdTip);
        setBB(bbMalz);
        if (beastAd != "Yok")
            canavar = bitBeastOlustur(beastAd);
    }

    virtual ~Beyblade() { delete canavar; }

    void setAR(const string& tip) {
        ar.tipi = tip;
        if      (tip == "guclu") ar.temelGuc = 90;
        else if (tip == "orta")  ar.temelGuc = 40;
        else                     ar.temelGuc = 10;
    }

    void setWD(const string& tip) {
        wd.tipi = tip;
        if      (tip == "agir")  { wd.agirlik = 14; wd.denge = 10; }
        else if (tip == "orta")  { wd.agirlik = 10; wd.denge = 5;  }
        else                     { wd.agirlik = 6;  wd.denge = 2;  }
    }

    // odevdeki degerler bunlar, malzemeye gore atiyorum
    void setBB(const string& malz) {
        bb.malzeme = malz;
        if      (malz == "plastik") { bb.hiz = 80; bb.savunma = 20; }
        else if (malz == "metal")   { bb.hiz = 60; bb.savunma = 50; }
        else                        { bb.hiz = 40; bb.savunma = 35; } // kaucuk
    }

    // AR temel guc + (BB hiz * 0.20)
    double saldiriGucuHesapla() const {
        return ar.temelGuc + (bb.hiz * 0.20);
    }

    // net = saldiri - saldiri * (savunma/100)
    void hasarAl(double karsiSaldiri) {
        double net = karsiSaldiri - karsiSaldiri * (bb.savunma / 100.0);
        if (net < 0) net = 0;
        hp -= net;
    }

    // canavar yoksa ya da bu savasta zaten kullandiysa cikiyoruz
    virtual void ozelYetenekTetikle(bool& rakipDondu) {
        if (canavar == NULL) {
            cout << "Bu beyblade'de kutsal canavar yok." << endl;
            return;
        }
        if (yetenekKullandi) {
            cout << "Bu savasta zaten kullandin, bir daha kullanamazsin." << endl;
            return;
        }
        canavar->ozelYetenekKullan(bb.hiz, ar.temelGuc, bb.savunma, rakipDondu);
        yetenekKullandi = true;
    }

    double getHP() const { return hp; }
    void setHP(double h) { hp = h; }
    string getSahibi() const { return sahibi; }
    string getARTip()  const { return ar.tipi; }
    string getWDTip()  const { return wd.tipi; }
    string getBBMalzeme() const { return bb.malzeme; }
    void resetYetenek() { yetenekKullandi = false; }

    string getBeastAd() const {
        return (canavar != NULL) ? canavar->getAd() : "Yok";
    }
};

#endif
