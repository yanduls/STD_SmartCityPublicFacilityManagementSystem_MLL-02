#include "smartcity.h"

void createListRelasi(ListRelasi &L) {
    L.first = NULL;
}

bool isEmptyRelasi(ListRelasi L) {
    return L.first == NULL;
}

adrRelasi alokasiRelasi(adrPetugas P, adrFasilitas F) {
    adrRelasi R = new elmRelasi;
    R->petugas = P;
    R->fasilitas = F;
    R->next = NULL;
    return R;
}

void insertFirstRelasi(ListRelasi &L, adrRelasi R) {
    R->next = L.first;
    L.first = R;
}

adrRelasi findRelasi(ListRelasi L, adrPetugas P, adrFasilitas F) {
    adrRelasi R = L.first;
    while (R != NULL && !(R->petugas == P && R->fasilitas == F)) {
        R = R->next;
    }
    return R;
}

bool deleteRelasi(ListRelasi &L, adrPetugas P, adrFasilitas F) {
    adrRelasi prev = NULL;
    adrRelasi R = L.first;

    while (R != NULL && !(R->petugas == P && R->fasilitas == F)) {
        prev = R;
        R = R->next;
    }

    if (R == NULL) {
        return false;
    }

    if (prev == NULL) {
        L.first = R->next;
    } else {
        prev->next = R->next;
    }

    delete R;
    return true;
}

int deleteRelasiByPetugas(ListRelasi &L, adrPetugas P) {
    int jumlah = 0;
    adrRelasi prev = NULL;
    adrRelasi R = L.first;

    while (R != NULL) {
        if (R->petugas == P) {
            adrRelasi hapus = R;
            if (prev == NULL) {
                L.first = R->next;
                R = L.first;
            } else {
                prev->next = R->next;
                R = prev->next;
            }
            delete hapus;
            jumlah++;
        } else {
            prev = R;
            R = R->next;
        }
    }
    return jumlah;
}

int deleteRelasiByFasilitas(ListRelasi &L, adrFasilitas F) {
    int jumlah = 0;
    adrRelasi prev = NULL;
    adrRelasi R = L.first;

    while (R != NULL) {
        if (R->fasilitas == F) {
            adrRelasi hapus = R;
            if (prev == NULL) {
                L.first = R->next;
                R = L.first;
            } else {
                prev->next = R->next;
                R = prev->next;
            }
            delete hapus;
            jumlah++;
        } else {
            prev = R;
            R = R->next;
        }
    }
    return jumlah;
}

int countFasilitasDariPetugas(ListRelasi L, adrPetugas P) {
    int jumlah = 0;
    adrRelasi R = L.first;
    while (R != NULL) {
        if (R->petugas == P) {
            jumlah++;
        }
        R = R->next;
    }
    return jumlah;
}

int countPetugasDariFasilitas(ListRelasi L, adrFasilitas F) {
    int jumlah = 0;
    adrRelasi R = L.first;
    while (R != NULL) {
        if (R->fasilitas == F) {
            jumlah++;
        }
        R = R->next;
    }
    return jumlah;
}

void showFasilitasDariPetugas(ListRelasi L, adrPetugas P) {
    int no = 1;
    adrRelasi R = L.first;
    while (R != NULL) {
        if (R->petugas == P) {
            cout << "     " << no << ") ";
            printInfoFasilitas(R->fasilitas);
            no++;
        }
        R = R->next;
    }
    if (no == 1) {
        cout << "     (Belum ditugaskan ke fasilitas manapun)" << endl;
    }
}

void showPetugasDariFasilitas(ListRelasi L, adrFasilitas F) {
    int no = 1;
    adrRelasi R = L.first;
    while (R != NULL) {
        if (R->fasilitas == F) {
            cout << "     " << no << ") ";
            printInfoPetugas(R->petugas);
            no++;
        }
        R = R->next;
    }
    if (no == 1) {
        cout << "     (Belum ada petugas yang ditugaskan)" << endl;
    }
}

void showPetugasBesertaFasilitas(ListPetugas LP, ListRelasi LR) {
    if (isEmptyPetugas(LP)) {
        cout << "(Belum ada data petugas)" << endl;
    } else {
        adrPetugas P = LP.first;
        while (P != NULL) {
            cout << "- ";
            printInfoPetugas(P);
            cout << "  Menangani " << countFasilitasDariPetugas(LR, P) << " fasilitas:" << endl;
            showFasilitasDariPetugas(LR, P);
            P = P->next;
        }
    }
}

void showFasilitasBesertaPetugas(ListFasilitas LF, ListRelasi LR) {
    if (isEmptyFasilitas(LF)) {
        cout << "(Belum ada data fasilitas)" << endl;
    } else {
        adrFasilitas F = LF.first;
        while (F != NULL) {
            cout << "- ";
            printInfoFasilitas(F);
            cout << "  Ditangani oleh " << countPetugasDariFasilitas(LR, F) << " petugas:" << endl;
            showPetugasDariFasilitas(LR, F);
            F = F->next;
        }
    }
}

void destroyRelasi(ListRelasi &L) {
    adrRelasi R = L.first;
    while (R != NULL) {
        adrRelasi next = R->next;
        delete R;
        R = next;
    }
    L.first = NULL;
}