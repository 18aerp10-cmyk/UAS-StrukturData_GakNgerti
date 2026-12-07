#ifndef GRAF_H
#define GRAF_H

#include <vector>
#include <utility>

const int JUMLAH_TITIK = 10;
const int TARIF_PER_KM = 4000;

struct Sisi {
    int a, b, bobot;
};

const std::vector<Sisi>& ambilDaftarSisi();

const std::vector<std::vector<std::pair<int, int> > >& ambilGraf();

std::vector<int> bfs(int awal);
std::vector<int> dfs(int awal);

int rutTerpendek(int awal, int tujuan, std::vector<int>& jalur);

void menuTraversal();      
void menuRuteTerpendek();  

#endif
