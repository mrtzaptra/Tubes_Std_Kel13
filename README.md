# Hay Day: Crop Field & Silo Simulator

Aplikasi simulasi manajemen pertanian berbasis konsol (*Command Line Interface*) yang dibangun menggunakan bahasa C++ untuk memenuhi Tugas Besar mata kuliah **Struktur Data** (S1 Data Science, Telkom University). Program ini mengimplementasikan sistem pembukaan lahan, penanaman benih, penyiraman, pemanenan, penyimpanan lumbung, hingga transaksi penjualan hasil panen.

## Arsitektur Struktur Data

Seluruh pengelolaan memori dilakukan secara dinamis menggunakan pointer manual tanpa pustaka *Standard Template Library* (STL):

1. **Multi Linked List (MLL) — Area Lahan & Petak Tanaman (`ListLahan`)**
   * **Parent (`ElmLahan`):** Menyimpan data area lahan (`idLahan`, `namaLahan`, `kapasitasMaks`, dan pointer ke petak pertama). Jumlah area lahan bersifat dinamis dan tidak dibatasi.
   * **Child (`ElmPetak`):** Menyimpan data petak tanaman di dalam lahan tertentu (`idPetak`, `namaBenih`, `jumlahHasil`, dan status `siapPanen`). Jumlah petak dibatasi sesuai kapasitas maksimal masing-masing lahan.

2. **Singly Linked List (SLL) — Lumbung Penyimpanan (`ListLumbung`)**
   * Menyimpan stok hasil panen yang telah dipetik (`namaTanaman` dan `totalStok`). Jika tanaman sejenis dipanen kembali, sistem otomatis mengakumulasi jumlah stok pada node yang sudah ada.

## Fitur Utama

* **Inisialisasi Data Awal (`loadDataDummy`):** Program langsung memuat saldo awal sebesar **500 Koin** beserta contoh lahan, tanaman, dan stok lumbung agar siap langsung diuji.
* **1. Buka Area Lahan Baru:** Menambahkan node *parent* lahan baru dengan validasi keunikan ID dan kapasitas petak.
* **2. Tanam Benih di Lahan Tertentu:** Menambahkan node *child* petak tanaman ke lahan target selama kapasitas petak belum penuh dan ID petak belum terpakai.
* **3. Lihat Kondisi Semua Lahan & Tanaman:** Menelusuri seluruh struktur MLL untuk menampilkan detail tiap lahan beserta status pertumbuhan setiap petak di dalamnya.
* **4. Siram Lahan (Siapkan Panen):** Mengubah status seluruh petak tanaman pada lahan target menjadi siap panen (`siapPanen = true`).
* **5. Panen Tanaman ke Lumbung:** Memindahkan hasil dari petak yang sudah siap panen ke dalam `ListLumbung`, lalu menghapus node petak dari lahan tersebut agar petak dapat ditanami kembali.
* **6. Lihat Isi Lumbung Hasil Panen:** Menampilkan daftar seluruh komoditas dan total stok yang tersimpan di lumbung.
* **7. Jual Hasil Panen dari Lumbung:** Mengurangi stok di lumbung sesuai jumlah penjualan dan menambah saldo `koinPemain` berdasarkan daftar harga jual:
  * **Gandum:** 50 Koin / unit
  * **Jagung:** 80 Koin / unit
  * **Wortel:** 100 Koin / unit
  * **Tebu:** 120 Koin / unit
  * **Apel:** 150 Koin / unit
  * **Tanaman Lainnya:** 60 Koin / unit

## Struktur File

```text
├── hayday.h      # Definisi struct, tipe pointer, dan deklarasi prototipe fungsi/prosedur
├── hayday.cpp    # Implementasi primitif MLL, SLL, dan logika simulasi permainan
├── main.cpp      # Antarmuka menu interaktif dan alur utama program
├── .gitignore    # Konfigurasi untuk mengabaikan file hasil kompilasi (bin/, obj/, .exe)
└── README.md     # Dokumentasi proyek
```

## Cara Menjalankan Program

### Menggunakan Code::Blocks
1. Buka file proyek (`.cbp`) atau buat proyek *Console Application* C++ baru dan masukkan `hayday.h`, `hayday.cpp`, serta `main.cpp`.
2. Tekan **F9** (*Build and Run*) untuk mengompilasi dan menjalankan program.

### Menggunakan Terminal (g++)
1. Buka terminal pada direktori proyek.
2. Jalankan perintah kompilasi dan eksekusi berikut:
   ```bash
   g++ main.cpp hayday.cpp -o hayday
   ./hayday
   ```

## Ketentuan Input Pengguna

* **Tanpa Spasi:** Input teks seperti nama lahan, nama benih, dan nama tanaman menggunakan pembacaan standar `cin >>`. Gunakan karakter garis bawah (`_`) sebagai pengganti spasi (contoh: `Lahan_Baru` atau `Gandum_Emas`).
* **Case-Sensitive:** Saat menjual tanaman pada Menu 7, pastikan penulisan huruf besar dan kecil sesuai dengan nama yang tercantum di lumbung (contoh: `Wortel`, bukan `wortel`).

## Pengembang

*Rafan Murtaza Putra* 103052500004
*Aisyah Nadya Salamah* 103052500099
*Akbar Maulana* 103052500096
