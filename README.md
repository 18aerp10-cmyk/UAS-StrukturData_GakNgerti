# FastTrack Logistics

**UAS Praktikum Struktur Data**
Soal: **Versi A - Aplikasi Sistem Logistik & Ekspedisi ("FastTrack Logistics")**

## Kelompok

**Nama kelompok:** GAK NGERTI

| No | Nama | NIM |
|----|------|-----|
| 1 | Adinda Egia Rehulina Pelawi | 251401143 |
| 2 | Hafifuddin | 251401140 |
| 3 | Ezer Nicholas Purba | 251401062 |
| 4 | Naufal Rasyiq Dziqri Simanjuntak | 251401002 |

## Deskripsi Program

FastTrack Logistics adalah aplikasi berbasis terminal (C++) untuk perusahaan ekspedisi.
Aplikasi ini membantu admin gudang mengelola daftar paket, melacak pengiriman,
merencanakan rute kurir, dan merancang jaringan distribusi antarkota secara efisien.

Data yang dipakai: 20 paket (ID 101-120, kategori Elektronik, Dokumen, Pakaian, Makanan)
dan graf 10 titik cabang (Titik 0 sampai 9) dengan jarak dalam kilometer.

## Fitur dan Pembagian Tugas

| No | Nama | Tugas |
|----|------|-------|
| 1 | Adinda Egia Rehulina Pelawi | Repository GitHub, kerangka program (struct Paket, data paket, menu utama), dan README<br>Fitur 1: urutkan paket berdasarkan kategori dan biaya (Sorting) |
| 2 | Hafifuddin | Fitur 2: cari paket berdasarkan ID / nomor resi (Hash Table)<br>Fitur 3: cari paket berdasarkan nama barang / rentang biaya (Searching)<br>Fitur 7: jalur distribusi utama (Minimum Spanning Tree) |
| 3 | Ezer Nicholas Purba | Fitur 4: daftar muatan kurir dan riwayat transaksi (Array & Hash)<br>Mengunggah video presentasi ke YouTube |
| 4 | Naufal Rasyiq Dziqri Simanjuntak | Representasi graf 10 titik cabang (juga dipakai Fitur 7)<br>Fitur 5: urutan kunjungan cabang (BFS dan DFS)<br>Fitur 6: rute terpendek dan ongkos kirim Rp 4.000/km (Shortest Path) |

## Cara Menjalankan

Pastikan compiler `g++` sudah terpasang, lalu jalankan di folder proyek:

```
g++ -std=c++11 src/*.cpp -o main
./main
```

Di Windows (PowerShell), jalankan dengan `.\main`.

### Contoh menu

```
=== FASTTRACK LOGISTICS ===
1. Urutkan daftar paket
2. Cari paket berdasarkan ID (Hash)
3. Cari paket berdasarkan nama / biaya
4. Daftar muatan kurir & riwayat
5. Penelusuran cabang (BFS & DFS)
6. Rute terpendek & ongkos kirim
7. Jalur distribusi utama (MST)
0. Keluar
```

## Catatan Teknis

### Graf

Graf berbobot tak berarah dengan 10 titik (0-9) dan 16 sisi. Bobot sisi adalah jarak dalam kilometer,
disalin dari gambar soal.

| Sisi | km | Sisi | km |
|------|----|------|----|
| 0-1 | 4 | 4-7 | 5 |
| 0-2 | 6 | 4-8 | 9 |
| 0-3 | 5 | 5-7 | 4 |
| 1-4 | 7 | 5-9 | 10 |
| 1-5 | 3 | 6-9 | 3 |
| 2-3 | 2 | 7-8 | 2 |
| 2-6 | 8 | 8-9 | 6 |
| 3-5 | 6 | 3-6 | 4 |

### Fitur 5: BFS dan DFS

**Aturan urutan tetangga:** pada setiap titik, tetangga dikunjungi dari nomor terkecil dulu.
Urutan kunjungan bisa berbeda kalau aturan ini diubah, jadi hasil di bawah mengikuti aturan tersebut.

Hasil dari Gudang Pusat (Titik 0):
- BFS: 0 → 1 → 2 → 3 → 4 → 5 → 6 → 7 → 8 → 9
- DFS: 0 → 1 → 4 → 7 → 5 → 3 → 2 → 6 → 9 → 8

### Fitur 6: Rute Terpendek

Menggunakan algoritma Dijkstra dari Titik 0 ke kota tujuan pilihan pengguna.
Ongkos kirim = jarak (km) × Rp 4.000.

Contoh: tujuan Titik 9 melalui 0 → 3 → 6 → 9, jarak 12 km, ongkos Rp 48.000.

## Struktur Repository

```
UAS-StrukturData_GakNgerti/
|-- src/
|   |-- main.cpp        (menu utama, sorting)
|   |-- paket.h         (struct Paket dan data paket)
|   |-- graf.h          (graf, BFS/DFS, Dijkstra)
|   |-- graf.cpp
|   |-- manifest.h      (manifest kurir dan riwayat)
|   |-- manifest.cpp
|   `-- ...             (file fitur lain, hash, searching, MST)
`-- README.md
```

## Video Presentasi

Link YouTube: (menyusul setelah diunggah)
