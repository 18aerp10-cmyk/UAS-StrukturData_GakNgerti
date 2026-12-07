// ============================================================
// FITUR 4 : MANIFEST KURIR & RIWAYAT TRANSAKSI  (deklarasi)
// ============================================================
#pragma once

#include <string>
#include "paket.h"

const int MAKS_MUATAN = 20;   
const int UKURAN_HASH = 11;   

struct Transaksi {
    std::string idTransaksi;
    Paket muatan[MAKS_MUATAN];
    int jumlah;
    int totalBiaya;
};

struct NodeRiwayat {
    Transaksi data;
    NodeRiwayat* next;
};

struct TabelRiwayat {
    NodeRiwayat* bucket[UKURAN_HASH];
    int banyak;

    TabelRiwayat();
    ~TabelRiwayat();

    TabelRiwayat(const TabelRiwayat&) = delete;
    TabelRiwayat& operator=(const TabelRiwayat&) = delete;
};

struct Manifest {
    Paket muatan[MAKS_MUATAN];
    int jumlah;
    int counterTransaksi;   // untuk membuat TRX001, TRX002, ...

    Manifest();
};

// ---------- Fungsi Fitur 4 ----------
bool tambahKeManifest(Manifest& m, Paket data[], int n, int id);
bool hapusDariManifest(Manifest& m, int id);
void tampilManifest(const Manifest& m);
bool prosesPengiriman(Manifest& m, TabelRiwayat& riwayat);
void tampilDetailRiwayat(const TabelRiwayat& riwayat, const std::string& id);
void tampilSemuaRiwayat(const TabelRiwayat& riwayat);

void menuManifest(Paket data[], int n);
