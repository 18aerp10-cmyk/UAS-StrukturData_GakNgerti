#include <iostream>
#include <string>
#include "paket.h"
#include "graf.h"
#include "manifest.h"
#include "graf.h"
using namespace std;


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

    int pilihan;

    do {
        tampilMenu();
        pilihan = bacaPilihan();

        switch (pilihan) {
            case 1:
                menuUrut(data, JUMLAH_PAKET);
                break; 
            case 4:
                menuManifest(data, JUMLAH_PAKET);
                break;
            case 5: menuTraversal();
                break;
            case 6: menuRuteTerpendek();
                break;
            case 5:
                menuTraversal();
                break;
            case 6:
                menuRuteTerpendek();
                break;
            case 2:
            case 3:
            case 4:
            case 7:
                // fitur ini dikerjakan anggota lain, nanti diganti dengan fungsinya
                cout << "\nFitur ini belum tersedia." << endl;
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
