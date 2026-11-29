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

struct Infotype_Turnamen {
    string idTurnamen;
    string namaTurnamen;
    string tingkat;
    int kuota;
};

typedef struct Elm_Turnamen *adrTurnamen;

struct Elm_Turnamen {
    Infotype_Turnamen info;
    adrTurnamen next;
};

struct List_Turnamen {
    adrTurnamen first;
};

struct Infotype_Relasi {
    int peringkat;
    int poinDidapat;
};

typedef struct Elm_Relasi *adrRelasi;

struct Elm_Relasi {
    adrAtlet parent;
    adrTurnamen child;
    Infotype_Relasi info;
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

/* I.S. List L sembarang.
   F.S. Terbentuk List_Atlet kosong dengan L.first bernilai nullptr. */
void createListAtlet(List_Atlet &L);

/* I.S. Data atlet terdefinisi.
   F.S. Mengembalikan alamat elemen atlet baru dengan next bernilai nullptr. */
adrAtlet createElmAtlet(Infotype_Atlet data);

/* I.S. List L mungkin kosong, P terdefinisi.
   F.S. Elemen P disisipkan sebagai elemen pertama pada List_Atlet L. */
void insertFirstAtlet(List_Atlet &L, adrAtlet P);

/* I.S. List L mungkin kosong, P terdefinisi.
   F.S. Elemen P disisipkan sebagai elemen terakhir pada List_Atlet L. */
void insertLastAtlet(List_Atlet &L, adrAtlet P);

/* I.S. List L tidak kosong, Prec adalah elemen di dalam L, P terdefinisi.
   F.S. Elemen P disisipkan tepat setelah elemen Prec pada List_Atlet L. */
void insertAfterAtlet(List_Atlet &L, adrAtlet Prec, adrAtlet P);

/* I.S. List L mungkin kosong.
   F.S. Elemen pertama L dihapus dan alamatnya disimpan di P (nullptr jika kosong). */
void deleteFirstAtlet(List_Atlet &L, adrAtlet &P);

/* I.S. List L mungkin kosong.
   F.S. Elemen terakhir L dihapus dan alamatnya disimpan di P (nullptr jika kosong). */
void deleteLastAtlet(List_Atlet &L, adrAtlet &P);

/* I.S. List L tidak kosong, Prec memiliki elemen penerus.
   F.S. Elemen setelah Prec dihapus dan alamatnya disimpan di P. */
void deleteAfterAtlet(List_Atlet &L, adrAtlet Prec, adrAtlet &P);

/* I.S. List L dan idAtlet terdefinisi.
   F.S. Mengembalikan alamat elemen atlet jika ditemukan, atau nullptr jika tidak ada. */
adrAtlet findAtlet(List_Atlet L, string idAtlet);

/* I.S. List L sembarang.
   F.S. Terbentuk List_Turnamen kosong dengan L.first bernilai nullptr. */
void createListTurnamen(List_Turnamen &L);

/* I.S. Data turnamen terdefinisi.
   F.S. Mengembalikan alamat elemen turnamen baru dengan next bernilai nullptr. */
adrTurnamen createElmTurnamen(Infotype_Turnamen data);

/* I.S. List L mungkin kosong, P terdefinisi.
   F.S. Elemen P disisipkan sebagai elemen pertama pada List_Turnamen L. */
void insertFirstTurnamen(List_Turnamen &L, adrTurnamen P);

/* I.S. List L mungkin kosong, P terdefinisi.
   F.S. Elemen P disisipkan sebagai elemen terakhir pada List_Turnamen L. */
void insertLastTurnamen(List_Turnamen &L, adrTurnamen P);

/* I.S. List L tidak kosong, Prec adalah elemen di dalam L, P terdefinisi.
   F.S. Elemen P disisipkan tepat setelah elemen Prec pada List_Turnamen L. */
void insertAfterTurnamen(List_Turnamen &L, adrTurnamen Prec, adrTurnamen P);

/* I.S. List L mungkin kosong.
   F.S. Elemen pertama L dihapus dan alamatnya disimpan di P (nullptr jika kosong). */
void deleteFirstTurnamen(List_Turnamen &L, adrTurnamen &P);

/* I.S. List L mungkin kosong.
   F.S. Elemen terakhir L dihapus dan alamatnya disimpan di P (nullptr jika kosong). */
void deleteLastTurnamen(List_Turnamen &L, adrTurnamen &P);

/* I.S. List L tidak kosong, Prec memiliki elemen penerus.
   F.S. Elemen setelah Prec dihapus dan alamatnya disimpan di P. */
void deleteAfterTurnamen(List_Turnamen &L, adrTurnamen Prec, adrTurnamen &P);

/* I.S. List L dan idTurnamen terdefinisi.
   F.S. Mengembalikan alamat elemen turnamen jika ditemukan, atau nullptr jika tidak ada. */
adrTurnamen findTurnamen(List_Turnamen L, string idTurnamen);

/* I.S. List L sembarang.
   F.S. Terbentuk List_Relasi kosong dengan L.first bernilai nullptr. */
void createListRelasi(List_Relasi &L);

/* I.S. Alamat parent, child, dan data relasi terdefinisi.
   F.S. Mengembalikan alamat elemen relasi baru dengan next bernilai nullptr. */
adrRelasi createElmRelasi(adrAtlet parent, adrTurnamen child, Infotype_Relasi data);

/* I.S. List L mungkin kosong, P terdefinisi.
   F.S. Elemen P disisipkan sebagai elemen pertama pada List_Relasi L. */
void insertFirstRelasi(List_Relasi &L, adrRelasi P);

/* I.S. List L mungkin kosong, P terdefinisi.
   F.S. Elemen P disisipkan sebagai elemen terakhir pada List_Relasi L. */
void insertLastRelasi(List_Relasi &L, adrRelasi P);

/* I.S. List L tidak kosong, Prec adalah elemen di dalam L, P terdefinisi.
   F.S. Elemen P disisipkan tepat setelah elemen Prec pada List_Relasi L. */
void insertAfterRelasi(List_Relasi &L, adrRelasi Prec, adrRelasi P);

/* I.S. List L mungkin kosong.
   F.S. Elemen pertama L dihapus dan alamatnya disimpan di P (nullptr jika kosong). */
void deleteFirstRelasi(List_Relasi &L, adrRelasi &P);

/* I.S. List L mungkin kosong.
   F.S. Elemen terakhir L dihapus dan alamatnya disimpan di P (nullptr jika kosong). */
void deleteLastRelasi(List_Relasi &L, adrRelasi &P);

/* I.S. List L tidak kosong, Prec memiliki elemen penerus.
   F.S. Elemen setelah Prec dihapus dan alamatnya disimpan di P. */
void deleteAfterRelasi(List_Relasi &L, adrRelasi Prec, adrRelasi &P);

/* I.S. List L, idAtlet, dan idTurnamen terdefinisi.
   F.S. Mengembalikan alamat relasi jika pasangan ditemukan, atau nullptr jika tidak ada. */
adrRelasi findRelasi(List_Relasi L, string idAtlet, string idTurnamen);

/* I.S. List_Relasi L dan idTurnamen terdefinisi.
   F.S. Mengembalikan jumlah atlet yang terdaftar pada turnamen dengan idTurnamen. */
int countAtletByTurnamen(List_Relasi L, string idTurnamen);

/* I.S. List_Relasi L dan idAtlet terdefinisi.
   F.S. Mengembalikan jumlah turnamen yang diikuti oleh atlet dengan idAtlet. */
int countTurnamenByAtlet(List_Relasi L, string idAtlet);

/* I.S. Root BST sembarang.
   F.S. Terbentuk BinTree kosong dengan root bernilai nullptr. */
void createTree(BinTree &root);

/* I.S. Data BST terdefinisi.
   F.S. Mengembalikan alamat node BST baru dengan left dan right bernilai nullptr. */
adrBST createNodeBST(Infotype_BST data);

/* I.S. Dua data Infotype_BST A dan B terdefinisi.
   F.S. Mengembalikan -1 jika A < B, 1 jika A > B, dan 0 jika A == B. */
int compareBST(Infotype_BST A, Infotype_BST B);

/* I.S. Root BST mungkin kosong, node P terdefinisi.
   F.S. Node P disisipkan ke dalam BST sesuai aturan urutan totalPoin dan idAtlet. */
void insertBST(BinTree &root, adrBST P);

/* I.S. Root BST, totalPoin, dan idAtlet terdefinisi.
   F.S. Mengembalikan alamat node BST jika ditemukan, atau nullptr jika tidak ada. */
adrBST findNodeBST(BinTree root, int totalPoin, string idAtlet);

/* I.S. Root BST tidak kosong.
   F.S. Mengembalikan alamat node dengan nilai key terkecil pada subtree root. */
adrBST findMinBST(BinTree root);

/* I.S. Root BST mungkin kosong, totalPoin dan idAtlet terdefinisi.
   F.S. Node dengan key yang sesuai dihapus dari BST jika ditemukan. */
void deleteBST(BinTree &root, int totalPoin, string idAtlet);

/* I.S. Root BST, alamat atlet A, dan selisih poin deltaPoin terdefinisi.
   F.S. Total poin atlet A diperbarui dan posisi nodenya di BST disinkronkan ulang. */
void updatePoinAtletAndBST(BinTree &root, adrAtlet A, int deltaPoin);

/* I.S. Root BST terdefinisi.
   F.S. Menampilkan seluruh node BST secara In-Order (terurut dari poin terendah). */
void inOrderBST(BinTree root);

/* I.S. Root BST terdefinisi.
   F.S. Menampilkan seluruh node BST secara Pre-Order. */
void preOrderBST(BinTree root);

/* I.S. Root BST terdefinisi.
   F.S. Menampilkan seluruh node BST secara Post-Order. */
void postOrderBST(BinTree root);

/* I.S. L_Atlet, rootBST, dan data atlet terdefinisi.
   F.S. Jika ID unik, atlet ditambahkan via Insert First ke L_Atlet dan masuk ke BST (return true). */
bool tambahAtlet(List_Atlet &L_Atlet, BinTree &rootBST, Infotype_Atlet data);

/* I.S. L_Atlet, rootBST, idPrec, dan data atlet terdefinisi.
   F.S. Jika ID unik dan idPrec ditemukan, atlet disisipkan setelah idPrec dan masuk ke BST (return true). */
bool tambahAtletAfter(List_Atlet &L_Atlet, BinTree &rootBST, string idPrec, Infotype_Atlet data);

/* I.S. L_Turnamen dan data turnamen terdefinisi.
   F.S. Jika ID unik, turnamen ditambahkan via Insert Last ke L_Turnamen (return true). */
bool tambahTurnamen(List_Turnamen &L_Turnamen, Infotype_Turnamen data);

/* I.S. L_Turnamen, idPrec, dan data turnamen terdefinisi.
   F.S. Jika ID unik dan idPrec ditemukan, turnamen disisipkan setelah idPrec (return true). */
bool tambahTurnamenAfter(List_Turnamen &L_Turnamen, string idPrec, Infotype_Turnamen data);

/* I.S. Seluruh list, rootBST, idAtlet, idTurnamen, dan infoRel terdefinisi.
   F.S. Mengembalikan kode status: 1 (sukses), -1 (atlet tidak ada), -2 (turnamen tidak ada),
        -3 (relasi duplikat), -4 (kuota turnamen penuh). */
int tambahRelasi(List_Atlet L_Atlet, List_Turnamen L_Turnamen, List_Relasi &L_Relasi, BinTree &rootBST, string idAtlet, string idTurnamen, Infotype_Relasi infoRel);

/* I.S. L_Relasi dan idAtlet terdefinisi.
   F.S. Seluruh node relasi yang menunjuk ke atlet dengan idAtlet dihapus dari L_Relasi. */
void deleteAllRelasiByAtlet(List_Relasi &L_Relasi, string idAtlet);

/* I.S. L_Relasi, rootBST, dan idTurnamen terdefinisi.
   F.S. Seluruh relasi pada idTurnamen dihapus dan poin setiap atlet terkait dikurangi di MLL & BST. */
void deleteAllRelasiByTurnamen(List_Relasi &L_Relasi, BinTree &rootBST, string idTurnamen);

/* I.S. L_Atlet, L_Relasi, rootBST, dan idAtlet terdefinisi.
   F.S. Jika ditemukan, atlet beserta seluruh relasinya dan nodenya di BST dihapus (return true). */
bool deleteAtletByID(List_Atlet &L_Atlet, List_Relasi &L_Relasi, BinTree &rootBST, string idAtlet);

/* I.S. L_Turnamen, L_Relasi, rootBST, dan idTurnamen terdefinisi.
   F.S. Jika ditemukan, turnamen beserta relasinya dihapus dan poin atlet terkait diperbarui (return true). */
bool deleteTurnamenByID(List_Turnamen &L_Turnamen, List_Relasi &L_Relasi, BinTree &rootBST, string idTurnamen);

/* I.S. L_Relasi, rootBST, idAtlet, dan idTurnamen terdefinisi.
   F.S. Jika relasi ditemukan, relasi dihapus dan poin atlet dikurangi di MLL & BST (return true). */
bool deleteRelasi(List_Relasi &L_Relasi, BinTree &rootBST, string idAtlet, string idTurnamen);

/* I.S. L_Atlet terdefinisi.
   F.S. Menampilkan seluruh data master atlet ke layar. */
void showAllAtlet(List_Atlet L_Atlet);

/* I.S. L_Turnamen dan L_Relasi terdefinisi.
   F.S. Menampilkan seluruh data master turnamen beserta jumlah peserta dan sisa kuota. */
void showAllTurnamen(List_Turnamen L_Turnamen, List_Relasi L_Relasi);

/* I.S. L_Atlet dan L_Relasi terdefinisi.
   F.S. Menampilkan setiap atlet beserta daftar turnamen yang diikutinya. */
void showAllAtletWithTurnamen(List_Atlet L_Atlet, List_Relasi L_Relasi);

/* I.S. L_Atlet, L_Relasi, dan idAtlet terdefinisi.
   F.S. Menampilkan seluruh turnamen yang diikuti oleh atlet dengan idAtlet. */
void showTurnamenByAtlet(List_Atlet L_Atlet, List_Relasi L_Relasi, string idAtlet);

/* I.S. L_Turnamen, L_Relasi, dan idTurnamen terdefinisi.
   F.S. Menampilkan seluruh atlet peserta pada turnamen dengan idTurnamen. */
void showAtletByTurnamen(List_Turnamen L_Turnamen, List_Relasi L_Relasi, string idTurnamen);

/* I.S. L_Atlet, L_Turnamen, dan L_Relasi terdefinisi.
   F.S. Menampilkan ringkasan statistik sports club, atlet paling aktif, dan turnamen teramai. */
void showStatistikKlub(List_Atlet L_Atlet, List_Turnamen L_Turnamen, List_Relasi L_Relasi);

/* I.S. Sembarang.
   F.S. Menampilkan daftar menu utama aplikasi ke layar. */
void tampilkanMenu();

/* I.S. String teks dan bilangan bulat lebar kolom terdefinisi.
   F.S. Mengembalikan string teks yang telah ditambahkan spasi di belakangnya hingga mencapai lebar kolom. */
string formatKolom(string teks, int lebar);

#endif // TUBESSPORTSCLUB_H_INCLUDED
