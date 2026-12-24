/**********************************************************
 * Adi Soyadi: SUFIAN SAMIH ABEDALQADER ALQATAWNA
 * Ogrenci No: 230710077
 **********************************************************/

#include <fstream>
#include <sstream>
#include <iostream>
#include <ctime>
#include <cstdlib>
#include "BeybladeSistemi.h"
using namespace std;

// parts.txt'e ekleme yapan yardimci, ayni isi iki yerde yazmamak icin cikardim
static void parcaEkle(const string& tip, const string& dosya) {
    string deger;
    cout << "Parca adi: "; cin >> deger;
    ofstream pf(dosya.c_str(), ios::app);
    if (pf.is_open()) { pf << tip << " " << deger << "\n"; cout << "[+] Eklendi." << endl; }
    else cout << "Dosya acilamadi." << endl;
}

// silmek icin satirlari okuyup eslesmeyeni yeniden yaziyorum
static void parcaSil(const string& tip, const string& dosya) {
    string deger;
    cout << "Parca adi: "; cin >> deger;

    ifstream giris(dosya.c_str());
    if (!giris.is_open()) { cout << "Dosya acilamadi." << endl; return; }

    vector<string> satirlar;
    string sTip, sDeger;
    bool bulundu = false;
    while (giris >> sTip >> sDeger) {
        if (!bulundu && sTip == tip && sDeger == deger)
            bulundu = true;
        else
            satirlar.push_back(sTip + " " + sDeger);
    }
    giris.close();

    if (!bulundu) {
        cout << "Parca bulunamadi." << endl;
    } else {
        ofstream cikis(dosya.c_str());
        for (size_t i = 0; i < satirlar.size(); i++)
            cikis << satirlar[i] << "\n";
        cout << "[+] Silindi." << endl;
    }
}

// ----------------------------------------------------------------

BeybladeSistemi::BeybladeSistemi()
    : admin("admin", "Yonetici", ADMIN_SIFRE)
{
    srand((unsigned)time(0));
    dosyalariYukle();
}

BeybladeSistemi::~BeybladeSistemi() {
    dosyalariKaydet();
    for (size_t i = 0; i < oyuncular.size(); i++)
        delete oyuncular[i];
}

// listeyi dolas, esleseni don, yoksa NULL
Oyuncu* BeybladeSistemi::oyuncuBul(const string& kAd) const {
    for (size_t i = 0; i < oyuncular.size(); i++)
        if (oyuncular[i]->getKullaniciAdi() == kAd)
            return oyuncular[i];
    return NULL;
}

void BeybladeSistemi::parcalariYukle() {
    arParcalar.clear();
    wdParcalar.clear();
    bbParcalar.clear();

    ifstream dosya(DOSYA_PARTS.c_str());
    if (!dosya.is_open()) { cout << "parts.txt acilamadi!" << endl; return; }

    string tip, deger;
    while (dosya >> tip >> deger) {
        if      (tip == "AR") arParcalar.push_back(deger);
        else if (tip == "WD") wdParcalar.push_back(deger);
        else if (tip == "BB") bbParcalar.push_back(deger);
    }
    dosya.close();
}

// her satir bir canavar adi
void BeybladeSistemi::bitBeastlariYukle() {
    bitBeastListesi.clear();

    ifstream dosya(DOSYA_BITBEAST.c_str());
    if (!dosya.is_open()) { cout << "bitbeasts.txt acilamadi!" << endl; return; }

    string satir;
    while (getline(dosya, satir)) {
        istringstream iss(satir);
        string ad;
        if (iss >> ad)
            bitBeastListesi.push_back(ad);
    }
    dosya.close();
}

