#include "smartcity.h"
#include <algorithm>
#include <fstream>
#include <sstream>
#include <vector>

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

    vector<string> daftarJenis;
    vector<int> jumlahJenis;
    F = LF.first;
    while (F != NULL) {
        bool ada = false;
        for (int i = 0; i < (int)daftarJenis.size(); i++) {
            if (keHurufKecil(daftarJenis[i]) == keHurufKecil(F->info.jenis)) {
                jumlahJenis[i]++;
                ada = true;
                break;
            }
        }
        if (!ada) {
            daftarJenis.push_back(F->info.jenis);
            jumlahJenis.push_back(1);
        }
        F = F->next;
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
    if (daftarJenis.empty()) {
        cout << "  (Belum ada data fasilitas)" << endl;
    } else {
        for (int i = 0; i < (int)daftarJenis.size(); i++) {
            cout << "  - " << daftarJenis[i] << " : " << jumlahJenis[i] << endl;
        }
    }
}

void showBebanKerjaPetugas(ListPetugas LP, ListRelasi LR) {
    if (isEmptyPetugas(LP)) {
        cout << "(Belum ada data petugas)" << endl;
        return;
    }

    vector<adrPetugas> daftar;
    vector<int> beban;

    adrPetugas P = LP.first;
    while (P != NULL) {
        daftar.push_back(P);
        beban.push_back(countFasilitasDariPetugas(LR, P));
        P = P->next;
    }

    for (int i = 0; i < (int)daftar.size() - 1; i++) {
        int maks = i;
        for (int j = i + 1; j < (int)daftar.size(); j++) {
            if (beban[j] > beban[maks]) {
                maks = j;
            }
        }
        if (maks != i) {
            swap(daftar[i], daftar[maks]);
            swap(beban[i], beban[maks]);
        }
    }

    for (int i = 0; i < (int)daftar.size(); i++) {
        cout << i + 1 << ". ";
        printInfoPetugas(daftar[i]);
        cout << "   -> Menangani " << beban[i] << " fasilitas" << endl;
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

bool simpanData(ListPetugas LP, ListFasilitas LF, ListRelasi LR, string namaFile) {
    ofstream out(namaFile.c_str());
    if (!out.is_open()) {
        return false;
    }

    adrPetugas P = LP.first;
    while (P != NULL) {
        out << "P|" << P->info.idPetugas << "|" << P->info.nama << "|" << P->info.divisi << "\n";
        P = P->next;
    }

    adrFasilitas F = LF.first;
    while (F != NULL) {
        out << "F|" << F->info.idFasilitas << "|" << F->info.nama << "|" << F->info.jenis
            << "|" << F->info.lokasi << "|" << F->info.kondisi << "\n";
        F = F->next;
    }

    adrRelasi R = LR.first;
    while (R != NULL) {
        out << "R|" << R->petugas->info.idPetugas << "|" << R->fasilitas->info.idFasilitas << "\n";
        R = R->next;
    }

    out.close();
    return true;
}

bool muatData(ListPetugas &LP, ListFasilitas &LF, ListRelasi &LR, TreeFasilitas &TF, string namaFile) {
    ifstream in(namaFile.c_str());
    if (!in.is_open()) {
        return false;
    }

    destroyRelasi(LR);
    destroyTree(TF.root);
    destroyFasilitas(LF);
    destroyPetugas(LP);
    createListPetugas(LP);
    createListFasilitas(LF);
    createListRelasi(LR);
    createTree(TF);

    int jumlahPetugas = 0;
    int jumlahFasilitas = 0;
    int jumlahRelasi = 0;
    string baris;

    while (getline(in, baris)) {
        if (!baris.empty() && baris[baris.length() - 1] == '\r') {
            baris.erase(baris.length() - 1);
        }
        if (baris.empty()) {
            continue;
        }

        vector<string> kolom;
        string bagian;
        stringstream ss(baris);
        while (getline(ss, bagian, '|')) {
            kolom.push_back(bagian);
        }
        if (kolom.empty()) {
            continue;
        }

        if (kolom[0] == "P" && kolom.size() >= 4) {
            if (findPetugas(LP, kolom[1]) == NULL) {
                infotypePetugas x;
                x.idPetugas = kolom[1];
                x.nama = kolom[2];
                x.divisi = kolom[3];
                insertLastPetugas(LP, alokasiPetugas(x));
                jumlahPetugas++;
            }
        } else if (kolom[0] == "F" && kolom.size() >= 6) {
            if (searchBST(TF.root, kolom[1]) == NULL) {
                infotypeFasilitas x;
                x.idFasilitas = kolom[1];
                x.nama = kolom[2];
                x.jenis = kolom[3];
                x.lokasi = kolom[4];
                x.kondisi = kolom[5];
                adrFasilitas F = alokasiFasilitas(x);
                insertFirstFasilitas(LF, F);
                insertBST(TF.root, alokasiBST(F));
                jumlahFasilitas++;
            }
        } else if (kolom[0] == "R" && kolom.size() >= 3) {
            adrPetugas P = findPetugas(LP, kolom[1]);
            adrFasilitas F = searchBST(TF.root, kolom[2]);
            if (P != NULL && F != NULL && findRelasi(LR, P, F) == NULL) {
                insertFirstRelasi(LR, alokasiRelasi(P, F));
                jumlahRelasi++;
            }
        }
    }

    in.close();
    cout << "Berhasil memuat " << jumlahPetugas << " petugas, " << jumlahFasilitas
         << " fasilitas, dan " << jumlahRelasi << " relasi dari '" << namaFile << "'." << endl;
    return true;
}
