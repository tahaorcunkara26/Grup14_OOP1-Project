// Efe Can Fil - 152120241022 | Grup 14 | 26.12.2026
#ifndef ASSESSMENT_H
#define ASSESSMENT_H
#include <string>

class Assessment 
{
private:
    std::string name;
    double weight;

public:
    Assessment(const std::string& name, double weight); // Degerlendirmeyi adi ve yuzde agirligi ile olusturur.
    virtual ~Assessment(); // Soyut sinif icin sanal yikici fonksiyondur.

    std::string getName() const; // Degerlendirmenin adini dondurur.
    double getWeight() const; // Degerlendirmenin ortalamadaki agirligini dondurur.
    void validateScore(double score) const; // Girilen notun gecerli aralikta olup olmadigini denetler.

    virtual double getMaxScore() const = 0; // Bu degerlendirmeden alinabilecek en yuksek notu dondurur.
    virtual double contribution(double score) const = 0; // Verilen notun ders ortalamasina katkisini hesaplar.
    virtual bool isPassing(double score) const; // Notun alt sinir kosulunu saglayip saglamadigini kontrol eder.
};

#endif