void BeybladeSistemi::dosyalariYukle() {
    parcalariYukle();
    bitBeastlariYukle();

    ifstream oDosya(DOSYA_OYUNCULAR.c_str());
    if (oDosya.is_open()) {
        string kAd, isim, sifre;
        int bakiye;
        // not: sifre duz metin olarak tutuluyor, ilerisi icin sifrele() hazir
        while (oDosya >> kAd >> isim >> sifre >> bakiye)
            oyuncular.push_back(new Oyuncu(kAd, isim, sifre, bakiye));
        oDosya.close();
    }

    // hocanin eski formati 5 token (WD yok), yenisi 6 token
    ifstream bDosya(DOSYA_BEYBLADE.c_str());
    if (bDosya.is_open()) {
        string satir;
        while (getline(bDosya, satir)) {
            istringstream iss(satir);
            vector<string> tok;
            string t;
            while (iss >> t) tok.push_back(t);

            if (tok.size() < 5) continue;

            string sahip = tok[0];
            double hp    = atof(tok[1].c_str());
            string arTip = tok[2];
            string wdTip, bbMalz, canavarAd;

            if (tok.size() >= 6) {
                wdTip     = tok[3];
                bbMalz    = tok[4];
                canavarAd = tok[5];
            } else {
                wdTip     = "orta";
                bbMalz    = tok[3];
                canavarAd = tok[4];
            }

            Oyuncu* o = oyuncuBul(sahip);
            if (o != NULL) {
                delete o->getBeyblade();
                o->setBeyblade(new Beyblade(sahip, hp, arTip, wdTip, bbMalz, canavarAd));
            }
        }
        bDosya.close();
    }

    for (size_t i = 0; i < oyuncular.size(); i++) {
        if (oyuncular[i]->getBeyblade() == NULL)
            oyuncular[i]->setBeyblade(new Beyblade(
                oyuncular[i]->getKullaniciAdi(), 100, "orta", "orta", "plastik", "Yok"));
    }
}

void BeybladeSistemi::dosyalariKaydet() {
    ofstream oDosya(DOSYA_OYUNCULAR.c_str());
    for (size_t i = 0; i < oyuncular.size(); i++)
        oDosya << oyuncular[i]->getKullaniciAdi() << " "
               << oyuncular[i]->getIsim() << " "
               << oyuncular[i]->getSifre() << " "
               << oyuncular[i]->getBakiye() << "\n";

    ofstream bDosya(DOSYA_BEYBLADE.c_str());
    for (size_t i = 0; i < oyuncular.size(); i++) {
        Beyblade* b = oyuncular[i]->getBeyblade();
        if (b != NULL) {
            bDosya << b->getSahibi() << " "
                   << b->getHP()    << " "
                   << b->getARTip() << " "
                   << b->getWDTip() << " "
                   << b->getBBMalzeme() << " "
                   << b->getBeastAd() << "\n";
        }
    }
}

// %25 ihtimalle bot cikiyor
void BeybladeSistemi::savasYap(Oyuncu* o) {
    if (rand() % 100 >= 50) {
        cout << "\n[!] Arenada dolastin ama karsina rakip cikmadi." << endl;
        return;
    }

    cout << "\n!!! VAHSI BIR RAKIP BELIRDI: YapayZeka_Bot !!!" << endl;

    Beyblade bot("Bot", 100, "orta", "orta", "metal", "Yok");
    o->getBeyblade()->resetYetenek();
    o->getBeyblade()->setHP(100);

    bool rakipDondu = false;

    while (o->getBeyblade()->getHP() > 0 && bot.getHP() > 0) {
        cout << "\n--- HP: " << o->getKullaniciAdi()
             << "[" << o->getBeyblade()->getHP() << "]"
             << " vs Bot[" << bot.getHP() << "] ---" << endl;
        cout << "1. Saldir\n2. Kutsal Canavar Cagir\n3. Kac (-10 Para)\nSecim: ";
        int sec = guvenliIntOku();

        if (sec == 1) {
            double guc    = o->getBeyblade()->saldiriGucuHesapla();
            double eskiHP = bot.getHP();
            bot.hasarAl(guc);
            cout << ">> Rakibe " << (eskiHP - bot.getHP()) << " hasar verdin!" << endl;

        } else if (sec == 2) {
            o->getBeyblade()->ozelYetenekTetikle(rakipDondu);

        } else if (sec == 3) {
            o->azBakiye(10);
            cout << "Kactin. Bakiye: " << o->getBakiye() << endl;
            return;

        } else {
            cout << "Gecersiz secim." << endl;
            continue;
        }

        if (bot.getHP() > 0) {
            if (rakipDondu) {
                cout << "Rakip bu tur hareket edemiyor!" << endl;
                rakipDondu = false;
            } else {
                double botGuc = bot.saldiriGucuHesapla();
                double eskiHP = o->getBeyblade()->getHP();
                o->getBeyblade()->hasarAl(botGuc);
                cout << "<< Rakip sana " << (eskiHP - o->getBeyblade()->getHP()) << " hasar verdi!" << endl;
            }
        }
    }

    if (o->getBeyblade()->getHP() > 0) {
        cout << "\nTEBRIKLER! KAZANDINIZ! (+25 Para)" << endl;
        o->ekBakiye(25);
    } else {
        cout << "\nKAYBETTIN..." << endl;
    }
}

