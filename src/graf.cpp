#include "graf.h"
#include <iostream>
#include <queue>
#include <algorithm>
#include <climits>

using namespace std;

// ---------------------------------------------------------------
// DATA SISI (disalin dari gambar soal). PERIKSA ULANG BOBOTNYA.
// ---------------------------------------------------------------
static const vector<Sisi> daftarSisi = {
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
    {5, 7, 4},
    {5, 9, 10},
    {6, 9, 3},
    {7, 8, 2},
    {8, 9, 6}
};

// Dibangun sekali saja, lalu dipakai ulang
static vector<vector<pair<int, int> > > buatGraf() {
    vector<vector<pair<int, int> > > g(JUMLAH_TITIK);
    for (size_t i = 0; i < daftarSisi.size(); i++) {
        const Sisi& s = daftarSisi[i];
        g[s.a].push_back(make_pair(s.b, s.bobot));
        g[s.b].push_back(make_pair(s.a, s.bobot));
    }
    // Aturan: tetangga diurutkan dari nomor terkecil
    for (int u = 0; u < JUMLAH_TITIK; u++) sort(g[u].begin(), g[u].end());
    return g;
}

static const vector<vector<pair<int, int> > > graf = buatGraf();

const vector<Sisi>& ambilDaftarSisi() { return daftarSisi; }
const vector<vector<pair<int, int> > >& ambilGraf() { return graf; }

// ---------------------------------------------------------------
// Fitur 5: BFS (pakai queue)
// ---------------------------------------------------------------
vector<int> bfs(int awal) {
    vector<int> urutan;
    vector<bool> dikunjungi(JUMLAH_TITIK, false);
    queue<int> q;

    dikunjungi[awal] = true;
    q.push(awal);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        urutan.push_back(u);
        for (size_t i = 0; i < graf[u].size(); i++) {
            int v = graf[u][i].first;
            if (!dikunjungi[v]) {
                dikunjungi[v] = true;
                q.push(v);
            }
        }
    }
    return urutan;
}

// ---------------------------------------------------------------
// Fitur 5: DFS (rekursif)
// ---------------------------------------------------------------
static void dfsRekursif(int u, vector<bool>& dikunjungi, vector<int>& urutan) {
    dikunjungi[u] = true;
    urutan.push_back(u);
    for (size_t i = 0; i < graf[u].size(); i++) {
        int v = graf[u][i].first;
        if (!dikunjungi[v]) dfsRekursif(v, dikunjungi, urutan);
    }
}

vector<int> dfs(int awal) {
    vector<int> urutan;
    vector<bool> dikunjungi(JUMLAH_TITIK, false);
    dfsRekursif(awal, dikunjungi, urutan);
    return urutan;
}

// ---------------------------------------------------------------
// Fitur 6: Dijkstra (pakai priority queue min-heap)
// ---------------------------------------------------------------
int rutTerpendek(int awal, int tujuan, vector<int>& jalur) {
    vector<int> jarak(JUMLAH_TITIK, INT_MAX);
    vector<int> sebelum(JUMLAH_TITIK, -1);
    typedef pair<int, int> P; // (jarak, titik)
    priority_queue<P, vector<P>, greater<P> > pq;

    jarak[awal] = 0;
    pq.push(make_pair(0, awal));

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (d > jarak[u]) continue; // entri usang

        for (size_t i = 0; i < graf[u].size(); i++) {
            int v = graf[u][i].first;
            int w = graf[u][i].second;
            if (jarak[u] + w < jarak[v]) {
                jarak[v] = jarak[u] + w;
                sebelum[v] = u;
                pq.push(make_pair(jarak[v], v));
            }
        }
    }

    jalur.clear();
    if (jarak[tujuan] == INT_MAX) return -1;

    for (int x = tujuan; x != -1; x = sebelum[x]) jalur.push_back(x);
    reverse(jalur.begin(), jalur.end());
    return jarak[tujuan];
}

// ---------------------------------------------------------------
// Menu
// ---------------------------------------------------------------
static void cetakUrutan(const vector<int>& urutan) {
    for (size_t i = 0; i < urutan.size(); i++) {
        if (i > 0) cout << " -> ";
        cout << urutan[i];
    }
    cout << endl;
}

void menuTraversal() {
    cout << "\n=== Urutan Kunjungan Cabang dari Gudang Pusat (Titik 0) ===\n";
    cout << "(Tetangga dikunjungi dari nomor terkecil)\n\n";
    cout << "BFS: ";
    cetakUrutan(bfs(0));
    cout << "DFS: ";
    cetakUrutan(dfs(0));
}

void menuRuteTerpendek() {
    int tujuan;
    cout << "\n=== Rute Terpendek & Ongkos Kirim dari Titik 0 ===\n";
    cout << "Masukkan kota tujuan (1-9): ";
    cin >> tujuan;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Input tidak valid.\n";
        return;
    }
    if (tujuan < 1 || tujuan >= JUMLAH_TITIK) {
        cout << "Titik tujuan harus antara 1 dan 9.\n";
        return;
    }

    vector<int> jalur;
    int jarak = rutTerpendek(0, tujuan, jalur);
    if (jarak < 0) {
        cout << "Titik " << tujuan << " tidak dapat dijangkau.\n";
        return;
    }

    cout << "Jalur  : ";
    cetakUrutan(jalur);
    cout << "Jarak  : " << jarak << " km\n";
    cout << "Ongkos : Rp " << jarak * TARIF_PER_KM << endl;
}
