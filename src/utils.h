#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
using namespace std;

// dosya isimleri ve admin sifresi
const string DOSYA_BEYBLADE  = "beyblades.txt";
const string DOSYA_BITBEAST  = "bitbeasts.txt";
const string DOSYA_OYUNCULAR = "oyuncular.txt";
const string DOSYA_PARTS     = "parts.txt";
const string ADMIN_SIFRE     = "1234";

// yanlis giris yapilinca cin bozuluyor, bunu cagirinca duzseliyor
inline void cinTemizle() {
    cin.clear();
    cin.ignore(10000, '\n');
}

// kullanicinin harf girmesi programi patlatiyordu, bunu yazinca hallettim
inline int guvenliIntOku() {
    int val;
    while (!(cin >> val)) {
        cinTemizle();
        cout << "Lutfen gecerli bir sayi girin: ";
    }
    return val;
}

// ROT47: sifre dosyada acik gorunmesin diye — ayni fonksiyon hem sifreler hem cozer
inline string sifrele(const string& s) {
    string r = s;
    for (size_t i = 0; i < r.size(); i++)
        if (r[i] >= '!' && r[i] <= '~')
            r[i] = (char)('!' + ((r[i] - '!' + 47) % 94));
    return r;
}

#endif
