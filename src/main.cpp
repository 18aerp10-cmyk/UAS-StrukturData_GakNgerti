#include <iostream>
#include <string>
#include "graf.h"
using namespace std;

struct Paket {
    int id;
    string nama;
    string kategori;
    int biaya;
};
struct SisiMST {
    int asal;
    int tujuan;
    int bobot;
};

const int JUMLAH_TITIK_MST = 10;
const int JUMLAH_SISI = 17;

SisiMST sisiGraf[JUMLAH_SISI] = {
    {0, 1, 4},
    {0, 2, 6},
    {0, 3, 5},
    {1, 4, 7},
    {1, 5, 3},
    {2, 3, 2},
    {2, 6, 8},
    {3, 5, 6},
    {3, 6, 4},
    {4, 7, 5},
    {4, 8, 9},
    {4, 9, 9},
    {5, 7, 4},
    {5, 9, 10},
    {6, 9, 3},
    {7, 8, 2},
    {8, 9, 6}
};

int cariAkar(int parent[], int titik) {
    if (parent[titik] != titik) {
        parent[titik] = cariAkar(parent, parent[titik]);
    }

    return parent[titik];
}

bool gabungKomponen(int parent[], int a, int b) {
    int akarA = cariAkar(parent, a);
    int akarB = cariAkar(parent, b);

    if (akarA == akarB) {
        return false;
    }

    parent[akarB] = akarA;
    return true;
}

void urutkanSisi(SisiMST sisi[], int jumlah) {
    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - i - 1; j++) {
            if (sisi[j].bobot > sisi[j + 1].bobot) {
                SisiMST sementara = sisi[j];
                sisi[j] = sisi[j + 1];
                sisi[j + 1] = sementara;
            }
        }
    }
}

void menuMST() {
    SisiMST salinan[JUMLAH_SISI];

    for (int i = 0; i < JUMLAH_SISI; i++) {
        salinan[i] = sisiGraf[i];
    }

    urutkanSisi(salinan, JUMLAH_SISI);

    int parent[JUMLAH_TITIK_MST];

    for (int i = 0; i < JUMLAH_TITIK_MST; i++) {
        parent[i] = i;
    }

    int jumlahTerpilih = 0;
    int totalJarak = 0;

    cout << "\n=== MINIMUM SPANNING TREE (KRUSKAL) ===" << endl;
    cout << "Jalur yang dipilih:\n";

    for (int i = 0; i < JUMLAH_SISI; i++) {
        if (gabungKomponen(parent, salinan[i].asal, salinan[i].tujuan)) {
            cout << salinan[i].asal << " - "
                 << salinan[i].tujuan << " : "
                 << salinan[i].bobot << " km" << endl;

            totalJarak += salinan[i].bobot;
            jumlahTerpilih++;
        }

        if (jumlahTerpilih == JUMLAH_TITIK_MST - 1) {
            break;
        }
    }

    cout << "--------------------------" << endl;
    cout << "Total jarak MST: " << totalJarak << " km" << endl;
}

const int JUMLAH_PAKET = 20;

// tampilkan seluruh data paket
void tampilData(Paket data[], int n) {
    cout << "ID | Nama Barang | Kategori | Biaya Dasar" << endl;
    cout << "----------------------------------------" << endl;
    for (int i = 0; i < n; i++) {
        cout << data[i].id << " | " << data[i].nama << " | "
             << data[i].kategori << " | Rp " << data[i].biaya << endl;
    }
}

// salin isi array asal ke array tujuan
void salinData(Paket asal[], Paket tujuan[], int n) {
    for (int i = 0; i < n; i++) {
        tujuan[i] = asal[i];
    }
}

// baca pilihan menu; kalau yang diketik bukan angka, kembalikan -1
int bacaPilihan() {
    int pilihan;
    cin >> pilihan;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return -1;
    }
    return pilihan;
}

// ===== FITUR 1 : SORTING =====

// urutkan berdasarkan kategori (A-Z) dengan insertion sort
void urutKategori(Paket data[], int n) {
    for (int i = 1; i < n; i++) {
        Paket key = data[i];
        int j = i - 1;

        while (j >= 0 && data[j].kategori > key.kategori) {
            data[j + 1] = data[j];
            j--;
        }
        data[j + 1] = key;
    }
}

// urutkan berdasarkan biaya dengan bubble sort
// naik = true  : termurah ke termahal
// naik = false : termahal ke termurah
void urutBiaya(Paket data[], int n, bool naik) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            bool tukar;

            if (naik) {
                tukar = data[j].biaya > data[j + 1].biaya;
            } else {
                tukar = data[j].biaya < data[j + 1].biaya;
            }

            if (tukar) {
                swap(data[j], data[j + 1]);
            }
        }
    }
}

