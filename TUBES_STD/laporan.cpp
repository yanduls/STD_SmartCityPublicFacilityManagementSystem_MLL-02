#include "smartcity.h"

string keHurufKecil(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] - 'A' + 'a';
        }
    }
    return s;
}

void showStatistik(ListPetugas LP, ListFasilitas LF, ListRelasi LR) {
    int jumlahPetugas = 0;
    int jumlahFasilitas = 0;
    int jumlahRelasi = 0;
    int baik = 0;
    int rusakRingan = 0;
    int rusakBerat = 0;
    int belumDitangani = 0;

    adrPetugas P = LP.first;
    while (P != NULL) {
        jumlahPetugas++;
        P = P->next;
    }

    adrFasilitas F = LF.first;
    while (F != NULL) {
        jumlahFasilitas++;
        if (F->info.kondisi == "Baik") {
            baik++;
        } else if (F->info.kondisi == "Rusak Ringan") {
            rusakRingan++;
        } else if (F->info.kondisi == "Rusak Berat") {
            rusakBerat++;
        }
        if (countPetugasDariFasilitas(LR, F) == 0) {
            belumDitangani++;
        }
        F = F->next;
    }

    adrRelasi R = LR.first;
    while (R != NULL) {
        jumlahRelasi++;
        R = R->next;
    }

    cout << "\n=== RINGKASAN STATISTIK ===" << endl;
    cout << "Total Petugas               : " << jumlahPetugas << endl;
    cout << "Total Fasilitas             : " << jumlahFasilitas << endl;
    cout << "Total Relasi Penugasan      : " << jumlahRelasi << endl;
    cout << "Fasilitas Kondisi Baik      : " << baik << endl;
    cout << "Fasilitas Rusak Ringan      : " << rusakRingan << endl;
    cout << "Fasilitas Rusak Berat       : " << rusakBerat << endl;
    cout << "Fasilitas Belum Ditangani   : " << belumDitangani << endl;
    cout << "\nJumlah Fasilitas per Jenis:" << endl;
    if (isEmptyFasilitas(LF)) {
        cout << "  (Belum ada data fasilitas)" << endl;
    } else {
        F = LF.first;
        while (F != NULL) {
            string kunciJenis = keHurufKecil(F->info.jenis);
            bool sudahAda = false;
            adrFasilitas cek = LF.first;
            while (cek != NULL && cek != F) {
                if (keHurufKecil(cek->info.jenis) == kunciJenis) {
                    sudahAda = true;
                    break;
                }
                cek = cek->next;
            }
            if (!sudahAda) {
                int jumlahJenis = 0;
                adrFasilitas hitung = LF.first;
                while (hitung != NULL) {
                    if (keHurufKecil(hitung->info.jenis) == kunciJenis) {
                        jumlahJenis++;
                    }
                    hitung = hitung->next;
                }
                cout << "  - " << F->info.jenis << " : " << jumlahJenis << endl;
            }
            F = F->next;
        }
    }
}

void showBebanKerjaPetugas(ListPetugas LP, ListRelasi LR) {
    if (isEmptyPetugas(LP)) {
        cout << "(Belum ada data petugas)" << endl;
        return;
    }

    int maksBeban = 0;
    adrPetugas P = LP.first;
    while (P != NULL) {
        int beban = countFasilitasDariPetugas(LR, P);
        if (beban > maksBeban) {
            maksBeban = beban;
        }
        P = P->next;
    }

    int no = 1;
    for (int target = maksBeban; target >= 0; target--) {
        P = LP.first;
        while (P != NULL) {
            int beban = countFasilitasDariPetugas(LR, P);
            if (beban == target) {
                cout << no << ". ";
                printInfoPetugas(P);
                cout << "   -> Menangani " << beban << " fasilitas" << endl;
                no++;
            }
            P = P->next;
        }
    }
}

void showPetugasTanpaTugas(ListPetugas LP, ListRelasi LR) {
    int jumlah = 0;
    adrPetugas P = LP.first;
    while (P != NULL) {
        if (countFasilitasDariPetugas(LR, P) == 0) {
            cout << "- ";
            printInfoPetugas(P);
            jumlah++;
        }
        P = P->next;
    }
    if (jumlah == 0) {
        cout << "(Semua petugas sudah memiliki penugasan)" << endl;
    }
}

