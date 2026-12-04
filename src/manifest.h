// ============================================================
// FITUR 4 : MANIFEST KURIR & RIWAYAT TRANSAKSI
// UAS Struktur Data - FastTrack Logistics (Versi A)
// Pembuat : Ezer Nicholas Purba (251401062)
//
// SYARAT : di-include SETELAH "struct Paket" dan
//          "using namespace std;" pada main.cpp
//
// Isi modul :
//  - Manifest : array statis berisi paket yang dibawa kurir
//  - Riwayat  : Hash Table (chaining), kunci = ID Transaksi
//  - Cari paket by ID : loop biasa (linear search)
// ============================================================
#pragma once

#include <iostream>
#include <string>
#include <cctype>

const int MAKS_MUATAN = 20;   // sama dengan jumlah paket soal
const int UKURAN_HASH = 11;   // ukuran tabel hash (bilangan prima kecil)

// ---------- Data satu transaksi pengiriman ----------
struct Transaksi {
    string idTransaksi;
    Paket muatan[MAKS_MUATAN];
    int jumlah;
    int totalBiaya;
};

// Node untuk chaining (linked list) pada Hash Table
struct NodeRiwayat {
    Transaksi data;
    NodeRiwayat* next;
};

// ---------- Hash Table riwayat ----------
struct TabelRiwayat {
    NodeRiwayat* bucket[UKURAN_HASH];
    int banyak;

    TabelRiwayat() {
        banyak = 0;
        for (int i = 0; i < UKURAN_HASH; i++) bucket[i] = nullptr;
    }

    // bebaskan semua node saat program selesai
    ~TabelRiwayat() {
        for (int i = 0; i < UKURAN_HASH; i++) {
            NodeRiwayat* p = bucket[i];
            while (p != nullptr) {
                NodeRiwayat* hapus = p;
                p = p->next;
                delete hapus;
            }
        }
    }

    // dilarang disalin agar tidak terjadi double delete
    TabelRiwayat(const TabelRiwayat&) = delete;
    TabelRiwayat& operator=(const TabelRiwayat&) = delete;
};

// Fungsi hash : polinomial sederhana lalu di-mod ukuran tabel
int hashId(const string& kunci) {
    unsigned long h = 0;
    for (size_t i = 0; i < kunci.size(); i++) {
        h = h * 31 + (unsigned char)kunci[i];
    }
    return (int)(h % UKURAN_HASH);
}

// simpan transaksi : sisipkan di awal chain pada bucket hasil hash
void simpanRiwayat(TabelRiwayat& tabel, const Transaksi& t) {
    int idx = hashId(t.idTransaksi);
    NodeRiwayat* baru = new NodeRiwayat{t, tabel.bucket[idx]};
    tabel.bucket[idx] = baru;
    tabel.banyak++;
}

// cari transaksi dari ID ; nullptr jika tidak ada
const Transaksi* cariRiwayat(const TabelRiwayat& tabel, const string& id) {
    int idx = hashId(id);
    for (NodeRiwayat* p = tabel.bucket[idx]; p != nullptr; p = p->next) {
        if (p->data.idTransaksi == id) return &p->data;
    }
    return nullptr;
}

// ---------- Manifest kurir (array) ----------
struct Manifest {
    Paket muatan[MAKS_MUATAN];
    int jumlah;
    int counterTransaksi;   // untuk membuat TRX001, TRX002, ...

    Manifest() {
        jumlah = 0;
        counterTransaksi = 0;
    }
};

// cari paket di data bersama berdasarkan ID dengan loop biasa
// mengembalikan indeks, atau -1 jika tidak ditemukan
int cariPaketById(Paket data[], int n, int id) {
    for (int i = 0; i < n; i++) {
        if (data[i].id == id) return i;
    }
    return -1;
}

// cek apakah paket sudah ada di muatan ; kembalikan indeks atau -1
int cariDiMuatan(const Manifest& m, int id) {
    for (int i = 0; i < m.jumlah; i++) {
        if (m.muatan[i].id == id) return i;
    }
    return -1;
}

