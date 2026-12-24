#ifndef BEYBLADESISTEMI_H
#define BEYBLADESISTEMI_H

#include <vector>
#include "Oyuncu.h"
#include "Admin.h"
#include "utils.h"
using namespace std;

// ana sinif - oyuncular, parcalar, canavar listesi burada
// menüler, savas ve dosya islemleri hep buradan yuruyor
class BeybladeSistemi {
private:
    vector<Oyuncu*> oyuncular;
    vector<string>  arParcalar;
    vector<string>  wdParcalar;
    vector<string>  bbParcalar;
    vector<string>  bitBeastListesi;
    Admin           admin;

    Oyuncu* oyuncuBul(const string& kAd) const;

    void parcalariYukle();
    void bitBeastlariYukle();
    void dosyalariYukle();
    void dosyalariKaydet();

public:
    BeybladeSistemi();
    ~BeybladeSistemi();

    void anaMenu();
    void oyuncuGiris();
    void yoneticiGiris();
    void yoneticiMenusu();
    void savasYap(Oyuncu* o);
    void modifiyeEt(Oyuncu* o);
};

#endif // BEYBLADESISTEMI_H
