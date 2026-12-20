#ifndef SMARTCITY_H_INCLUDED
#define SMARTCITY_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

typedef struct elmPetugas *adrPetugas;

struct infotypePetugas {
    string idPetugas;
    string nama;
    string divisi;
};

struct elmPetugas {
    infotypePetugas info;
    adrPetugas next;
    adrPetugas prev;
};

struct ListPetugas {
    adrPetugas first;
    adrPetugas last;
};

void createListPetugas(ListPetugas &L);
bool isEmptyPetugas(ListPetugas L);
adrPetugas alokasiPetugas(infotypePetugas x);
void insertLastPetugas(ListPetugas &L, adrPetugas P);
adrPetugas findPetugas(ListPetugas L, string id);
bool deletePetugas(ListPetugas &L, string id);
void printInfoPetugas(adrPetugas P);
void showAllPetugas(ListPetugas L);

typedef struct elmFasilitas *adrFasilitas;

struct infotypeFasilitas {
    string idFasilitas;
    string nama;
    string jenis;
    string lokasi;
    string kondisi;
};

struct elmFasilitas {
    infotypeFasilitas info;
    adrFasilitas next;
};

struct ListFasilitas {
    adrFasilitas first;
};

void createListFasilitas(ListFasilitas &L);
bool isEmptyFasilitas(ListFasilitas L);
adrFasilitas alokasiFasilitas(infotypeFasilitas x);
void insertFirstFasilitas(ListFasilitas &L, adrFasilitas P);
adrFasilitas findFasilitas(ListFasilitas L, string id);
bool deleteFasilitas(ListFasilitas &L, string id);
void printInfoFasilitas(adrFasilitas P);
void showAllFasilitas(ListFasilitas L);

typedef struct elmRelasi *adrRelasi;

struct elmRelasi {
    adrPetugas petugas;
    adrFasilitas fasilitas;
    adrRelasi next;
};

struct ListRelasi {
    adrRelasi first;
};

void createListRelasi(ListRelasi &L);
bool isEmptyRelasi(ListRelasi L);
adrRelasi alokasiRelasi(adrPetugas P, adrFasilitas F);
void insertFirstRelasi(ListRelasi &L, adrRelasi R);
adrRelasi findRelasi(ListRelasi L, adrPetugas P, adrFasilitas F);
bool deleteRelasi(ListRelasi &L, adrPetugas P, adrFasilitas F);
int deleteRelasiByPetugas(ListRelasi &L, adrPetugas P);
int deleteRelasiByFasilitas(ListRelasi &L, adrFasilitas F);
int countFasilitasDariPetugas(ListRelasi L, adrPetugas P);
int countPetugasDariFasilitas(ListRelasi L, adrFasilitas F);
void showFasilitasDariPetugas(ListRelasi L, adrPetugas P);
void showPetugasDariFasilitas(ListRelasi L, adrFasilitas F);
void showPetugasBesertaFasilitas(ListPetugas LP, ListRelasi LR);
void showFasilitasBesertaPetugas(ListFasilitas LF, ListRelasi LR);

typedef struct elmBST *adrBST;

struct elmBST {
    adrFasilitas fasilitas;
    adrBST left;
    adrBST right;
};

struct TreeFasilitas {
    adrBST root;
};

void createTree(TreeFasilitas &T);
bool isEmptyTree(TreeFasilitas T);
adrBST alokasiBST(adrFasilitas F);
void insertBST(adrBST &root, adrBST node);
adrFasilitas searchBST(adrBST root, string id);
adrBST findMinBST(adrBST root);
void deleteBST(adrBST &root, string id);
void inOrderBST(adrBST root, int &no);
void showAllFasilitasBST(TreeFasilitas T);

string inputTeks(string label);
int inputAngka(string label);
string inputKondisi();
void tampilMenu();
void menuTambahData(ListPetugas &LP, ListFasilitas &LF, TreeFasilitas &TF);
void menuLihatData(ListPetugas LP, ListFasilitas LF);
void menuCariData(ListPetugas LP, ListFasilitas LF, ListRelasi LR, TreeFasilitas TF);
void menuUbahData(ListPetugas &LP, ListFasilitas &LF);
void menuPenugasan(ListPetugas LP, ListFasilitas LF, ListRelasi &LR);
void menuTampilPenugasan(ListPetugas LP, ListFasilitas LF, ListRelasi LR);
void menuHapusData(ListPetugas &LP, ListFasilitas &LF, ListRelasi &LR, TreeFasilitas &TF);
void menuBST(TreeFasilitas TF);
void prosesMenu(int pilihan, ListPetugas &LP, ListFasilitas &LF, ListRelasi &LR, TreeFasilitas &TF);

#endif