void cetakPaket(const Paket& p) {
    cout << p.id << " | " << p.nama << " | "
         << p.kategori << " | Rp " << p.biaya << endl;
}

// tambah paket ke manifest
bool tambahKeManifest(Manifest& m, Paket data[], int n, int id) {
    int idx = cariPaketById(data, n, id);
    if (idx == -1) {
        cout << "[GAGAL] Paket dengan ID " << id << " tidak ditemukan." << endl;
        return false;
    }
    if (cariDiMuatan(m, id) != -1) {
        cout << "[GAGAL] Paket ID " << id << " sudah ada di manifest." << endl;
        return false;
    }
    if (m.jumlah >= MAKS_MUATAN) {
        cout << "[GAGAL] Manifest penuh (maks " << MAKS_MUATAN << " paket)." << endl;
        return false;
    }
    m.muatan[m.jumlah] = data[idx];
    m.jumlah++;
    cout << "[OK] Paket " << data[idx].id << " (" << data[idx].nama
         << ") ditambahkan ke manifest." << endl;
    return true;
}

// hapus paket dari manifest
bool hapusDariManifest(Manifest& m, int id) {
    if (m.jumlah == 0) {
        cout << "[GAGAL] Manifest masih kosong." << endl;
        return false;
    }
    int idx = cariDiMuatan(m, id);
    if (idx == -1) {
        cout << "[GAGAL] Paket ID " << id << " tidak ada di manifest." << endl;
        return false;
    }
    // geser elemen setelahnya ke kiri agar array tetap rapat
    for (int i = idx; i < m.jumlah - 1; i++) {
        m.muatan[i] = m.muatan[i + 1];
    }
    m.jumlah--;
    cout << "[OK] Paket ID " << id << " dihapus dari manifest." << endl;
    return true;
}

// tampilkan isi manifest
void tampilManifest(const Manifest& m) {
    cout << "\n=== Manifest Kurir (" << m.jumlah << "/" << MAKS_MUATAN << ") ===" << endl;
    if (m.jumlah == 0) {
        cout << "Manifest kosong." << endl;
        return;
    }
    cout << "ID | Nama Barang | Kategori | Biaya Dasar" << endl;
    cout << "----------------------------------------" << endl;
    int total = 0;
    for (int i = 0; i < m.jumlah; i++) {
        cetakPaket(m.muatan[i]);
        total += m.muatan[i].biaya;
    }
    cout << "----------------------------------------" << endl;
    cout << "Total biaya muatan : Rp " << total << endl;
}

// buat ID transaksi berformat TRX001, TRX002, ...
string buatIdTransaksi(int nomor) {
    string angka = to_string(nomor);
    while (angka.size() < 3) angka = "0" + angka;
    return "TRX" + angka;
}

// proses pengiriman : buat ID transaksi, pindahkan muatan ke riwayat,
// lalu kosongkan manifest
bool prosesPengiriman(Manifest& m, TabelRiwayat& riwayat) {
    if (m.jumlah == 0) {
        cout << "[GAGAL] Manifest kosong, tidak ada yang bisa diproses." << endl;
        return false;
    }
    Transaksi t;
    m.counterTransaksi++;
    t.idTransaksi = buatIdTransaksi(m.counterTransaksi);
    t.jumlah = m.jumlah;
    t.totalBiaya = 0;
    for (int i = 0; i < m.jumlah; i++) {
        t.muatan[i] = m.muatan[i];
        t.totalBiaya += m.muatan[i].biaya;
    }
    simpanRiwayat(riwayat, t);
    m.jumlah = 0;   // kosongkan manifest
    cout << "[OK] Pengiriman diproses. ID Transaksi : " << t.idTransaksi
         << " | " << t.jumlah << " paket | Total Rp " << t.totalBiaya << endl;
    return true;
}

