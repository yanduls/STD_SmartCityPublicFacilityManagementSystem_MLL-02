#include "smartcity.h"

int main() {
    ListPetugas LP;
    ListFasilitas LF;
    ListRelasi LR;

    createListPetugas(LP);
    createListFasilitas(LF);
    createListRelasi(LR);

    int pilihan;
    do {
        tampilMenu();
        pilihan = inputAngka("Pilih menu: ");
        prosesMenu(pilihan, LP, LF, LR);
    } while (pilihan != 0);

    return 0;
}
