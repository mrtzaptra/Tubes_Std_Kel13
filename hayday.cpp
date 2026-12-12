#include "hay.h"

void createListLumbung(ListLumbung &LB) {
    LB.first = nullptr;
}

adrPanen alokasiPanen(HasilPanen data) {
    adrPanen P = new ElmPanen;
    P->info = data;
    P->next = nullptr;
    return P;
}

adrPanen searchPanen(ListLumbung LB, string namaTanaman) {
    adrPanen p = LB.first;
    while (p != nullptr) {
        if (p->info.namaTanaman == namaTanaman) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void insertLastPanen(ListLumbung &LB, adrPanen P) {
    if (P == nullptr) return;
    if (LB.first == nullptr) {
        LB.first = P;
    } else {
        adrPanen last = LB.first;
        while (last->next != nullptr) {
            last = last->next;
        }
        last->next = P;
    }
}

void deletePanen(ListLumbung &LB, string namaTanaman) {
    if (LB.first == nullptr) return;

    adrPanen curr = LB.first;
    adrPanen prev = nullptr;

    while (curr != nullptr && curr->info.namaTanaman != namaTanaman) {
        prev = curr;
        curr = curr->next;
    }

    if (curr != nullptr) {
        if (prev == nullptr) {
            LB.first = curr->next;
        } else {
            prev->next = curr->next;
        }
        delete curr;
    }
}

void showLumbung(ListLumbung LB) {
    cout << "=== ISI LUMBUNG PENYIMPANAN (SILO) ===" << endl;
    if (LB.first == nullptr) {
        cout << "Lumbung masih kosong. Silakan panen tanaman terlebih dahulu." << endl;
        return;
    }

    adrPanen p = LB.first;
    int no = 1;
    while (p != nullptr) {
        cout << no << ". [ID: " << p->info.idProduk << "] "
             << p->info.namaTanaman
             << " | Stok: " << p->info.jumlahStok
             << " | Harga Jual: " << p->info.hargaJual << " Koin/unit" << endl;
        p = p->next;
        no++;
    }
}

// mekanik game
int tentukanHargaJual(string namaTanaman) {
    int harga = 60;
    if (namaTanaman == "Gandum" || namaTanaman == "gandum") {
        harga = 50;
    } else if (namaTanaman == "Jagung" || namaTanaman == "jagung") {
        harga = 80;
    } else if (namaTanaman == "Wortel" || namaTanaman == "wortel") {
        harga = 100;
    } else if (namaTanaman == "Tebu" || namaTanaman == "tebu") {
        harga = 120;
    } else if (namaTanaman == "Apel" || namaTanaman == "apel") {
        harga = 150;
    } else {
        harga = 60;
    }
    return harga;
}
