#include <iostream>

using namespace std;
typedef struct ElmLahan *adrLahan;
typedef struct ElmPanen *adrPanen;
typedef struct ElmPetak *adrPetak;

// lumbung
struct HasilPanen {
    int idProduk;
    string namaTanaman;
    int jumlahStok;
    int hargaJual;
};

struct ElmPanen {
    HasilPanen info;
    adrPanen next;
};

struct ListLumbung {
    adrPanen first;
};

// Lahan
struct PetakTanam { // Child
    int idPetak;
    string namaBenih;
    bool siapPanen;
    int jumlahHasil;
};

struct ElmPetak {
    PetakTanam info;
    adrPetak nextChild;
};

struct Lahan { // Parent
    int idLahan;
    string namaLahan;
    int kapasitasMaks;
};

struct ElmLahan {
    Lahan info;
    adrLahan nextParent;
    adrPetak firstChild;
};

struct ListLahan {
    adrLahan firstParent;
};

// SLL
void createListLumbung(ListLumbung &LB);
adrPanen alokasiPanen(HasilPanen data);

void insertLastPanen(ListLumbung &LB, ElmPanen *P);
void deletePanen(ListLumbung &LB, string namaTanaman);
void showLumbung(ListLumbung LB);

adrPanen searchPanen(ListLumbung LB, string namaTanaman);

// MLL
void createListLahan(ListLahan &LL);
adrLahan alokasiLahan(Lahan data);
adrPetak alokasiPetak(PetakTanam data);

adrLahan searchLahan(ListLahan LL, int idLahan);

void insertLastLahan(ListLahan &LL, ElmLahan *P);
void insertLastPetak(ListLahan &LL, int idLahan, ElmPetak *C);
void deletePetak(ElmLahan *P, int idPetak);
void showAllLahan(ListLahan LL);

// Mekanik
int tentukanHargaJual(string namaTanaman);
void siramiDanSiapkanPanen(ListLahan &LL, int idLahan);
void panenSemuaDiLahan(ListLahan &LL, ListLumbung &LB, int idLahan);
void jualHasilPanen(ListLumbung &LB, string namaTanaman, int jumlahJual, int &koinPemain);
void loadDataDummy(ListLahan &LL, ListLumbung &LB);
