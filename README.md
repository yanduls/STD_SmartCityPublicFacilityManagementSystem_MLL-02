# Smart City Public Facility Management System

Aplikasi berbasis konsol (C++) untuk mengelola data fasilitas publik kota, petugas lapangan, dan relasi penugasan menggunakan **Multi Linked List (MLL-02)** yang terintegrasi dengan **Binary Search Tree (BST)**. Proyek ini dibuat untuk memenuhi Tugas Besar mata kuliah Struktur Data.

## Struktur Data
- **Parent List (`ListPetugas`)**: *Doubly Linked List* (`first` dan `last`) dengan penambahan *Insert Last* untuk menyimpan data petugas lapangan.
- **Child List (`ListFasilitas`)**: *Singly Linked List* (`first`) dengan penambahan *Insert First* untuk menyimpan data fasilitas publik.
- **Relation List (`ListRelasi`)**: *Singly Linked List* (`first`) dengan penambahan *Insert First* untuk relasi **Many-to-Many (N:M)** antara petugas dan fasilitas.
- **Binary Search Tree (`TreeFasilitas`)**: Indeks sekunder berdasarkan `idFasilitas` yang menyimpan pointer ke node fasilitas pada `ListFasilitas` untuk pencarian cepat (`searchBST`) dan pencetakan terurut (`inOrderBST`).

## Fitur Utama
1. **Tambah Data**: Menambahkan petugas baru atau fasilitas publik baru dengan validasi ID unik (otomatis terdaftar ke MLL dan BST).
2. **Lihat Semua Data**: Menampilkan daftar seluruh petugas, seluruh fasilitas, atau keduanya.
3. **Cari Data, Filter & Cek Relasi**: Mencari petugas berdasarkan ID atau nama, mencari fasilitas berdasarkan ID via BST atau nama, memfilter fasilitas berdasarkan jenis/lokasi/kondisi, serta mengecek status penugasan antara petugas dan fasilitas.
4. **Ubah Data**: Memperbarui nama/divisi petugas dan kondisi (`Baik`, `Rusak Ringan`, `Rusak Berat`), nama, jenis, maupun lokasi fasilitas secara *in-place* (pencarian fasilitas melalui BST).
5. **Tugaskan Petugas ke Fasilitas**: Membentuk relasi penugasan N:M dengan pencegahan duplikasi relasi.
6. **Tampilkan Relasi Dua Arah**: Menampilkan seluruh petugas beserta fasilitasnya, seluruh fasilitas beserta petugasnya, maupun pencarian relasi untuk satu petugas atau satu fasilitas tertentu.
7. **Hapus Data / Relasi**: Menghapus relasi penugasan tertentu, menghapus petugas beserta relasinya, atau menghapus fasilitas beserta relasi dan node BST terkait (*cascading delete*) dengan konfirmasi sebelum penghapusan.
8. **Fitur BST Fasilitas**: Pencarian cepat fasilitas berdasarkan ID (`searchBST`) dan cetak daftar fasilitas terurut ID (*In-Order Traversal*).
9. **Laporan & Statistik**: Ringkasan jumlah petugas/fasilitas/relasi, jumlah fasilitas per kondisi dan per jenis, beban kerja petugas terurut, daftar petugas tanpa tugas, serta daftar fasilitas belum ditangani.
10. **Simpan / Muat Data ke File**: Menyimpan seluruh data petugas, fasilitas, dan relasi ke file teks, lalu memuatnya kembali untuk melanjutkan pekerjaan.
11. **Manajemen Memori & Validasi Input**: Seluruh node MLL dan BST dibebaskan saat program keluar; input divalidasi terhadap string kosong/whitespace, angka tidak valid, dan kondisi EOF.

## Struktur File
```text
STD_SmartCityPublicFacilityManagementSystem_MLL-02/
├── README.md
├── laporan_tahap_1.tex
└── TUBES_STD/
    ├── TUBES_STD.cbp
    ├── smartcity.h
    ├── main.cpp
    ├── petugas.cpp
    ├── fasilitas.cpp
    ├── relasi.cpp
    ├── bst.cpp
    ├── laporan.cpp
    └── menu.cpp
```

- `smartcity.h`: Satu header gabungan berisi seluruh deklarasi *struct*, *typedef*, dan prototipe fungsi.
- `petugas.cpp`: Operasi *Doubly Linked List* untuk `ListPetugas`, pencarian nama, dan dealokasi.
- `fasilitas.cpp`: Operasi *Singly Linked List* untuk `ListFasilitas`, pencarian/filter, dan dealokasi.
- `relasi.cpp`: Operasi relasi N:M, traversal dua arah, dan *cascading delete*.
- `bst.cpp`: Operasi *Binary Search Tree* (`insertBST`, `searchBST`, `findMinBST`, `deleteBST`, `inOrderBST`, `destroyTree`).
- `laporan.cpp`: Statistik, beban kerja, daftar belum ditangani, serta simpan/muat data ke file.
- `menu.cpp`: Validasi input dan antarmuka menu konsol.
- `main.cpp`: Inisialisasi list/tree, perulangan menu utama, dan pembersihan memori saat keluar.

## Format File Data
File hasil simpan berupa teks dengan pemisah `|`:
```text
P|<idPetugas>|<nama>|<divisi>
F|<idFasilitas>|<nama>|<jenis>|<lokasi>|<kondisi>
R|<idPetugas>|<idFasilitas>
```
Nilai pada field tidak boleh mengandung karakter `|`.

## Cara Menjalankan
### Menggunakan Code::Blocks
1. Pastikan **Code::Blocks** (dengan compiler MinGW/GCC) sudah terpasang.
2. Buka file `TUBES_STD/TUBES_STD.cbp`.
3. Tekan **F9** atau pilih menu **Build > Build and Run**.

### Menggunakan g++ (Terminal)
```bash
g++ TUBES_STD/main.cpp TUBES_STD/petugas.cpp TUBES_STD/fasilitas.cpp TUBES_STD/relasi.cpp TUBES_STD/bst.cpp TUBES_STD/laporan.cpp TUBES_STD/menu.cpp -o smartcity
./smartcity
```

## Tim Penyusun
- **Faizul 'Afiat** - `103012400356`
- **Muhammad Alfian Nurhakim** - `103012400377`