// 25 para karsiliginda AR veya BB degistirilebilir
void BeybladeSistemi::modifiyeEt(Oyuncu* o) {
    if (o->getBakiye() < 25) {
        cout << "Bakiyen yetersiz. 25 Para gerekiyor." << endl;
        return;
    }

    cout << "\nBeyblade Ozellikleriniz:" << endl;
    cout << "Saldiri Halkasi: " << o->getBeyblade()->getARTip()     << endl;
    cout << "Govde: "           << o->getBeyblade()->getBBMalzeme() << endl;

    cout << "\n1. Attack Ring Degistir\n2. Blade Base Degistir\nSecim: ";
    int sec = guvenliIntOku();

    vector<string>* liste = NULL;
    string etiket;

    parcalariYukle();

    if      (sec == 1) { liste = &arParcalar; etiket = "AR"; }
    else if (sec == 2) { liste = &bbParcalar; etiket = "BB"; }
    else { cout << "Gecersiz secim." << endl; return; }

    if (liste->empty()) {
        cout << etiket << " icin parca bulunamadi." << endl;
        return;
    }

    cout << "Mevcut parcalar: ";
    for (size_t i = 0; i < liste->size(); i++) {
        cout << (*liste)[i];
        if (i + 1 < liste->size()) cout << ", ";
    }
    cout << "\nSecimleriniz: ";
    string yeni; cin >> yeni;

    bool gecerli = false;
    for (size_t i = 0; i < liste->size(); i++)
        if ((*liste)[i] == yeni) { gecerli = true; break; }

    if (!gecerli) {
        cout << "Listede olmayan bir parca girilemez." << endl;
        return;
    }

    if (sec == 1) o->getBeyblade()->setAR(yeni);
    else          o->getBeyblade()->setBB(yeni);

    o->azBakiye(25);
    cout << "[+] Modifiye basarili. Kalan bakiye: " << o->getBakiye() << endl;
}