void showFasilitasBelumDitangani(ListFasilitas LF, ListRelasi LR) {
    int jumlah = 0;
    adrFasilitas F = LF.first;
    while (F != NULL) {
        if (countPetugasDariFasilitas(LR, F) == 0) {
            cout << "- ";
            printInfoFasilitas(F);
            jumlah++;
        }
        F = F->next;
    }
    if (jumlah == 0) {
        cout << "(Semua fasilitas sudah memiliki petugas)" << endl;
    }
}

void isiDataDummy(ListPetugas &LP, ListFasilitas &LF, ListRelasi &LR, TreeFasilitas &TF) {
    destroyRelasi(LR);
    destroyTree(TF.root);
    destroyFasilitas(LF);
    destroyPetugas(LP);
    createListPetugas(LP);
    createListFasilitas(LF);
    createListRelasi(LR);
    createTree(TF);

    infotypePetugas dataPetugas[5] = {
        {"PTG-01", "Faizul Afiat", "Kelistrikan"},
        {"PTG-02", "Muhammad Alfian", "Pertamanan"},
        {"PTG-03", "Raka Pratama", "Kebersihan"},
        {"PTG-04", "Siti Rahma", "Transportasi"},
        {"PTG-05", "Dimas Saputra", "Infrastruktur"}
    };
    for (int i = 0; i < 5; i++) {
        insertLastPetugas(LP, alokasiPetugas(dataPetugas[i]));
    }

    infotypeFasilitas dataFasilitas[10] = {
        {"FSL-01", "Lampu Jalan Braga", "Penerangan", "Jalan Braga", "Baik"},
        {"FSL-02", "Taman Tegallega", "Taman", "Jalan BKR", "Baik"},
        {"FSL-03", "Halte Trans Metro", "Transportasi", "Jalan Gatot Subroto", "Rusak Ringan"},
        {"FSL-04", "Jembatan Cikapundung", "Infrastruktur", "Jalan Asia Afrika", "Rusak Berat"},
        {"FSL-05", "Toilet Umum Alun-Alun", "Sanitasi", "Alun-Alun", "Baik"},
        {"FSL-06", "Tempat Sampah Sudirman", "Kebersihan", "Jalan Sudirman", "Rusak Ringan"},
        {"FSL-07", "PJU Asia Afrika", "Penerangan", "Jalan Asia Afrika", "Rusak Berat"},
        {"FSL-08", "Gazebo Taman Lembong", "Taman", "Jalan Lembong", "Baik"},
        {"FSL-09", "Halte Stasiun Bandung", "Transportasi", "Jalan Kebon Kawung", "Baik"},
        {"FSL-10", "Drainase Cibadak", "Infrastruktur", "Jalan Cibadak", "Rusak Ringan"}
    };
    for (int i = 0; i < 10; i++) {
        adrFasilitas F = alokasiFasilitas(dataFasilitas[i]);
        insertFirstFasilitas(LF, F);
        insertBST(TF.root, alokasiBST(F));
    }

    const char* relasi[11][2] = {
        {"PTG-01", "FSL-01"},
        {"PTG-01", "FSL-07"},
        {"PTG-01", "FSL-03"},
        {"PTG-02", "FSL-02"},
        {"PTG-02", "FSL-08"},
        {"PTG-03", "FSL-05"},
        {"PTG-03", "FSL-06"},
        {"PTG-04", "FSL-03"},
        {"PTG-04", "FSL-09"},
        {"PTG-05", "FSL-04"},
        {"PTG-05", "FSL-10"}
    };
    for (int i = 0; i < 11; i++) {
        adrPetugas P = findPetugas(LP, relasi[i][0]);
        adrFasilitas F = searchBST(TF.root, relasi[i][1]);
        if (P != NULL && F != NULL) {
            insertFirstRelasi(LR, alokasiRelasi(P, F));
        }
    }
}
