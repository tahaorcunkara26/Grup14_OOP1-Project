/*
Grup: 14
Yazan: 152120241021 - Taha Orcun Kara
Tarih: Aralik 2026
*/
#ifndef UTILS_H
#define UTILS_H

#include <vector>
#include <cstddef>

// ID degerine gore nesne aramasi yapan sablon (template) fonksiyon
template <typename T>
T* findByID(const std::vector<T*>& items, int id) // Verilen listede ID'ye gore arama yapar ve bulunan nesneyi dondurur.
{
    for (std::size_t i = 0; i < items.size(); i++)
    {
        if (items[i]->getID() == id)
        {
            return items[i];
        }
    }
    return nullptr;
}

int readInt();
double readDouble();

#endif