// submenu untuk menu 1
void menuUrut(Paket data[], int n) {
    int pilihan;

    do {
        cout << "\n--- Urutkan Daftar Paket ---" << endl;
        cout << "1. Berdasarkan kategori (A-Z)" << endl;
        cout << "2. Berdasarkan biaya (termurah ke termahal)" << endl;
        cout << "3. Berdasarkan biaya (termahal ke termurah)" << endl;
        cout << "0. Kembali ke menu utama" << endl;
        cout << "Pilih : ";
        pilihan = bacaPilihan();

        // salin dulu supaya data asli tidak berubah urutannya
        Paket salinan[JUMLAH_PAKET];
        salinData(data, salinan, n);

        switch (pilihan) {
            case 1:
                urutKategori(salinan, n);
                cout << "\nPaket diurutkan berdasarkan kategori :" << endl;
                tampilData(salinan, n);
                break;
            case 2:
                urutBiaya(salinan, n, true);
                cout << "\nPaket diurutkan dari biaya termurah :" << endl;
                tampilData(salinan, n);
                break;
            case 3:
                urutBiaya(salinan, n, false);
                cout << "\nPaket diurutkan dari biaya termahal :" << endl;
                tampilData(salinan, n);
                break;
            case 0:
                break;
            default:
                cout << "\nPilihan tidak valid, coba lagi." << endl;
        }
    } while (pilihan != 0);
}


// ===== FITUR 2 : HASH TABLE =====

const int UKURAN_HASH = 31;

struct ElemenHash {
    Paket paket;
    bool terisi;
};

// fungsi hash
int fungsiHash(int id) {
    return id % UKURAN_HASH;
}

// inisialisasi hash table
void inisialisasiHash(ElemenHash tabel[]) {
    for (int i = 0; i < UKURAN_HASH; i++) {
        tabel[i].terisi = false;
    }
}

// memasukkan paket ke hash table
void insertHash(ElemenHash tabel[], Paket paket) {
    int indeks = fungsiHash(paket.id);

    while (tabel[indeks].terisi) {
        indeks = (indeks + 1) % UKURAN_HASH;
    }

    tabel[indeks].paket = paket;
    tabel[indeks].terisi = true;
}

// mencari paket berdasarkan ID
int cariHash(ElemenHash tabel[], int id) {
    int indeks = fungsiHash(id);
    int awal = indeks;

    while (tabel[indeks].terisi) {
        if (tabel[indeks].paket.id == id) {
            return indeks;
        }

        indeks = (indeks + 1) % UKURAN_HASH;

        if (indeks == awal) {
            break;
        }
    }

    return -1;
}

// menu pencarian hash
void menuHash(ElemenHash tabel[]) {
    int id;

    cout << "\n=== PENCARIAN PAKET (HASH TABLE) ===" << endl;
    cout << "Masukkan ID paket: ";
    id = bacaPilihan();

    if (id == -1) {
        cout << "ID harus berupa angka!" << endl;
        return;
    }

    int indeks = cariHash(tabel, id);

    if (indeks == -1) {
        cout << "\nPaket dengan ID " << id << " tidak ditemukan." << endl;
    } else {
        cout << "\nPaket ditemukan!" << endl;
        cout << "ID       : " << tabel[indeks].paket.id << endl;
        cout << "Nama     : " << tabel[indeks].paket.nama << endl;
        cout << "Kategori : " << tabel[indeks].paket.kategori << endl;
        cout << "Biaya    : Rp " << tabel[indeks].paket.biaya << endl;
    }
}

// ===== FITUR 3 : SEARCHING =====

// mencari paket berdasarkan nama barang
void cariNama(Paket data[], int n) {
    string nama;
    bool ditemukan = false;

    cin.ignore(1000, '\n');

    cout << "\nMasukkan nama barang: ";
    getline(cin, nama);

    cout << "\nHasil pencarian:\n";

    for (int i = 0; i < n; i++) {
        if (data[i].nama.find(nama) != string::npos) {
            cout << "ID       : " << data[i].id << endl;
            cout << "Nama     : " << data[i].nama << endl;
            cout << "Kategori : " << data[i].kategori << endl;
            cout << "Biaya    : Rp " << data[i].biaya << endl;
            cout << "--------------------------\n";

            ditemukan = true;
        }
    }

    if (!ditemukan) {
        cout << "Paket tidak ditemukan.\n";
    }
}
void cariBiaya(Paket data[], int n) {
    int minimum, maksimum;

    cout << "\nMasukkan biaya minimum: Rp ";
    cin >> minimum;

    cout << "Masukkan biaya maksimum: Rp ";
    cin >> maksimum;

    if (minimum > maksimum) {
        cout << "\nRentang biaya tidak valid.\n";
        return;
    }

    Paket salinan[JUMLAH_PAKET];
    salinData(data, salinan, n);
    urutBiaya(salinan, n, true);

    int kiri = 0;
    int kanan = n - 1;
    int awal = n;

    while (kiri <= kanan) {
        int tengah = (kiri + kanan) / 2;

        if (salinan[tengah].biaya >= minimum) {
            awal = tengah;
            kanan = tengah - 1;
        } else {
            kiri = tengah + 1;
        }
    }

    bool ditemukan = false;

    cout << "\nHasil pencarian:\n";

    for (int i = awal; i < n; i++) {
        if (salinan[i].biaya > maksimum) {
            break;
        }

        cout << "ID       : " << salinan[i].id << endl;
        cout << "Nama     : " << salinan[i].nama << endl;
        cout << "Kategori : " << salinan[i].kategori << endl;
        cout << "Biaya    : Rp " << salinan[i].biaya << endl;
        cout << "--------------------------\n";

        ditemukan = true;
    }

    if (!ditemukan) {
        cout << "Tidak ada paket dalam rentang biaya tersebut.\n";
    }
}

