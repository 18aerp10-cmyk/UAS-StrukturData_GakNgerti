// dipindahkan dari main.cpp agar bisa dipakai file .cpp lain
#pragma once

#include <string>

struct Paket {
    int id;
    std::string nama;
    std::string kategori;
    int biaya;
};

const int JUMLAH_PAKET = 20;
