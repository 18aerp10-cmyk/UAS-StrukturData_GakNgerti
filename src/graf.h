#ifndef GRAF_H
#define GRAF_H

#include <vector>
#include <utility>

// Graf berbobot tak berarah, 10 titik (0-9), bobot = jarak (km)
const int JUMLAH_TITIK = 10;
const int TARIF_PER_KM = 4000;

struct Sisi {
    int a, b, bobot;
};

// Daftar semua sisi. Dipakai juga oleh Fitur 7 (MST) milik Hafifuddin.
const std::vector<Sisi>& ambilDaftarSisi();

// Adjacency list: graf[u] = daftar pasangan (tetangga, bobot), urut tetangga terkecil dulu
const std::vector<std::vector<std::pair<int, int> > >& ambilGraf();

// Fitur 5: urutan kunjungan dari titik awal
std::vector<int> bfs(int awal);
std::vector<int> dfs(int awal);

// Fitur 6: Dijkstra. Mengembalikan jarak terpendek, jalur diisi ke 'jalur'.
// Mengembalikan -1 kalau tujuan tidak terjangkau.
int rutTerpendek(int awal, int tujuan, std::vector<int>& jalur);

// Fungsi menu (dipanggil dari main.cpp)
void menuTraversal();      // menu 5
void menuRuteTerpendek();  // menu 6

#endif
