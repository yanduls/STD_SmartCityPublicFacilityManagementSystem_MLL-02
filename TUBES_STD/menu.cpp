#include "smartcity.h"

string inputTeks(string label) {
    string s;
    while (true) {
        cout << label;
        if (!getline(cin, s)) {
            return "";
        }
        bool adaIsi = false;
        for (int i = 0; i < (int)s.length(); i++) {
            if (s[i] != ' ' && s[i] != '\t' && s[i] != '\r') {
                adaIsi = true;
                break;
            }
        }
        if (adaIsi) {
            return s;
        }
        cout << "  Input tidak boleh kosong!" << endl;
    }
}

int inputAngka(string label) {
    string s;
    cout << label;
    if (!getline(cin, s)) {
        return -1;
    }

    int awal = 0;
    while (awal < (int)s.length() && (s[awal] == ' ' || s[awal] == '\t')) {
        awal++;
    }
    int akhir = (int)s.length() - 1;
    while (akhir >= awal && (s[akhir] == ' ' || s[akhir] == '\t' || s[akhir] == '\r')) {
        akhir--;
    }
    if (awal > akhir) {
        return -1;
    }

    int hasil = 0;
    for (int i = awal; i <= akhir; i++) {
        if (s[i] < '0' || s[i] > '9') {
            return -1;
        }
        if (hasil > 100000000) {
            return -1;
        }
        hasil = hasil * 10 + (s[i] - '0');
    }
    if (hasil > 1000000) {
        return -1;
    }
    return hasil;
}

string inputKondisi() {
    string kondisi = "";
    while (kondisi == "") {
        cout << "Kondisi (1. Baik  2. Rusak Ringan  3. Rusak Berat)" << endl;
        int k = inputAngka("Pilih kondisi : ");
        if (!cin) {
            return "";
        }
        if (k == 1) {
            kondisi = "Baik";
        } else if (k == 2) {
            kondisi = "Rusak Ringan";
        } else if (k == 3) {
            kondisi = "Rusak Berat";
        } else {
            cout << "  Pilihan tidak valid!" << endl;
        }
    }
    return kondisi;
}

bool konfirmasi(string pesan) {
    string jawaban;
    while (true) {
        cout << pesan << " (y/n): ";
        if (!getline(cin, jawaban)) {
            return false;
        }
        if (jawaban == "y" || jawaban == "Y") {
            return true;
        }
        if (jawaban == "n" || jawaban == "N") {
            return false;
        }
        cout << "  Jawab dengan y atau n." << endl;
    }
}

void tampilMenu() {
    cout << "\n=====================================================" << endl;
    cout << "  SMART CITY PUBLIC FACILITY MANAGEMENT SYSTEM" << endl;
    cout << "=====================================================" << endl;
    cout << "1. Tambah Data (Petugas / Fasilitas)" << endl;
    cout << "2. Lihat Semua Data (Petugas / Fasilitas)" << endl;
    cout << "3. Cari Data & Cek Relasi" << endl;
    cout << "4. Ubah Data (Petugas / Fasilitas)" << endl;
    cout << "5. Tugaskan Petugas ke Fasilitas" << endl;
    cout << "6. Tampilkan Relasi (Petugas <-> Fasilitas)" << endl;
    cout << "7. Hapus Data / Relasi" << endl;
    cout << "8. Fitur BST Fasilitas (Cari Cepat & Cetak Terurut)" << endl;
    cout << "9. Laporan & Statistik" << endl;
    cout << "10. Simpan / Muat Data ke File" << endl;
    cout << "0. Keluar" << endl;
    cout << "=====================================================" << endl;
}