void BeybladeSistemi::yoneticiMenusu() {
    while (true) {
        cout << "\n--- YONETICI MENUSU ---" << endl;
        cout << "1. Oyuncu Ayarlari\n"
             << "2. Envanter Ayarlari\n"
             << "3. Cikis\nSecim: ";
        int sec = guvenliIntOku();

        // ---- 1. OYUNCU AYARLARI ----
        if (sec == 1) {
            while (true) {
                cout << "\n-- Oyuncu Ayarlari --" << endl;
                cout << "1. Oyunculari Listele\n"
                     << "2. Yeni Oyuncu Ekle\n"
                     << "3. Oyuncu Sil\n"
                     << "4. Oyuncu Duzenle\n"
                     << "5. Geri\nSecim: ";
                int oSec = guvenliIntOku();

                if (oSec == 1) {
                    if (oyuncular.empty()) { cout << "Hic oyuncu yok." << endl; continue; }
                    // polimorfik cagri - Kullanici* uzerinden bilgiGoster() cagriliyor
                    for (size_t i = 0; i < oyuncular.size(); i++) {
                        Kullanici* k = oyuncular[i];
                        k->bilgiGoster();
                    }

                } else if (oSec == 2) {
                    string kAd, isim, sifre;
                    cout << "Kullanici Adi: "; cin >> kAd;
                    if (oyuncuBul(kAd)) { cout << "Bu kullanici adi zaten var." << endl; continue; }
                    cout << "Isim (Bosluksuz): "; cin >> isim;
                    cout << "Parola: "; cin >> sifre;
                    Oyuncu* yeni = new Oyuncu(kAd, isim, sifre, 50);
                    yeni->setBeyblade(new Beyblade(kAd, 100, "orta", "orta", "plastik", "Yok"));
                    oyuncular.push_back(yeni);
                    cout << "[+] Oyuncu eklendi." << endl;

                } else if (oSec == 3) {
                    string kAd;
                    cout << "Kullanici Adi: "; cin >> kAd;
                    bool bulundu = false;
                    for (size_t i = 0; i < oyuncular.size(); i++) {
                        if (oyuncular[i]->getKullaniciAdi() == kAd) {
                            delete oyuncular[i];
                            oyuncular.erase(oyuncular.begin() + i);
                            cout << "[+] Oyuncu silindi." << endl;
                            bulundu = true;
                            break;
                        }
                    }
                    if (!bulundu) cout << "Bulunamadi." << endl;

                } else if (oSec == 4) {
                    string kAd;
                    cout << "Kullanici Adi: "; cin >> kAd;
                    Oyuncu* o = oyuncuBul(kAd);
                    if (!o) { cout << "Oyuncu bulunamadi." << endl; continue; }

                    cout << "1. Isim  2. Sifre  3. Bakiye\nSecim: ";
                    int alt = guvenliIntOku();
                    if (alt == 1) {
                        string yeniIsim; cout << "Yeni isim: "; cin >> yeniIsim;
                        o->setIsim(yeniIsim);
                        cout << "[+] Guncellendi." << endl;
                    } else if (alt == 2) {
                        string yeniSifre; cout << "Yeni sifre: "; cin >> yeniSifre;
                        o->setSifre(yeniSifre);
                        cout << "[+] Guncellendi." << endl;
                    } else if (alt == 3) {
                        cout << "Yeni bakiye: ";
                        o->setBakiye(guvenliIntOku());
                        cout << "[+] Guncellendi." << endl;
                    } else {
                        cout << "Gecersiz secim." << endl;
                    }

                } else if (oSec == 5) {
                    break;
                } else {
                    cout << "Gecersiz secim." << endl;
                }
            }

        // ---- 2. ENVANTER AYARLARI ----
        } else if (sec == 2) {
            while (true) {
                cout << "\n-- Envanter Ayarlari --" << endl;
                cout << "1. Agirlik Diski (WD)\n"
                     << "2. Saldiri Halkasi (AR)\n"
                     << "3. Govde (BB)\n"
                     << "4. Kutsal Canavar\n"
                     << "5. Geri\nSecim: ";
                int eSec = guvenliIntOku();

                if (eSec == 5) break;

                // WD / AR / BB alt menusu
                if (eSec >= 1 && eSec <= 3) {
                    string tip;
                    vector<string>* liste = NULL;
                    if      (eSec == 1) { tip = "WD"; liste = &wdParcalar; }
                    else if (eSec == 2) { tip = "AR"; liste = &arParcalar; }
                    else                { tip = "BB"; liste = &bbParcalar; }

                    while (true) {
                        cout << "\n- " << tip << " -" << endl;
                        cout << "1. Ekle\n2. Sil\n3. Listele\n4. Geri\nSecim: ";
                        int pSec = guvenliIntOku();

                        if (pSec == 1) {
                            parcaEkle(tip, DOSYA_PARTS);
                            parcalariYukle();
                        } else if (pSec == 2) {
                            parcaSil(tip, DOSYA_PARTS);
                            parcalariYukle();
                        } else if (pSec == 3) {
                            parcalariYukle();
                            if (liste->empty()) { cout << "Kayit bulunamadi." << endl; continue; }
                            for (size_t i = 0; i < liste->size(); i++)
                                cout << "  " << (i+1) << ". " << (*liste)[i] << endl;
                        } else if (pSec == 4) {
                            break;
                        } else {
                            cout << "Gecersiz secim." << endl;
                        }
                    }

                // Kutsal Canavar alt menusu
                } else if (eSec == 4) {
                    while (true) {
                        cout << "\n- Kutsal Canavar -" << endl;
                        cout << "1. Ekle\n2. Sil\n3. Listele\n4. Geri\nSecim: ";
                        int cSec = guvenliIntOku();

                        if (cSec == 1) {
                            string ad;
                            cout << "Canavar adi: "; cin >> ad;
                            ofstream cf(DOSYA_BITBEAST.c_str(), ios::app);
                            if (cf.is_open()) { cf << ad << "\n"; cout << "[+] Eklendi." << endl; }
                            else cout << "Dosya acilamadi." << endl;
                            bitBeastlariYukle();

                        } else if (cSec == 2) {
                            string ad;
                            cout << "Canavar adi: "; cin >> ad;
                            ifstream gir(DOSYA_BITBEAST.c_str());
                            if (!gir.is_open()) { cout << "Dosya acilamadi." << endl; continue; }
                            vector<string> satirlar;
                            string satir;
                            bool bulundu = false;
                            while (getline(gir, satir)) {
                                if (!bulundu && satir == ad) bulundu = true;
                                else if (!satir.empty())     satirlar.push_back(satir);
                            }
                            gir.close();
                            if (!bulundu) {
                                cout << "Canavar bulunamadi." << endl;
                            } else {
                                ofstream cik(DOSYA_BITBEAST.c_str());
                                for (size_t i = 0; i < satirlar.size(); i++)
                                    cik << satirlar[i] << "\n";
                                cout << "[+] Silindi." << endl;
                            }
                            bitBeastlariYukle();

                        } else if (cSec == 3) {
                            bitBeastlariYukle();
                            if (bitBeastListesi.empty()) { cout << "Canavar bulunamadi." << endl; continue; }
                            for (size_t i = 0; i < bitBeastListesi.size(); i++)
                                cout << "  " << (i+1) << ". " << bitBeastListesi[i] << endl;

                        } else if (cSec == 4) {
                            break;
                        } else {
                            cout << "Gecersiz secim." << endl;
                        }
                    }

                } else {
                    cout << "Gecersiz secim." << endl;
                }
            }

        // ---- 3. CIKIS ----
        } else if (sec == 3) {
            cout << "Cikis yapiliyor, degisiklikler kaydedilecek..." << endl;
            break;
        } else {
            cout << "Gecersiz secim." << endl;
        }
    }
}

