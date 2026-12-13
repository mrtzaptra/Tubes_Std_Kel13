#include "hayday.h"

int main() {
    ListLahan LL;
    ListLumbung LB;
    int koinPemain = 500;
    int pilihan;

    createListLahan(LL);
    createListLumbung(LB);
    loadDataDummy(LL, LB);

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

        if (pilihan == 1) { 
                Lahan dataLahan;
                cout << "ID Lahan Baru     : "; cin >> dataLahan.idLahan;
                cout << "Nama Area Lahan (tanpa spasi, gunakan '_' cth: Lahan_Baru) : ";
                cin >> dataLahan.namaLahan;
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
        } else if (pilihan == 2) {
                int idLahanTarget;
                PetakTanam dataPetak;
                cout << "ID Lahan Tujuan   : "; cin >> idLahanTarget;
                cout << "ID Petak Baru     : "; cin >> dataPetak.idPetak;

                cout << "\n--- Daftar Benih Tersedia ---" << endl;
                cout << "- Gandum  (Harga Jual: 50 Koin)" << endl;
                cout << "- Jagung  (Harga Jual: 80 Koin)" << endl;
                cout << "- Wortel  (Harga Jual: 100 Koin)" << endl;
                cout << "- Tebu    (Harga Jual: 120 Koin)" << endl;
                cout << "- Apel    (Harga Jual: 150 Koin)" << endl;
                cout << "- Lainya  (Harga Jual: 60 Koin)" << endl;
                cout << "Note : Pastikan sesuai namanya," << endl;
                cout << "jika tidak ada terhitung lain nya" << endl;
                cout << "-----------------------------" << endl;
            
                cout << "Nama Benih (tanpa spasi, gunakan '_' cth: Gandum_Emas)     : ";
                cin >> dataPetak.namaBenih;
                cout << "Estimasi Hasil    : "; cin >> dataPetak.jumlahHasil;
                dataPetak.siapPanen = false;

                if (dataPetak.jumlahHasil <= 0) {
                    cout << "[Gagal] Estimasi hasil panen harus lebih dari 0." << endl;
                } else {
                    ElmPetak *C = alokasiPetak(dataPetak);
                    insertLastPetak(LL, idLahanTarget, C);
                }
          } else if (pilihan == 3) {
                showAllLahan(LL);
          } else if (pilihan == 4) {
                int idLahanTarget;
                cout << "ID Lahan yang disiram: "; cin >> idLahanTarget;
                siramiDanSiapkanPanen(LL, idLahanTarget);
          } else if (pilihan == 5) {
                int idLahanTarget;
                cout << "ID Lahan yang dipanen: "; cin >> idLahanTarget;
                panenSemuaDiLahan(LL, LB, idLahanTarget);
          } else if (pilihan == 6) {
                showLumbung(LB);
          } else if (pilihan == 7) {
                string namaTanaman;
                int jumlahJual;
                cout << "Nama Tanaman (tanpa spasi, gunakan '_' cth: Gandum_Emas)     : ";
                cin >> namaTanaman;
                cout << "Jumlah Stok dijual       : "; cin >> jumlahJual;
                jualHasilPanen(LB, namaTanaman, jumlahJual, koinPemain);
           } else if (pilihan == 0) {
                cout << "Terima kasih telah bermain!" << endl;
            } else {
                cout << "Pilihan tidak valid." << endl;
            }
        cout << endl;

    } while (pilihan != 0);

    return 0;
}

