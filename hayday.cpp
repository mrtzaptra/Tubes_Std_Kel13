#include "hayday.h"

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

// MLL
void createListLahan(ListLahan &LL) {
    LL.firstParent = nullptr;
}

adrLahan alokasiLahan(Lahan data) {
    adrLahan p = new ElmLahan;
    p->info = data;
    p->nextParent = nullptr;
    p->firstChild = nullptr;
    return p;
}

adrPetak alokasiPetak(PetakTanam data) {
    adrPetak c = new ElmPetak;
    c->info = data;
    c->nextChild = nullptr;
    return c;
}

adrLahan searchLahan(ListLahan LL, int idLahan) {
    adrLahan P = LL.firstParent;
    while (P != nullptr) {
        if (P->info.idLahan == idLahan) {
            return P;
        }
        P = P->nextParent;
    }
    return nullptr;
}

void insertLastLahan(ListLahan &LL, adrLahan P) {
    if (P != nullptr) {
        if (LL.firstParent == nullptr) {
            LL.firstParent = P;
        } else {
            adrLahan last = LL.firstParent;
            while (last->nextParent != nullptr) {
                last = last->nextParent;
            }
            last->nextParent = P;
        }
    }
}

void insertLastPetak(ListLahan &LL, int idLahan, adrPetak C) {
    if (C != nullptr) {
        adrLahan P = searchLahan(LL, idLahan);
        if (P == nullptr) {
            cout << "[Gagal] Lahan dengan ID " << idLahan << " tidak ditemukan." << endl;
            delete C;
        } else if (P->info.kapasitasMaks <= 0) {
            cout << "[Gagal] Kapasitas maksimal lahan tidak valid." << endl;
            delete C;
        } else {
            int jumlahPetak = 0;
            bool idDuplikat = false;
            adrPetak cek = P->firstChild;

            while (cek != nullptr) {
                if (cek->info.idPetak == C->info.idPetak) {
                    idDuplikat = true;
                }
                jumlahPetak++;
                cek = cek->nextChild;
            }

            if (idDuplikat == true) {
                cout << "[Gagal] ID Petak " << C->info.idPetak << " sudah digunakan di lahan ini." << endl;
                delete C;
            } else if (jumlahPetak >= P->info.kapasitasMaks) {
                cout << "[Gagal] Lahan '" << P->info.namaLahan << "' sudah penuh (Maks: "
                     << P->info.kapasitasMaks << " petak)." << endl;
                delete C;
            } else {
                if (P->firstChild == nullptr) {
                    P->firstChild = C;
                } else {
                    adrPetak lastChild = P->firstChild;
                    while (lastChild->nextChild != nullptr) {
                        lastChild = lastChild->nextChild;
                    }
                    lastChild->nextChild = C;
                }
                cout << "[Berhasil] Benih '" << C->info.namaBenih << "' berhasil ditanam di "
                     << P->info.namaLahan << "." << endl;
            }
        }
    }
}

void deletePetak(adrLahan P, int idPetak) {
    if (P != nullptr) {
        if (P->firstChild != nullptr) {
            adrPetak curr = P->firstChild;
            adrPetak prev = nullptr;

            while (curr != nullptr && curr->info.idPetak != idPetak) {
                prev = curr;
                curr = curr->nextChild;
            }

            if (curr != nullptr) {
                if (prev == nullptr) {
                    P->firstChild = curr->nextChild;
                } else {
                    prev->nextChild = curr->nextChild;
                }
                delete curr;
            }
        }
    }
}

