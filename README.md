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

| No | Fitur | Materi | Penanggung jawab | Status |
|----|-------|--------|------------------|--------|
| 1 | Urutkan paket berdasarkan kategori dan biaya | Sorting | Adinda |
| 2 | Cari paket berdasarkan ID / nomor resi | Hash Table | Hafifuddin |
| 3 | Cari paket berdasarkan nama barang / rentang biaya | Searching | Hafifuddin |
| 4 | Daftar muatan kurir dan riwayat transaksi | Array & Hash | Ezer |
| 5 | Urutan kunjungan cabang (BFS dan DFS) | Traversal Graf | Naufal |
| 6 | Rute terpendek dan ongkos kirim (Rp 4.000/km) | Shortest Path | Naufal |
| 7 | Jalur distribusi utama | Minimum Spanning Tree | Hafifuddin |

Tugas tambahan:
- **Adinda:** repository GitHub, kerangka program (struct Paket, data paket, menu utama), dan README.
- **Ezer:** mengunggah video presentasi ke YouTube.
- **Naufal:** representasi graf yang juga dipakai Fitur 7.

## Cara Menjalankan

Pastikan compiler `g++` sudah terpasang, lalu jalankan di folder proyek:

```
g++ src/main.cpp -o main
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

## Struktur Repository

```
UAS-StrukturData_[NamaKelompok]/
|-- src/
|   `-- main.cpp
`-- README.md
```

## Video Presentasi
