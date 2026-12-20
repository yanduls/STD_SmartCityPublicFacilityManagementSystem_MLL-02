#include "smartcity.h"

string inputTeks(string label) {
    string s = "";
    while (s == "") {
        cout << label;
        getline(cin, s);
        if (s == "") {
            cout << "  Input tidak boleh kosong!" << endl;
        }
    }
    return s;
}

int inputAngka(string label) {
    string s;
    cout << label;
    getline(cin, s);

    int hasil = 0;
    int i = 0;
    bool valid = s.length() > 0;
    while (i < (int)s.length() && valid) {
        if (s[i] >= '0' && s[i] <= '9') {
            hasil = hasil * 10 + (s[i] - '0');
        } else {
            valid = false;
        }
        i++;
    }
    if (!valid) {
        hasil = -1;
    }
    return hasil;
}

string inputKondisi() {
    string kondisi = "";
    while (kondisi == "") {
        cout << "Kondisi (1. Baik  2. Rusak Ringan  3. Rusak Berat)" << endl;
        int k = inputAngka("Pilih kondisi : ");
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
        if (findPetugas(LP, x.idPetugas) != NULL) {
            cout << "Gagal: ID petugas " << x.idPetugas << " sudah dipakai." << endl;
        } else {
            x.nama   = inputTeks("Nama          : ");
            x.divisi = inputTeks("Divisi        : ");
            insertLastPetugas(LP, alokasiPetugas(x));
            cout << "Petugas " << x.nama << " berhasil ditambahkan." << endl;
        }
    } else if (jenis == 2) {
        infotypeFasilitas x;
        x.idFasilitas = inputTeks("ID Fasilitas  : ");
        if (searchBST(TF.root, x.idFasilitas) != NULL) {
            cout << "Gagal: ID fasilitas " << x.idFasilitas << " sudah dipakai." << endl;
        } else {
            x.nama    = inputTeks("Nama          : ");
            x.jenis   = inputTeks("Jenis         : ");
            x.lokasi  = inputTeks("Lokasi        : ");
            x.kondisi = inputKondisi();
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
    cout << "3. Cek Relasi Petugas dan Fasilitas" << endl;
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
        adrPetugas P = findPetugas(LP, inputTeks("ID Petugas    : "));
        adrFasilitas F = findFasilitas(LF, inputTeks("ID Fasilitas  : "));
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

void menuUbahData(ListPetugas &LP, ListFasilitas &LF) {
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
                    P->info.nama = inputTeks("Nama baru     : ");
                    cout << "Berhasil: nama petugas diperbarui." << endl;
                } else if (ubah == 2) {
                    P->info.divisi = inputTeks("Divisi baru   : ");
                    cout << "Berhasil: divisi petugas diperbarui." << endl;
                } else if (ubah == 3) {
                    P->info.nama = inputTeks("Nama baru     : ");
                    P->info.divisi = inputTeks("Divisi baru   : ");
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

            adrFasilitas F = findFasilitas(LF, inputTeks("ID Fasilitas  : "));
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
                    F->info.kondisi = inputKondisi();
                    cout << "Berhasil: kondisi fasilitas diperbarui." << endl;
                } else if (ubah == 2) {
                    F->info.nama = inputTeks("Nama baru     : ");
                    cout << "Berhasil: nama fasilitas diperbarui." << endl;
                } else if (ubah == 3) {
                    F->info.jenis = inputTeks("Jenis baru    : ");
                    cout << "Berhasil: jenis fasilitas diperbarui." << endl;
                } else if (ubah == 4) {
                    F->info.lokasi = inputTeks("Lokasi baru   : ");
                    cout << "Berhasil: lokasi fasilitas diperbarui." << endl;
                } else if (ubah == 5) {
                    F->info.nama = inputTeks("Nama baru     : ");
                    F->info.jenis = inputTeks("Jenis baru    : ");
                    F->info.lokasi = inputTeks("Lokasi baru   : ");
                    F->info.kondisi = inputKondisi();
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

void menuPenugasan(ListPetugas LP, ListFasilitas LF, ListRelasi &LR) {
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
        adrFasilitas F = findFasilitas(LF, inputTeks("ID Fasilitas  : "));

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

void menuTampilPenugasan(ListPetugas LP, ListFasilitas LF, ListRelasi LR) {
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
            adrFasilitas F = findFasilitas(LF, inputTeks("ID Fasilitas  : "));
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
            adrFasilitas F = findFasilitas(LF, inputTeks("ID Fasilitas  : "));
            if (P == NULL) {
                cout << "Gagal: petugas tidak ditemukan." << endl;
            } else if (F == NULL) {
                cout << "Gagal: fasilitas tidak ditemukan." << endl;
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
                int terhapus = deleteRelasiByPetugas(LR, P);
                deletePetugas(LP, id);
                cout << "Berhasil: petugas " << nama << " dihapus ("
                     << terhapus << " relasi ikut dihapus)." << endl;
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
            adrFasilitas F = findFasilitas(LF, id);
            if (F == NULL) {
                cout << "Gagal: fasilitas tidak ditemukan." << endl;
            } else {
                string nama = F->info.nama;
                deleteBST(TF.root, id);
                int terhapus = deleteRelasiByFasilitas(LR, F);
                deleteFasilitas(LF, id);
                cout << "Berhasil: fasilitas " << nama << " dihapus ("
                     << terhapus << " relasi ikut dihapus)." << endl;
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

void prosesMenu(int pilihan, ListPetugas &LP, ListFasilitas &LF, ListRelasi &LR, TreeFasilitas &TF) {
    if (pilihan == 1) {
        menuTambahData(LP, LF, TF);
    } else if (pilihan == 2) {
        menuLihatData(LP, LF);
    } else if (pilihan == 3) {
        menuCariData(LP, LF, LR, TF);
    } else if (pilihan == 4) {
        menuUbahData(LP, LF);
    } else if (pilihan == 5) {
        menuPenugasan(LP, LF, LR);
    } else if (pilihan == 6) {
        menuTampilPenugasan(LP, LF, LR);
    } else if (pilihan == 7) {
        menuHapusData(LP, LF, LR, TF);
    } else if (pilihan == 8) {
        menuBST(TF);
    } else if (pilihan == 0) {
        cout << "Terima kasih, program selesai." << endl;
    } else {
        cout << "Pilihan menu tidak valid." << endl;
    }
}