void showAllLahan(ListLahan LL) {
    cout << "=== KONDISI SEMUA LAHAN & PETAK TANAMAN ===" << endl;
    if (LL.firstParent == nullptr) {
        cout << "Belum ada area lahan yang dibuka." << endl;
    } else {
        adrLahan P = LL.firstParent;
        while (P != nullptr) {
            cout << "Lahan [ID: " << P->info.idLahan << "] " << P->info.namaLahan
                 << " (Kapasitas Maks: " << P->info.kapasitasMaks << " petak)" << endl;

            adrPetak C = P->firstChild;
            if (C == nullptr) {
                cout << "   -> (Lahan kosong, belum ada tanaman)" << endl;
            } else {
                while (C != nullptr) {
                    string statusPanen;
                    if (C->info.siapPanen == true) {
                        statusPanen = "SIAP PANEN";
                    } else {
                        statusPanen = "Belum Siap Panen";
                    }

                    cout << "   -> Petak [ID: " << C->info.idPetak << "] "
                         << C->info.namaBenih
                         << " | Estimasi Hasil: " << C->info.jumlahHasil
                         << " | Status: " << statusPanen << endl;
                    C = C->nextChild;
                }
            }
            P = P->nextParent;
        }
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

void siramiDanSiapkanPanen(ListLahan &LL, int idLahan) {
    adrLahan P = searchLahan(LL, idLahan);
    if (P == nullptr) {
        cout << "[Gagal] Lahan dengan ID " << idLahan << " tidak ditemukan." << endl;
    } else if (P->firstChild == nullptr) {
        cout << "[Info] Tidak ada tanaman di '" << P->info.namaLahan << "' untuk disiram." << endl;
    } else {
        adrPetak C = P->firstChild;
        int jumlahDisiram = 0;
        while (C != nullptr) {
            if (C->info.siapPanen == false) {
                C->info.siapPanen = true;
                jumlahDisiram++;
            }
            C = C->nextChild;
        }

        cout << "[Berhasil] Lahan '" << P->info.namaLahan << "' telah disiram! ("
             << jumlahDisiram << " petak berubah menjadi SIAP PANEN)." << endl;
    }
}

void panenSemuaDiLahan(ListLahan &LL, ListLumbung &LB, int idLahan) {
    adrLahan P = searchLahan(LL, idLahan);
    if (P == nullptr) {
        cout << "[Gagal] Lahan dengan ID " << idLahan << " tidak ditemukan." << endl;
    } else if (P->firstChild == nullptr) {
        cout << "[Info] Lahan '" << P->info.namaLahan << "' kosong, tidak ada yang bisa dipanen." << endl;
    } else {
        adrPetak C = P->firstChild;
        int totalPetakDipanen = 0;

        while (C != nullptr) {
            adrPetak nextNode = C->nextChild;

            if (C->info.siapPanen == true) {
                adrPanen existing = searchPanen(LB, C->info.namaBenih);

                if (existing != nullptr) {
                    existing->info.jumlahStok += C->info.jumlahHasil;
                } else {
                    int idBaru = 1;
                    adrPanen temp = LB.first;
                    while (temp != nullptr) {
                        if (temp->info.idProduk >= idBaru) {
                            idBaru = temp->info.idProduk + 1;
                        }
                        temp = temp->next;
                    }

                    HasilPanen dataBaru;
                    dataBaru.idProduk = idBaru;
                    dataBaru.namaTanaman = C->info.namaBenih;
                    dataBaru.jumlahStok = C->info.jumlahHasil;
                    dataBaru.hargaJual = tentukanHargaJual(C->info.namaBenih);

                    adrPanen nodeBaru = alokasiPanen(dataBaru);
                    insertLastPanen(LB, nodeBaru);
                }

                cout << "   + Memanen " << C->info.jumlahHasil << " " << C->info.namaBenih
                     << " dari Petak ID " << C->info.idPetak << " ke Lumbung." << endl;

                deletePetak(P, C->info.idPetak);
                totalPetakDipanen++;
            }

            C = nextNode;
        }

        if (totalPetakDipanen == 0) {
            cout << "[Info] Belum ada tanaman yang siap panen di '" << P->info.namaLahan
                 << "'. Silakan siram lahan terlebih dahulu." << endl;
        } else {
            cout << "[Berhasil] Total " << totalPetakDipanen << " petak berhasil dipanen ke Silo!" << endl;
        }
    }
}

void jualHasilPanen(ListLumbung &LB, string namaTanaman, int jumlahJual, int &koinPemain) {
    if (jumlahJual <= 0) {
        cout << "[Gagal] Jumlah penjualan harus lebih dari 0." << endl;
    } else {
        adrPanen P = searchPanen(LB, namaTanaman);
        if (P == nullptr) {
            cout << "[Gagal] Tanaman '" << namaTanaman << "' tidak ditemukan di lumbung." << endl;
        } else if (P->info.jumlahStok < jumlahJual) {
            cout << "[Gagal] Stok '" << namaTanaman << "' tidak mencukupi (Tersedia: "
                 << P->info.jumlahStok << ")." << endl;
        } else {
            int pendapatan = jumlahJual * P->info.hargaJual;
            P->info.jumlahStok -= jumlahJual;
            koinPemain += pendapatan;

            cout << "[Berhasil] Terjual " << jumlahJual << " " << namaTanaman
                 << " seharga " << pendapatan << " Koin!" << endl;

            if (P->info.jumlahStok == 0) {
                deletePanen(LB, namaTanaman);
                cout << "[Info] Stok '" << namaTanaman << "' habis dan dihapus dari daftar lumbung." << endl;
            }
        }
    }
}

void loadDataDummy(ListLahan &LL, ListLumbung &LB) {
    // 1. Lahan 1 (Kapasitas 3, terisi 2 petak)
    Lahan l1;
    l1.idLahan = 1;
    l1.namaLahan = "Lahan Utama";
    l1.kapasitasMaks = 3;
    insertLastLahan(LL, alokasiLahan(l1));

    PetakTanam p1;
    p1.idPetak = 101;
    p1.namaBenih = "Gandum";
    p1.siapPanen = true;
    p1.jumlahHasil = 10;
    insertLastPetak(LL, 1, alokasiPetak(p1));

    PetakTanam p2;
    p2.idPetak = 102;
    p2.namaBenih = "Jagung";
    p2.siapPanen = false;
    p2.jumlahHasil = 5;
    insertLastPetak(LL, 1, alokasiPetak(p2));

    // Lahan 2 (Kapasitas 2, terisi 1 petak)
    Lahan l2;
    l2.idLahan = 2;
    l2.namaLahan = "Kebun Buah";
    l2.kapasitasMaks = 2;
    insertLastLahan(LL, alokasiLahan(l2));

    PetakTanam p3;
    p3.idPetak = 201;
    p3.namaBenih = "Apel";
    p3.siapPanen = false;
    p3.jumlahHasil = 8;
    insertLastPetak(LL, 2, alokasiPetak(p3));

   // Stok Lumbung
    HasilPanen h1;
    h1.idProduk = 1;
    h1.namaTanaman = "Wortel";
    h1.jumlahStok = 15;
    h1.hargaJual = 100;
    insertLastPanen(LB, alokasiPanen(h1));

    cout << "[Info] Data dummy presentasi berhasil dimuat!\n" << endl;
}

