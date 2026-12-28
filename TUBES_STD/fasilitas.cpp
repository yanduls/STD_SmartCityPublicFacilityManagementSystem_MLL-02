#include "smartcity.h"

void createListFasilitas(ListFasilitas &L) {
    L.first = NULL;
}

bool isEmptyFasilitas(ListFasilitas L) {
    return L.first == NULL;
}

adrFasilitas alokasiFasilitas(infotypeFasilitas x) {
    adrFasilitas P = new elmFasilitas;
    P->info = x;
    P->next = NULL;
    return P;
}

void insertFirstFasilitas(ListFasilitas &L, adrFasilitas P) {
    P->next = L.first;
    L.first = P;
}

adrFasilitas findFasilitas(ListFasilitas L, string id) {
    adrFasilitas P = L.first;
    while (P != NULL && P->info.idFasilitas != id) {
        P = P->next;
    }
    return P;
}

bool deleteFasilitas(ListFasilitas &L, string id) {
    adrFasilitas prev = NULL;
    adrFasilitas P = L.first;

    while (P != NULL && P->info.idFasilitas != id) {
        prev = P;
        P = P->next;
    }

    if (P == NULL) {
        return false;
    }

    if (prev == NULL) {
        L.first = P->next;
    } else {
        prev->next = P->next;
    }

    delete P;
    return true;
}

void printInfoFasilitas(adrFasilitas P) {
    cout << "[" << P->info.idFasilitas << "] " << P->info.nama
         << " (" << P->info.jenis << ") - " << P->info.lokasi
         << " - Kondisi: " << P->info.kondisi << endl;
}

void showAllFasilitas(ListFasilitas L) {
    if (isEmptyFasilitas(L)) {
        cout << "(Belum ada data fasilitas)" << endl;
    } else {
        int no = 1;
        adrFasilitas P = L.first;
        while (P != NULL) {
            cout << no << ". ";
            printInfoFasilitas(P);
            no++;
            P = P->next;
        }
    }
}

void destroyFasilitas(ListFasilitas &L) {
    adrFasilitas P = L.first;
    while (P != NULL) {
        adrFasilitas next = P->next;
        delete P;
        P = next;
    }
    L.first = NULL;
}

void cariFasilitasByNama(ListFasilitas L, string kataKunci) {
    string kunci = keHurufKecil(kataKunci);
    int no = 1;
    int ketemu = 0;
    adrFasilitas P = L.first;
    while (P != NULL) {
        if (keHurufKecil(P->info.nama).find(kunci) != string::npos) {
            cout << no << ". ";
            printInfoFasilitas(P);
            no++;
            ketemu++;
        }
        P = P->next;
    }
    if (ketemu == 0) {
        cout << "Tidak ada fasilitas yang namanya mengandung '" << kataKunci << "'." << endl;
    }
}

void filterFasilitasByJenis(ListFasilitas L, string kataKunci) {
    string kunci = keHurufKecil(kataKunci);
    int no = 1;
    int ketemu = 0;
    adrFasilitas P = L.first;
    while (P != NULL) {
        if (keHurufKecil(P->info.jenis).find(kunci) != string::npos) {
            cout << no << ". ";
            printInfoFasilitas(P);
            no++;
            ketemu++;
        }
        P = P->next;
    }
    if (ketemu == 0) {
        cout << "Tidak ada fasilitas dengan jenis mengandung '" << kataKunci << "'." << endl;
    }
}

void filterFasilitasByLokasi(ListFasilitas L, string kataKunci) {
    string kunci = keHurufKecil(kataKunci);
    int no = 1;
    int ketemu = 0;
    adrFasilitas P = L.first;
    while (P != NULL) {
        if (keHurufKecil(P->info.lokasi).find(kunci) != string::npos) {
            cout << no << ". ";
            printInfoFasilitas(P);
            no++;
            ketemu++;
        }
        P = P->next;
    }
    if (ketemu == 0) {
        cout << "Tidak ada fasilitas di lokasi mengandung '" << kataKunci << "'." << endl;
    }
}

void filterFasilitasByKondisi(ListFasilitas L, string kondisi) {
    string kunci = keHurufKecil(kondisi);
    int no = 1;
    int ketemu = 0;
    adrFasilitas P = L.first;
    while (P != NULL) {
        if (keHurufKecil(P->info.kondisi) == kunci) {
            cout << no << ". ";
            printInfoFasilitas(P);
            no++;
            ketemu++;
        }
        P = P->next;
    }
    if (ketemu == 0) {
        cout << "Tidak ada fasilitas dengan kondisi '" << kondisi << "'." << endl;
    }
}