void BeybladeSistemi::oyuncuGiris() {
    string kAd, sifre;
    cout << "Kullanici Adi: "; cin >> kAd;
    cout << "Sifre: ";         cin >> sifre;

    Oyuncu* o = oyuncuBul(kAd);
    if (!o || o->getSifre() != sifre) {
        cout << "Kullanici adi veya sifre yanlis." << endl;
        return;
    }

    while (true) {
        cout << "\n--- OYUNCU: " << o->getIsim()
             << " | Bakiye: "   << o->getBakiye() << " ---" << endl;
        cout << "1. Savas Yap\n2. Beyblade Modifiye Et (25 Para)\n3. Cikis\nSecim: ";
        int s = guvenliIntOku();

        if      (s == 1) savasYap(o);
        else if (s == 2) modifiyeEt(o);
        else if (s == 3) break;
        else cout << "Gecersiz secim." << endl;
    }
}

void BeybladeSistemi::yoneticiGiris() {
    string s;
    cout << "Admin Sifresi (varsayilan : 1234): "; cin >> s;
    if (s != admin.getSifre()) {
        cout << "Yanlis sifre." << endl;
        return;
    }
    yoneticiMenusu();
}

void BeybladeSistemi::anaMenu() {
    while (true) {
        cout << "\n--- BEYBLADE SIMULASYONU ---" << endl;
        cout << "1. Oyuncu Girisi\n2. Yonetici Girisi\n3. Cikis\nSecim: ";
        int s = guvenliIntOku();

        if      (s == 1) oyuncuGiris();
        else if (s == 2) yoneticiGiris();
        else if (s == 3) { cout << "Gorusuruz!" << endl; break; }
        else cout << "Gecersiz secim." << endl;
    }
}