void menuTambahData(ListPetugas &LP, ListFasilitas &LF, TreeFasilitas &TF) {
    cout << "\n--- TAMBAH DATA ---" << endl;
    cout << "1. Petugas" << endl;
    cout << "2. Fasilitas Publik" << endl;
    int jenis = inputAngka("Pilih jenis data: ");

    if (jenis == 1) {
        infotypePetugas x;
        x.idPetugas = inputTeks("ID Petugas    : ");
        if (x.idPetugas == "") {
            cout << "Input berakhir. Penambahan dibatalkan." << endl;
            return;
        }
        if (findPetugas(LP, x.idPetugas) != NULL) {
            cout << "Gagal: ID petugas " << x.idPetugas << " sudah dipakai." << endl;
        } else {
            x.nama   = inputTeks("Nama          : ");
            x.divisi = inputTeks("Divisi        : ");
            if (x.nama == "" || x.divisi == "") {
                cout << "Input berakhir. Penambahan dibatalkan." << endl;
                return;
            }
            insertLastPetugas(LP, alokasiPetugas(x));
            cout << "Petugas " << x.nama << " berhasil ditambahkan." << endl;
        }
    } else if (jenis == 2) {
        infotypeFasilitas x;
        x.idFasilitas = inputTeks("ID Fasilitas  : ");
        if (x.idFasilitas == "") {
            cout << "Input berakhir. Penambahan dibatalkan." << endl;
            return;
        }
        if (searchBST(TF.root, x.idFasilitas) != NULL) {
            cout << "Gagal: ID fasilitas " << x.idFasilitas << " sudah dipakai." << endl;
        } else {
            x.nama    = inputTeks("Nama          : ");
            x.jenis   = inputTeks("Jenis         : ");
            x.lokasi  = inputTeks("Lokasi        : ");
            x.kondisi = inputKondisi();
            if (x.nama == "" || x.jenis == "" || x.lokasi == "" || x.kondisi == "") {
                cout << "Input berakhir. Penambahan dibatalkan." << endl;
                return;
            }
            adrFasilitas F = alokasiFasilitas(x);
            insertFirstFasilitas(LF, F);
            insertBST(TF.root, alokasiBST(F));
            cout << "Fasilitas " << x.nama << " berhasil ditambahkan." << endl;
        }
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}

void menuLihatData(ListPetugas LP, ListFasilitas LF) {
    cout << "\n--- LIHAT SEMUA DATA ---" << endl;
    cout << "1. Semua Petugas" << endl;
    cout << "2. Semua Fasilitas Publik" << endl;
    cout << "3. Semua Petugas dan Fasilitas" << endl;
    int pilihan = inputAngka("Pilih data: ");

    if (pilihan == 1) {
        cout << "\nDaftar Petugas:" << endl;
        showAllPetugas(LP);
    } else if (pilihan == 2) {
        cout << "\nDaftar Fasilitas:" << endl;
        showAllFasilitas(LF);
    } else if (pilihan == 3) {
        cout << "\nDaftar Petugas:" << endl;
        showAllPetugas(LP);
        cout << "\nDaftar Fasilitas:" << endl;
        showAllFasilitas(LF);
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}

void menuCariData(ListPetugas LP, ListFasilitas LF, ListRelasi LR, TreeFasilitas TF) {
    cout << "\n--- CARI DATA & CEK RELASI ---" << endl;
    cout << "1. Cari Petugas (berdasarkan ID)" << endl;
    cout << "2. Cari Fasilitas (berdasarkan ID via BST)" << endl;
    cout << "3. Cari Petugas (berdasarkan Nama)" << endl;
    cout << "4. Cari Fasilitas (berdasarkan Nama)" << endl;
    cout << "5. Filter Fasilitas (berdasarkan Jenis)" << endl;
    cout << "6. Filter Fasilitas (berdasarkan Lokasi)" << endl;
    cout << "7. Filter Fasilitas (berdasarkan Kondisi)" << endl;
    cout << "8. Cek Relasi Petugas dan Fasilitas" << endl;
    int pilihan = inputAngka("Pilih pencarian: ");

    if (pilihan == 1) {
        adrPetugas P = findPetugas(LP, inputTeks("ID Petugas    : "));
        if (P == NULL) {
            cout << "Petugas tidak ditemukan." << endl;
        } else {
            cout << "Ditemukan: ";
            printInfoPetugas(P);
        }
    } else if (pilihan == 2) {
        adrFasilitas F = searchBST(TF.root, inputTeks("ID Fasilitas  : "));
        if (F == NULL) {
            cout << "Fasilitas tidak ditemukan." << endl;
        } else {
            cout << "Ditemukan: ";
            printInfoFasilitas(F);
        }
    } else if (pilihan == 3) {
        cariPetugasByNama(LP, inputTeks("Kata kunci nama : "));
    } else if (pilihan == 4) {
        cariFasilitasByNama(LF, inputTeks("Kata kunci nama : "));
    } else if (pilihan == 5) {
        filterFasilitasByJenis(LF, inputTeks("Kata kunci jenis: "));
    } else if (pilihan == 6) {
        filterFasilitasByLokasi(LF, inputTeks("Kata kunci lokasi: "));
    } else if (pilihan == 7) {
        string kondisi = inputKondisi();
        if (kondisi == "") {
            cout << "Input berakhir." << endl;
            return;
        }
        filterFasilitasByKondisi(LF, kondisi);
    } else if (pilihan == 8) {
        adrPetugas P = findPetugas(LP, inputTeks("ID Petugas    : "));
        adrFasilitas F = searchBST(TF.root, inputTeks("ID Fasilitas  : "));
        if (P == NULL) {
            cout << "Petugas tidak ditemukan." << endl;
        } else if (F == NULL) {
            cout << "Fasilitas tidak ditemukan." << endl;
        } else if (findRelasi(LR, P, F) != NULL) {
            cout << "Terhubung: " << P->info.nama << " ditugaskan ke "
                 << F->info.nama << "." << endl;
        } else {
            cout << "Belum terhubung: " << P->info.nama << " belum ditugaskan ke "
                 << F->info.nama << "." << endl;
        }
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}

void menuUbahData(ListPetugas &LP, ListFasilitas &LF, TreeFasilitas TF) {
    cout << "\n--- UBAH DATA ---" << endl;
    cout << "1. Ubah Data Petugas" << endl;
    cout << "2. Ubah Data / Kondisi Fasilitas" << endl;
    int pilihan = inputAngka("Pilih jenis data: ");

    if (pilihan == 1) {
        if (isEmptyPetugas(LP)) {
            cout << "Belum ada data petugas." << endl;
        } else {
            cout << "Daftar Petugas:" << endl;
            showAllPetugas(LP);
            cout << endl;

            adrPetugas P = findPetugas(LP, inputTeks("ID Petugas    : "));
            if (P == NULL) {
                cout << "Gagal: petugas tidak ditemukan." << endl;
            } else {
                cout << "Data saat ini: ";
                printInfoPetugas(P);
                cout << "1. Ubah Nama" << endl;
                cout << "2. Ubah Divisi" << endl;
                cout << "3. Ubah Nama dan Divisi" << endl;
                int ubah = inputAngka("Pilih bagian yang diubah: ");

                if (ubah == 1) {
                    string namaBaru = inputTeks("Nama baru     : ");
                    if (namaBaru == "") {
                        cout << "Input berakhir. Perubahan dibatalkan." << endl;
                        return;
                    }
                    P->info.nama = namaBaru;
                    cout << "Berhasil: nama petugas diperbarui." << endl;
                } else if (ubah == 2) {
                    string divisiBaru = inputTeks("Divisi baru   : ");
                    if (divisiBaru == "") {
                        cout << "Input berakhir. Perubahan dibatalkan." << endl;
                        return;
                    }
                    P->info.divisi = divisiBaru;
                    cout << "Berhasil: divisi petugas diperbarui." << endl;
                } else if (ubah == 3) {
                    string namaBaru = inputTeks("Nama baru     : ");
                    string divisiBaru = inputTeks("Divisi baru   : ");
                    if (namaBaru == "" || divisiBaru == "") {
                        cout << "Input berakhir. Perubahan dibatalkan." << endl;
                        return;
                    }
                    P->info.nama = namaBaru;
                    P->info.divisi = divisiBaru;
                    cout << "Berhasil: data petugas diperbarui." << endl;
                } else {
                    cout << "Pilihan tidak valid." << endl;
                }
            }
        }
    } else if (pilihan == 2) {
        if (isEmptyFasilitas(LF)) {
            cout << "Belum ada data fasilitas." << endl;
        } else {
            cout << "Daftar Fasilitas:" << endl;
            showAllFasilitas(LF);
            cout << endl;

            adrFasilitas F = searchBST(TF.root, inputTeks("ID Fasilitas  : "));
            if (F == NULL) {
                cout << "Gagal: fasilitas tidak ditemukan." << endl;
            } else {
                cout << "Data saat ini: ";
                printInfoFasilitas(F);
                cout << "1. Ubah Kondisi" << endl;
                cout << "2. Ubah Nama" << endl;
                cout << "3. Ubah Jenis" << endl;
                cout << "4. Ubah Lokasi" << endl;
                cout << "5. Ubah Semua Data" << endl;
                int ubah = inputAngka("Pilih bagian yang diubah: ");

                if (ubah == 1) {
                    string kondisiBaru = inputKondisi();
                    if (kondisiBaru == "") {
                        cout << "Input berakhir. Perubahan dibatalkan." << endl;
                        return;
                    }
                    F->info.kondisi = kondisiBaru;
                    cout << "Berhasil: kondisi fasilitas diperbarui." << endl;
                } else if (ubah == 2) {
                    string namaBaru = inputTeks("Nama baru     : ");
                    if (namaBaru == "") {
                        cout << "Input berakhir. Perubahan dibatalkan." << endl;
                        return;
                    }
                    F->info.nama = namaBaru;
                    cout << "Berhasil: nama fasilitas diperbarui." << endl;
                } else if (ubah == 3) {
                    string jenisBaru = inputTeks("Jenis baru    : ");
                    if (jenisBaru == "") {
                        cout << "Input berakhir. Perubahan dibatalkan." << endl;
                        return;
                    }
                    F->info.jenis = jenisBaru;
                    cout << "Berhasil: jenis fasilitas diperbarui." << endl;
                } else if (ubah == 4) {
                    string lokasiBaru = inputTeks("Lokasi baru   : ");
                    if (lokasiBaru == "") {
                        cout << "Input berakhir. Perubahan dibatalkan." << endl;
                        return;
                    }
                    F->info.lokasi = lokasiBaru;
                    cout << "Berhasil: lokasi fasilitas diperbarui." << endl;
                } else if (ubah == 5) {
                    string namaBaru = inputTeks("Nama baru     : ");
                    string jenisBaru = inputTeks("Jenis baru    : ");
                    string lokasiBaru = inputTeks("Lokasi baru   : ");
                    string kondisiBaru = inputKondisi();
                    if (namaBaru == "" || jenisBaru == "" || lokasiBaru == "" || kondisiBaru == "") {
                        cout << "Input berakhir. Perubahan dibatalkan." << endl;
                        return;
                    }
                    F->info.nama = namaBaru;
                    F->info.jenis = jenisBaru;
                    F->info.lokasi = lokasiBaru;
                    F->info.kondisi = kondisiBaru;
                    cout << "Berhasil: data fasilitas diperbarui." << endl;
                } else {
                    cout << "Pilihan tidak valid." << endl;
                }
            }
        }
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}

void menuPenugasan(ListPetugas LP, ListFasilitas LF, ListRelasi &LR, TreeFasilitas TF) {
    cout << "\n--- TUGASKAN PETUGAS KE FASILITAS ---" << endl;
    if (isEmptyPetugas(LP) || isEmptyFasilitas(LF)) {
        cout << "Data petugas dan fasilitas harus diisi terlebih dahulu (menu 1)." << endl;
    } else {
        cout << "Daftar Petugas:" << endl;
        showAllPetugas(LP);
        cout << "\nDaftar Fasilitas:" << endl;
        showAllFasilitas(LF);
        cout << endl;

        adrPetugas P = findPetugas(LP, inputTeks("ID Petugas    : "));
        adrFasilitas F = searchBST(TF.root, inputTeks("ID Fasilitas  : "));

        if (P == NULL) {
            cout << "Gagal: petugas tidak ditemukan." << endl;
        } else if (F == NULL) {
            cout << "Gagal: fasilitas tidak ditemukan." << endl;
        } else if (findRelasi(LR, P, F) != NULL) {
            cout << "Gagal: " << P->info.nama << " sudah ditugaskan ke "
                 << F->info.nama << "." << endl;
        } else {
            insertFirstRelasi(LR, alokasiRelasi(P, F));
            cout << "Berhasil: " << P->info.nama << " ditugaskan ke "
                 << F->info.nama << "." << endl;
        }
    }
}

void menuTampilPenugasan(ListPetugas LP, ListFasilitas LF, ListRelasi LR, TreeFasilitas TF) {
    cout << "\n--- TAMPILKAN RELASI PENUGASAN ---" << endl;
    cout << "1. Semua Petugas beserta Fasilitasnya" << endl;
    cout << "2. Semua Fasilitas beserta Petugasnya" << endl;
    cout << "3. Fasilitas yang Ditangani Satu Petugas" << endl;
    cout << "4. Petugas yang Menangani Satu Fasilitas" << endl;
    int pilihan = inputAngka("Pilih tampilan: ");

    if (pilihan == 1) {
        cout << "\n--- PETUGAS BESERTA FASILITAS YANG DITANGANI ---" << endl;
        showPetugasBesertaFasilitas(LP, LR);
    } else if (pilihan == 2) {
        cout << "\n--- FASILITAS BESERTA PETUGAS YANG MENANGANI ---" << endl;
        showFasilitasBesertaPetugas(LF, LR);
    } else if (pilihan == 3) {
        if (isEmptyPetugas(LP)) {
            cout << "(Belum ada data petugas)" << endl;
        } else {
            adrPetugas P = findPetugas(LP, inputTeks("ID Petugas    : "));
            if (P == NULL) {
                cout << "Petugas tidak ditemukan." << endl;
            } else {
                cout << "- ";
                printInfoPetugas(P);
                cout << "  Menangani " << countFasilitasDariPetugas(LR, P) << " fasilitas:" << endl;
                showFasilitasDariPetugas(LR, P);
            }
        }
    } else if (pilihan == 4) {
        if (isEmptyFasilitas(LF)) {
            cout << "(Belum ada data fasilitas)" << endl;
        } else {
            adrFasilitas F = searchBST(TF.root, inputTeks("ID Fasilitas  : "));
            if (F == NULL) {
                cout << "Fasilitas tidak ditemukan." << endl;
            } else {
                cout << "- ";
                printInfoFasilitas(F);
                cout << "  Ditangani oleh " << countPetugasDariFasilitas(LR, F) << " petugas:" << endl;
                showPetugasDariFasilitas(LR, F);
            }
        }
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}

void menuHapusData(ListPetugas &LP, ListFasilitas &LF, ListRelasi &LR, TreeFasilitas &TF) {
    cout << "\n--- HAPUS DATA / RELASI ---" << endl;
    cout << "1. Hapus Relasi Penugasan" << endl;
    cout << "2. Hapus Petugas (beserta semua relasinya)" << endl;
    cout << "3. Hapus Fasilitas (beserta semua relasinya)" << endl;
    int pilihan = inputAngka("Pilih yang dihapus: ");

    if (pilihan == 1) {
        if (isEmptyRelasi(LR)) {
            cout << "Belum ada data relasi penugasan." << endl;
        } else {
            cout << "Daftar Petugas:" << endl;
            showAllPetugas(LP);
            cout << "\nDaftar Fasilitas:" << endl;
            showAllFasilitas(LF);
            cout << endl;

            adrPetugas P = findPetugas(LP, inputTeks("ID Petugas    : "));
            adrFasilitas F = searchBST(TF.root, inputTeks("ID Fasilitas  : "));
            if (P == NULL) {
                cout << "Gagal: petugas tidak ditemukan." << endl;
            } else if (F == NULL) {
                cout << "Gagal: fasilitas tidak ditemukan." << endl;
            } else if (findRelasi(LR, P, F) == NULL) {
                cout << "Gagal: relasi antara keduanya tidak ditemukan." << endl;
            } else if (!konfirmasi("Hapus relasi " + P->info.nama + " pada " + F->info.nama + "?")) {
                cout << "Penghapusan dibatalkan." << endl;
            } else if (deleteRelasi(LR, P, F)) {
                cout << "Berhasil: penugasan " << P->info.nama << " pada "
                     << F->info.nama << " telah dihapus." << endl;
            } else {
                cout << "Gagal: relasi antara keduanya tidak ditemukan." << endl;
            }
        }
    } else if (pilihan == 2) {
        if (isEmptyPetugas(LP)) {
            cout << "Belum ada data petugas." << endl;
        } else {
            cout << "Daftar Petugas:" << endl;
            showAllPetugas(LP);
            cout << endl;

            string id = inputTeks("ID Petugas    : ");
            adrPetugas P = findPetugas(LP, id);
            if (P == NULL) {
                cout << "Gagal: petugas tidak ditemukan." << endl;
            } else {
                string nama = P->info.nama;
                if (!konfirmasi("Hapus petugas " + nama + " beserta semua relasinya?")) {
                    cout << "Penghapusan dibatalkan." << endl;
                } else {
                    int terhapus = deleteRelasiByPetugas(LR, P);
                    deletePetugas(LP, id);
                    cout << "Berhasil: petugas " << nama << " dihapus ("
                         << terhapus << " relasi ikut dihapus)." << endl;
                }
            }
        }
    } else if (pilihan == 3) {
        if (isEmptyFasilitas(LF)) {
            cout << "Belum ada data fasilitas." << endl;
        } else {
            cout << "Daftar Fasilitas:" << endl;
            showAllFasilitas(LF);
            cout << endl;

            string id = inputTeks("ID Fasilitas  : ");
            adrFasilitas F = searchBST(TF.root, id);
            if (F == NULL) {
                cout << "Gagal: fasilitas tidak ditemukan." << endl;
            } else {
                string nama = F->info.nama;
                if (!konfirmasi("Hapus fasilitas " + nama + " beserta semua relasinya?")) {
                    cout << "Penghapusan dibatalkan." << endl;
                } else {
                    deleteBST(TF.root, id);
                    int terhapus = deleteRelasiByFasilitas(LR, F);
                    deleteFasilitas(LF, id);
                    cout << "Berhasil: fasilitas " << nama << " dihapus ("
                         << terhapus << " relasi ikut dihapus)." << endl;
                }
            }
        }
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}

void menuBST(TreeFasilitas TF) {
    cout << "\n--- FITUR BST FASILITAS ---" << endl;
    cout << "1. Cari Cepat Fasilitas (Search BST)" << endl;
    cout << "2. Cetak Semua Fasilitas Terurut ID (In-Order BST)" << endl;
    int pilihan = inputAngka("Pilih fitur BST: ");

    if (pilihan == 1) {
        if (isEmptyTree(TF)) {
            cout << "(Belum ada data fasilitas)" << endl;
        } else {
            adrFasilitas F = searchBST(TF.root, inputTeks("ID Fasilitas  : "));
            if (F == NULL) {
                cout << "Fasilitas tidak ditemukan." << endl;
            } else {
                cout << "Ditemukan: ";
                printInfoFasilitas(F);
            }
        }
    } else if (pilihan == 2) {
        cout << "\nDaftar Fasilitas Terurut berdasarkan ID (In-Order BST):" << endl;
        showAllFasilitasBST(TF);
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}

void menuStatistik(ListPetugas LP, ListFasilitas LF, ListRelasi LR) {
    cout << "\n--- LAPORAN & STATISTIK ---" << endl;
    cout << "1. Ringkasan Statistik" << endl;
    cout << "2. Beban Kerja Petugas (Terurut)" << endl;
    cout << "3. Petugas Tanpa Tugas" << endl;
    cout << "4. Fasilitas Belum Ditangani" << endl;
    int pilihan = inputAngka("Pilih laporan: ");

    if (pilihan == 1) {
        showStatistik(LP, LF, LR);
    } else if (pilihan == 2) {
        cout << "\n--- BEBAN KERJA PETUGAS ---" << endl;
        showBebanKerjaPetugas(LP, LR);
    } else if (pilihan == 3) {
        cout << "\n--- PETUGAS TANPA TUGAS ---" << endl;
        showPetugasTanpaTugas(LP, LR);
    } else if (pilihan == 4) {
        cout << "\n--- FASILITAS BELUM DITANGANI ---" << endl;
        showFasilitasBelumDitangani(LF, LR);
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}

void menuSimpanMuat(ListPetugas &LP, ListFasilitas &LF, ListRelasi &LR, TreeFasilitas &TF) {
    cout << "\n--- SIMPAN / MUAT DATA ---" << endl;
    cout << "1. Simpan Data ke File" << endl;
    cout << "2. Muat Data dari File" << endl;
    int pilihan = inputAngka("Pilih aksi: ");

    if (pilihan == 1) {
        string namaFile = inputTeks("Nama file     : ");
        if (namaFile == "") {
            cout << "Input berakhir. Aksi dibatalkan." << endl;
            return;
        }
        if (simpanData(LP, LF, LR, namaFile)) {
            cout << "Berhasil menyimpan data ke '" << namaFile << "'." << endl;
        } else {
            cout << "Gagal menyimpan data ke '" << namaFile << "'." << endl;
        }
    } else if (pilihan == 2) {
        string namaFile = inputTeks("Nama file     : ");
        if (namaFile == "") {
            cout << "Input berakhir. Aksi dibatalkan." << endl;
            return;
        }
        if (!muatData(LP, LF, LR, TF, namaFile)) {
            cout << "Gagal memuat: file '" << namaFile << "' tidak ditemukan." << endl;
        }
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}

void prosesMenu(int pilihan, ListPetugas &LP, ListFasilitas &LF, ListRelasi &LR, TreeFasilitas &TF) {
    if (pilihan == 1) {
        menuTambahData(LP, LF, TF);
    } else if (pilihan == 2) {
        menuLihatData(LP, LF);
    } else if (pilihan == 3) {
        menuCariData(LP, LF, LR, TF);
    } else if (pilihan == 4) {
        menuUbahData(LP, LF, TF);
    } else if (pilihan == 5) {
        menuPenugasan(LP, LF, LR, TF);
    } else if (pilihan == 6) {
        menuTampilPenugasan(LP, LF, LR, TF);
    } else if (pilihan == 7) {
        menuHapusData(LP, LF, LR, TF);
    } else if (pilihan == 8) {
        menuBST(TF);
    } else if (pilihan == 9) {
        menuStatistik(LP, LF, LR);
    } else if (pilihan == 10) {
        menuSimpanMuat(LP, LF, LR, TF);
    } else if (pilihan == 0) {
        cout << "Terima kasih, program selesai." << endl;
    } else {
        cout << "Pilihan menu tidak valid." << endl;
    }
}