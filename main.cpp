#include "hayday.h"

int main() {
    ListLahan LL;
    ListLumbung LB;
    int koinPemain = 500;
    int pilihan;

    createListLahan(LL);
    createListLumbung(LB);

    do {
        cout << "=============================================" << endl;
        cout << "   HAY DAY: CROP FIELD & SILO SIMULATOR" << endl;
        cout << "=============================================" << endl;
        cout << "Koin Pemain: " << koinPemain << " Koin" << endl;
        cout << endl;
        cout << "1. Buka Area Lahan Baru" << endl;
        cout << "2. Tanam Benih di Lahan Tertentu" << endl;
        cout << "3. Lihat Kondisi Semua Lahan & Tanaman" << endl;
        cout << "4. Siram Lahan (Siapkan Panen)" << endl;
        cout << "5. Panen Tanaman ke Lumbung" << endl;
        cout << "6. Lihat Isi Lumbung Hasil Panen" << endl;
        cout << "7. Jual Hasil Panen dari Lumbung" << endl;
        cout << "0. Keluar" << endl;
        cout << "---------------------------------------------" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;
        cout << endl;

        switch (pilihan) {
            case 1: {
                Lahan dataLahan;
                cout << "ID Lahan Baru     : "; cin >> dataLahan.idLahan;
                cout << "Nama Area Lahan   : "; getline(cin >> ws, dataLahan.namaLahan);
                cout << "Kapasitas Petak   : "; cin >> dataLahan.kapasitasMaks;

                if (searchLahan(LL, dataLahan.idLahan) != nullptr) {
                    cout << "[Gagal] ID Lahan " << dataLahan.idLahan << " sudah terdaftar." << endl;
                } else if (dataLahan.kapasitasMaks <= 0) {
                    cout << "[Gagal] Kapasitas petak harus lebih dari 0." << endl;
                } else {
                    ElmLahan *P = alokasiLahan(dataLahan);
                    insertLastLahan(LL, P);
                    cout << "[Berhasil] Area '" << dataLahan.namaLahan << "' berhasil dibuka." << endl;
                }
                break;
            }
            case 2: {
                int idLahanTarget;
                PetakTanam dataPetak;
                cout << "ID Lahan Tujuan   : "; cin >> idLahanTarget;
                cout << "ID Petak Baru     : "; cin >> dataPetak.idPetak;
                cout << "Nama Benih        : "; getline(cin >> ws, dataPetak.namaBenih);
                cout << "Estimasi Hasil    : "; cin >> dataPetak.jumlahHasil;
                dataPetak.siapPanen = false;

                if (dataPetak.jumlahHasil <= 0) {
                    cout << "[Gagal] Estimasi hasil panen harus lebih dari 0." << endl;
                } else {
                    ElmPetak *C = alokasiPetak(dataPetak);
                    insertLastPetak(LL, idLahanTarget, C);
                }
                break;
            }
            case 3:
                showAllLahan(LL);
                break;
            case 4: {
                int idLahanTarget;
                cout << "ID Lahan yang disiram: "; cin >> idLahanTarget;
                siramiDanSiapkanPanen(LL, idLahanTarget);
                break;
            }
            case 5: {
                int idLahanTarget;
                cout << "ID Lahan yang dipanen: "; cin >> idLahanTarget;
                panenSemuaDiLahan(LL, LB, idLahanTarget);
                break;
            }
            case 6:
                showLumbung(LB);
                break;
            case 7: {
                string namaTanaman;
                int jumlahJual;
                cout << "Nama Tanaman yang dijual : "; getline(cin >> ws, namaTanaman);
                cout << "Jumlah Stok dijual       : "; cin >> jumlahJual;
                jualHasilPanen(LB, namaTanaman, jumlahJual, koinPemain);
                break;
            }
            case 0:
                cout << "Terima kasih telah bermain!" << endl;
                break;
            default:
                cout << "Pilihan tidak valid." << endl;
                break;
        }
        cout << endl;

    } while (pilihan != 0);

    return 0;
}

