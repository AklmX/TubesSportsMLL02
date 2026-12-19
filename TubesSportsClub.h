#ifndef SPORTS_CLUB_H_INCLUDED
#define SPORTS_CLUB_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

struct Infotype_Atlet {
    string idAtlet;
    string namaAtlet;
    string cabangOlahraga;
    int umur;
    int totalPoin;
};

typedef struct Elm_Atlet *adrAtlet;

struct Elm_Atlet {
    Infotype_Atlet info;
    adrAtlet next;
};

struct List_Atlet {
    adrAtlet first;
};

struct HasilTurnamen {
    adrAtlet atlet;
    int poinDidapat;
};

struct Infotype_Turnamen {
    string idTurnamen;
    string namaTurnamen;
    string tingkat;
    int kuota;
    HasilTurnamen *hasil;
};

typedef struct Elm_Turnamen *adrTurnamen;

struct Elm_Turnamen {
    Infotype_Turnamen info;
    adrTurnamen next;
};

struct List_Turnamen {
    adrTurnamen first;
};

typedef struct Elm_Relasi *adrRelasi;

struct Elm_Relasi {
    adrAtlet parent;
    adrTurnamen child;
    adrRelasi next;
};

struct List_Relasi {
    adrRelasi first;
};

struct Infotype_BST {
    string idAtlet;
    string namaAtlet;
    int totalPoin;
};

typedef struct Node_BST *adrBST;

struct Node_BST {
    Infotype_BST info;
    adrBST left;
    adrBST right;
};

typedef adrBST BinTree;

void createListAtlet(List_Atlet &L_Atlet);
adrAtlet createElmAtlet(Infotype_Atlet data_atl);
void insertLastAtlet(List_Atlet &L_Atlet, adrAtlet P);
adrAtlet findAtlet(List_Atlet L_Atlet, string idAtlet);

void createListTurnamen(List_Turnamen &L_turn);
adrTurnamen createElmTurnamen(Infotype_Turnamen data_tur);
void insertLastTurnamen(List_Turnamen &L_turn, adrTurnamen T);
adrTurnamen findTurnamen(List_Turnamen L_turn, string idTurnamen);

void createListRelasi(List_Relasi &L_rel);
adrRelasi createElmRelasi(adrAtlet parent, adrTurnamen child);
void insertFirstRelasi(List_Relasi &L, adrRelasi rel);
adrRelasi findRelasi(List_Relasi L_rel, string idAtlet, string idTurnamen);
int countAtletByTurnamen(List_Relasi L_rel, string idTurnamen);
int countTurnamenByAtlet(List_Relasi L_rel, string idAtlet);

void createTree(BinTree &root);
adrBST createNodeBST(Infotype_BST data);
int compareBST(Infotype_BST A, Infotype_BST B);
void insertBST(BinTree &root, adrBST P);
adrBST findNodeBST(BinTree root, int totalPoin, string idAtlet);
adrBST findMinBST(BinTree root);
void updatePoinAtletAndBST(BinTree &root, adrAtlet A, int deltaPoin);
void inOrderBST(BinTree root);
void preOrderBST(BinTree root);
void postOrderBST(BinTree root);

bool tambahAtlet(List_Atlet &L_Atlet, BinTree &rootBST, Infotype_Atlet data);
bool tambahTurnamen(List_Turnamen &L_turn, Infotype_Turnamen data);
int tambahRelasi(List_Atlet L_Atlet, List_Turnamen L_turn, List_Relasi &L_rel, BinTree &rootBST, string idAtlet, string idTurnamen, int poinDidapat);

void deleteBST(BinTree &root, int totalPoin, string idAtlet);
bool deleteAtlet(List_Atlet &L_Atlet, List_Relasi &L_rel, BinTree &rootBST, string idAtlet);
bool deleteTurnamen(List_Turnamen &L_turn, List_Relasi &L_rel, BinTree &rootBST, string idTurnamen);
bool deleteRelasi(List_Relasi &L_rel, BinTree &rootBST, string idAtlet, string idTurnamen);

void showAllAtlet(List_Atlet L_Atlet);
void showAllTurnamen(List_Turnamen L_turn, List_Relasi L_rel);
void showAllAtletWithTurnamen(List_Atlet L_Atlet, List_Relasi L_rel);
void showTurnamenByAtlet(List_Atlet L_Atlet, List_Relasi L_rel, string idAtlet);
void showAtletByTurnamen(List_Turnamen L_turn, List_Relasi L_rel, string idTurnamen);
void showKlasemen(BinTree rootBST);
void tampilkanMenu(string judul);

void initDataDummy(List_Atlet &L_Atlet, List_Turnamen &L_Turnamen, List_Relasi &L_Relasi, BinTree &rootBST);

#endif // TUBESSPORTSCLUB_H_INCLUDED