// tampilkan detail satu transaksi
void tampilDetailRiwayat(const TabelRiwayat& riwayat, const string& id) {
    const Transaksi* t = cariRiwayat(riwayat, id);
    if (t == nullptr) {
        cout << "[GAGAL] ID Transaksi \"" << id << "\" tidak ditemukan." << endl;
        return;
    }
    cout << "\n=== Detail Transaksi " << t->idTransaksi << " ===" << endl;
    cout << "ID | Nama Barang | Kategori | Biaya Dasar" << endl;
    cout << "----------------------------------------" << endl;
    for (int i = 0; i < t->jumlah; i++) {
        cetakPaket(t->muatan[i]);
    }
    cout << "----------------------------------------" << endl;
    cout << "Jumlah paket : " << t->jumlah
         << " | Total biaya : Rp " << t->totalBiaya << endl;
}

// tampilkan ringkasan semua transaksi (urut per bucket)
void tampilSemuaRiwayat(const TabelRiwayat& riwayat) {
    if (riwayat.banyak == 0) {
        cout << "\nBelum ada riwayat transaksi." << endl;
        return;
    }
    cout << "\n=== Ringkasan Semua Riwayat ===" << endl;
    cout << "ID Transaksi | Jumlah Paket | Total Biaya" << endl;
    cout << "----------------------------------------" << endl;
    for (int i = 0; i < UKURAN_HASH; i++) {
        for (NodeRiwayat* p = riwayat.bucket[i]; p != nullptr; p = p->next) {
            cout << p->data.idTransaksi << " | " << p->data.jumlah
                 << " | Rp " << p->data.totalBiaya << endl;
        }
    }
}

// baca angka dari keyboard ; -1 jika bukan angka, 0 jika input habis
int bacaAngka() {
    int angka;
    cin >> angka;
    if (cin.eof()) return 0;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return -1;
    }
    return angka;
}

// ---------- Submenu Fitur 4 ----------
// Dipanggil dari menu utama (pilihan 4) :
//     menuManifest(data, JUMLAH_PAKET);
void menuManifest(Paket data[], int n) {
    // static : isi manifest & riwayat tetap ada saat kembali ke menu utama
    static Manifest manifest;
    static TabelRiwayat riwayat;

    int pilihan;
    do {
        cout << "\n--- Daftar Muatan Kurir & Riwayat ---" << endl;
        cout << "1. Tambah paket ke manifest" << endl;
        cout << "2. Hapus paket dari manifest" << endl;
        cout << "3. Lihat manifest" << endl;
        cout << "4. Proses pengiriman" << endl;
        cout << "5. Lihat riwayat per ID Transaksi" << endl;
        cout << "6. Lihat ringkasan semua riwayat" << endl;
        cout << "0. Kembali ke menu utama" << endl;
        cout << "Pilih : ";
        pilihan = bacaAngka();

        switch (pilihan) {
            case 1: {
                cout << "Masukkan ID paket : ";
                int id = bacaAngka();
                if (id == -1) cout << "ID harus berupa angka." << endl;
                else tambahKeManifest(manifest, data, n, id);
                break;
            }
            case 2: {
                cout << "Masukkan ID paket yang dihapus : ";
                int id = bacaAngka();
                if (id == -1) cout << "ID harus berupa angka." << endl;
                else hapusDariManifest(manifest, id);
                break;
            }
            case 3:
                tampilManifest(manifest);
                break;
            case 4:
                prosesPengiriman(manifest, riwayat);
                break;
            case 5: {
                cout << "Masukkan ID Transaksi (contoh TRX001) : ";
                string id;
                cin >> id;
                // ubah ke huruf besar agar "trx001" juga diterima
                for (size_t i = 0; i < id.size(); i++) {
                    id[i] = (char)toupper((unsigned char)id[i]);
                }
                tampilDetailRiwayat(riwayat, id);
                break;
            }
            case 6:
                tampilSemuaRiwayat(riwayat);
                break;
            case 0:
                break;
            default:
                cout << "\nPilihan tidak valid, coba lagi." << endl;
        }
    } while (pilihan != 0);
}
