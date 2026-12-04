// ============================================================
// FITUR 4 : MANIFEST KURIR & RIWAYAT TRANSAKSI  (deklarasi)
// UAS Struktur Data - FastTrack Logistics (Versi A)
// Pembuat : Ezer Nicholas Purba (251401062)
// Isi fungsi ada di manifest.cpp
// ============================================================
#pragma once

#include <string>
#include "paket.h"

const int MAKS_MUATAN = 20;   // sama dengan jumlah paket soal
const int UKURAN_HASH = 11;   // ukuran tabel hash (bilangan prima kecil)

// ---------- Data satu transaksi pengiriman ----------
struct Transaksi {
    std::string idTransaksi;
    Paket muatan[MAKS_MUATAN];
    int jumlah;
    int totalBiaya;
};

// Node untuk chaining (linked list) pada Hash Table
struct NodeRiwayat {
    Transaksi data;
    NodeRiwayat* next;
};

// ---------- Hash Table riwayat (kunci = ID Transaksi) ----------
struct TabelRiwayat {
    NodeRiwayat* bucket[UKURAN_HASH];
    int banyak;

    TabelRiwayat();
    ~TabelRiwayat();

    // dilarang disalin agar tidak terjadi double delete
    TabelRiwayat(const TabelRiwayat&) = delete;
    TabelRiwayat& operator=(const TabelRiwayat&) = delete;
};

// ---------- Manifest kurir (array) ----------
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

// Submenu Fitur 4, dipanggil dari menu utama (pilihan 4):
//     menuManifest(data, JUMLAH_PAKET);
void menuManifest(Paket data[], int n);