// submenu fitur searching
void menuSearching(Paket data[], int n) {
    int pilihan;

    do {
        cout << "\n=== PENCARIAN PAKET ===" << endl;
        cout << "1. Cari berdasarkan nama barang (Linear Search)" << endl;
        cout << "2. Cari berdasarkan rentang biaya (Binary Search)" << endl;
        cout << "0. Kembali ke menu utama" << endl;
        cout << "Pilih: ";

        pilihan = bacaPilihan();

        switch (pilihan) {
            case 1:
                cariNama(data, n);
                break;

            case 2:
                cariBiaya(data, n);
                break;

            case 0:
                break;

            default:
                cout << "Pilihan tidak valid." << endl;
        }

    } while (pilihan != 0);
}

// tampilkan menu utama
void tampilMenu() {
    cout << "\n=== FASTTRACK LOGISTICS ===" << endl;
    cout << "1. Urutkan daftar paket" << endl;
    cout << "2. Cari paket berdasarkan ID (Hash)" << endl;
    cout << "3. Cari paket berdasarkan nama / biaya" << endl;
    cout << "4. Daftar muatan kurir & riwayat" << endl;
    cout << "5. Penelusuran cabang (BFS & DFS)" << endl;
    cout << "6. Rute terpendek & ongkos kirim" << endl;
    cout << "7. Jalur distribusi utama (MST)" << endl;
    cout << "0. Keluar" << endl;
    cout << "Pilih menu : ";
}

int main() {
    Paket data[JUMLAH_PAKET] = {
        {101, "Laptop Kerja 14 Inch", "Elektronik", 45000},
        {102, "Monitor LED 24 Inch", "Elektronik", 65000},
        {103, "Keyboard Mechanical", "Elektronik", 25000},
        {104, "Powerbank 20.000 mAh", "Elektronik", 20000},
        {105, "Printer Inkjet", "Elektronik", 75000},
        {106, "Berkas Kontrak Kerja", "Dokumen", 15000},
        {107, "Ijazah & Transkrip", "Dokumen", 18000},
        {108, "Sertifikat Tanah", "Dokumen", 22000},
        {109, "Buku Katalog Produk", "Dokumen", 12000},
        {110, "Dokumen Pajak Tahunan", "Dokumen", 16000},
        {111, "Jaket Denim Tebal", "Pakaian", 28000},
        {112, "Sepatu Lari Olahraga", "Pakaian", 32000},
        {113, "Kemeja Batik Lengan Panjang", "Pakaian", 18000},
        {114, "Tas Ransel Gunung", "Pakaian", 40000},
        {115, "Kaos Polos (1 Lusin)", "Pakaian", 35000},
        {116, "Kopi Biji Gayo 1 Kg", "Makanan", 24000},
        {117, "Kue Kering Lebaran", "Makanan", 30000},
        {118, "Madu Hutan Murni", "Makanan", 26000},
        {119, "Keripik Pisang Cokelat", "Makanan", 14000},
        {120, "Rendang Kemasan Vakum", "Makanan", 28000}
    };
    // Membuat dan mengisi Hash Table
    ElemenHash tabelHash[UKURAN_HASH];

    inisialisasiHash(tabelHash);

    for (int i = 0; i < JUMLAH_PAKET; i++) {
        insertHash(tabelHash, data[i]);
    }

    int pilihan;

    do {
        tampilMenu();
        pilihan = bacaPilihan();

        switch (pilihan) {
            case 1:
                menuUrut(data, JUMLAH_PAKET);
                break;
            case 2:
                menuHash(tabelHash);
                break;
            case 3:
                menuSearching(data, JUMLAH_PAKET);
                break;
            case 4:
            case 5:
                menuTraversal();
                break;
            case 6:
                menuRuteTerpendek();
                break;
            case 7:
                menuMST();
                break;
            case 0:
                cout << "\nTerima kasih, program selesai." << endl;
                break;
            default:
                cout << "\nPilihan tidak valid, coba lagi." << endl;
        }
    } while (pilihan != 0);

    return 0;
}
