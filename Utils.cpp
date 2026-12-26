/*
Grup: 14
Yazan: 152120241021 - Taha Orcun Kara
Tarih: Aralik 2026
*/
#include "Utils.h"
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

// Kullanicidan guvenli bir sekilde tam sayi okuyan yardimci fonksiyon
int readInt() 
{ // Konsoldan tam sayi okur, hatali giriste istisna firlatir.
    int value;
    if (!(cin >> value)) 
    {
        if (cin.eof()) 
        {
            throw runtime_error("End of input reached.");
        }
        cin.clear();
        cin.ignore(10000, '\n');
        throw invalid_argument("Invalid numeric input.");
    }
    return value;
}

// Kullanicidan guvenli bir sekilde ondalikli sayi okuyan yardimci fonksiyon
double readDouble() 
{ // Konsoldan ondalikli sayi okur, hatali giriste istisna firlatir.
    double value;
    if (!(cin >> value)) {
        if (cin.eof()) {
            throw runtime_error("End of input reached.");
        }
        cin.clear();
        cin.ignore(10000, '\n');
        throw invalid_argument("Invalid numeric input.");
    }
    return value;
}



