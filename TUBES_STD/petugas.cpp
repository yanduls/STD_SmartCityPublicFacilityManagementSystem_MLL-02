#include "smartcity.h"

void createListPetugas(ListPetugas &L) {
    L.first = NULL;
    L.last = NULL;
}

bool isEmptyPetugas(ListPetugas L) {
    return L.first == NULL;
}

adrPetugas alokasiPetugas(infotypePetugas x) {
    adrPetugas P = new elmPetugas;
    P->info = x;
    P->next = NULL;
    P->prev = NULL;
    return P;
}

void insertLastPetugas(ListPetugas &L, adrPetugas P) {
    if (isEmptyPetugas(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

adrPetugas findPetugas(ListPetugas L, string id) {
    adrPetugas P = L.first;
    while (P != NULL && P->info.idPetugas != id) {
        P = P->next;
    }
    return P;
}

bool deletePetugas(ListPetugas &L, string id) {
    adrPetugas P = findPetugas(L, id);
    if (P == NULL) {
        return false;
    }

    if (P == L.first && P == L.last) {
        L.first = NULL;
        L.last = NULL;
    } else if (P == L.first) {
        L.first = P->next;
        L.first->prev = NULL;
    } else if (P == L.last) {
        L.last = P->prev;
        L.last->next = NULL;
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
    }

    delete P;
    return true;
}

void printInfoPetugas(adrPetugas P) {
    cout << "[" << P->info.idPetugas << "] " << P->info.nama
         << " - Divisi " << P->info.divisi << endl;
}

void showAllPetugas(ListPetugas L) {
    if (isEmptyPetugas(L)) {
        cout << "(Belum ada data petugas)" << endl;
    } else {
        int no = 1;
        adrPetugas P = L.first;
        while (P != NULL) {
            cout << no << ". ";
            printInfoPetugas(P);
            no++;
            P = P->next;
        }
    }
}

void destroyPetugas(ListPetugas &L) {
    adrPetugas P = L.first;
    while (P != NULL) {
        adrPetugas next = P->next;
        delete P;
        P = next;
    }
    L.first = NULL;
    L.last = NULL;
}

void cariPetugasByNama(ListPetugas L, string kataKunci) {
    string kunci = keHurufKecil(kataKunci);
    int no = 1;
    int ketemu = 0;
    adrPetugas P = L.first;
    while (P != NULL) {
        if (keHurufKecil(P->info.nama).find(kunci) != string::npos) {
            cout << no << ". ";
            printInfoPetugas(P);
            no++;
            ketemu++;
        }
        P = P->next;
    }
    if (ketemu == 0) {
        cout << "Tidak ada petugas yang namanya mengandung '" << kataKunci << "'." << endl;
    }
}