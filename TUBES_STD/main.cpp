#include "smartcity.h"

int main() {
    ListPetugas LP;
    ListFasilitas LF;
    ListRelasi LR;
    TreeFasilitas TF;

    createListPetugas(LP);
    createListFasilitas(LF);
    createListRelasi(LR);
    createTree(TF);

    int pilihan;
    do {
        tampilMenu();
        pilihan = inputAngka("Pilih menu: ");
        if (!cin) {
            cout << "\nMasukan berakhir. Program selesai." << endl;
            break;
        }
        prosesMenu(pilihan, LP, LF, LR, TF);
    } while (pilihan != 0);

    destroyRelasi(LR);
    destroyTree(TF.root);
    destroyFasilitas(LF);
    destroyPetugas(LP);

    return 0;
}
