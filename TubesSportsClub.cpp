#include "TubesSportsClub.h"

string formatKolom(string teks, int lebar) {
    string hasil = teks;
    int panjang = hasil.length();
    if (panjang >= lebar) {
        hasil = hasil + " ";
    } else {
        while (panjang < lebar) {
            hasil = hasil + " ";
            panjang = panjang + 1;
        }
    }
    return hasil;
}

// I.S. L_Atlet belum diinisialisasi.
// F.S. Terbentuk list atlet kosong dengan first bernilai nullptr.
void createListAtlet(List_Atlet &L_Atlet) {
    L_Atlet.first = nullptr;
}

// I.S. Data atlet tersedia.
// F.S. Mengembalikan alamat elemen atlet baru dengan next bernilai nullptr.
adrAtlet createElmAtlet(Infotype_Atlet data_atl) {
    adrAtlet P = new Elm_Atlet;
    P->info = data_atl;
    P->next = nullptr;
    return P;
}

// I.S. List atlet mungkin kosong. P merupakan elemen baru atau nullptr.
// F.S. Jika P tersedia, P menjadi elemen terakhir pada list atlet.
void insertLastAtlet(List_Atlet &L_Atlet, adrAtlet P) {
    if (P != nullptr) {
        if (L_Atlet.first == nullptr) {
            L_Atlet.first = P;
        } else {
            adrAtlet Q = L_Atlet.first;
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = P;
        }
    }
}

// I.S. List atlet mungkin kosong dan idAtlet tersedia.
// F.S. Mengembalikan alamat atlet dengan ID yang sesuai atau nullptr
//      jika atlet tidak ditemukan.
adrAtlet findAtlet(List_Atlet L_Atlet, string idAtlet) {
    adrAtlet P = L_Atlet.first;
    while (P != nullptr && P->info.idAtlet != idAtlet) {
        P = P->next;
    }
    return P;
}

// I.S. L_turn belum diinisialisasi.
// F.S. Terbentuk list turnamen kosong dengan first bernilai nullptr.
void createListTurnamen(List_Turnamen &L_turn) {
    L_turn.first = nullptr;
}

// I.S. Data turnamen baru tersedia dan belum memiliki peserta.
// F.S. Mengembalikan alamat turnamen baru dengan hasil dan next
//      bernilai nullptr.
adrTurnamen createElmTurnamen(Infotype_Turnamen data_tur) {
    adrTurnamen T = new Elm_Turnamen;
    T->info = data_tur;
    T->info.hasil = nullptr;
    T->next = nullptr;
    return T;
}

// I.S. List turnamen mungkin kosong. T merupakan elemen baru atau nullptr.
// F.S. Jika T tersedia, T menjadi elemen terakhir pada list turnamen.
void insertLastTurnamen(List_Turnamen &L_turn, adrTurnamen T) {
    if (T != nullptr) {
        if (L_turn.first == nullptr) {
            L_turn.first = T;
        } else {
            adrTurnamen Q = L_turn.first;
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = T;
        }
    }
}

// I.S. List turnamen mungkin kosong dan idTurnamen tersedia.
// F.S. Mengembalikan alamat turnamen dengan ID yang sesuai atau nullptr
//      jika turnamen tidak ditemukan.
adrTurnamen findTurnamen(List_Turnamen L_turn, string idTurnamen) {
    adrTurnamen T = L_turn.first;
    while (T != nullptr && T->info.idTurnamen != idTurnamen) {
        T = T->next;
    }
    return T;
}

// I.S. L_rel belum diinisialisasi.
// F.S. Terbentuk list relasi kosong dengan first bernilai nullptr.
void createListRelasi(List_Relasi &L_rel) {
    L_rel.first = nullptr;
}

// I.S. parent menunjuk atlet dan child menunjuk turnamen yang terdaftar.
// F.S. Mengembalikan alamat elemen relasi baru yang menghubungkan
//      parent dan child dengan next bernilai nullptr.
adrRelasi createElmRelasi(adrAtlet parent, adrTurnamen child, Infotype_Relasi data) {
    adrRelasi R = new Elm_Relasi;
    R->parent = parent;
    R->child = child;
    R->info = data;
    R->next = nullptr;
    return R;
}

// I.S. List relasi mungkin kosong. R merupakan elemen baru atau nullptr.
// F.S. Jika R tersedia, R menjadi elemen pertama pada list relasi.
void insertFirstRelasi(List_Relasi &L_rel, adrRelasi R) {
    if (R != nullptr) {
        R->next = L_rel.first;
        L_rel.first = R;
    }
}

// I.S. List relasi mungkin kosong. ID atlet dan ID turnamen tersedia.
// F.S. Mengembalikan alamat relasi dengan kedua ID yang sesuai
//      atau nullptr jika relasi tidak ditemukan.
adrRelasi findRelasi(List_Relasi L_rel, string idAtlet, string idTurnamen) {
    adrRelasi R = L_rel.first;
    while (R != nullptr && (R->parent->info.idAtlet != idAtlet || R->child->info.idTurnamen != idTurnamen)) {
        R = R->next;
    }
    return R;
}

// I.S. List relasi mungkin kosong dan idTurnamen tersedia.
// F.S. Mengembalikan jumlah atlet yang mengikuti turnamen tersebut.
int countAtletByTurnamen(List_Relasi L_rel, string idTurnamen) {
    int jumlah = 0;
    adrRelasi R = L_rel.first;
    while (R != nullptr) {
        if (R->child != nullptr && R->child->info.idTurnamen == idTurnamen) {
            jumlah = jumlah + 1;
        }
        R = R->next;
    }
    return jumlah;
}

// I.S. List relasi mungkin kosong dan idAtlet tersedia.
// F.S. Mengembalikan jumlah turnamen yang diikuti atlet tersebut.
int countTurnamenByAtlet(List_Relasi L_rel, string idAtlet) {
    int jumlah = 0;
    adrRelasi R = L_rel.first;
    while (R != nullptr) {
        if (R->parent != nullptr && R->parent->info.idAtlet == idAtlet) {
            jumlah = jumlah + 1;
        }
        R = R->next;
    }
    return jumlah;
}

// I.S. BST belum diinisialisasi.
// F.S. Terbentuk BST kosong dengan root bernilai nullptr.
void createTree(BinTree &root) {
    root = nullptr;
}

// I.S. Data atlet tersedia.
// F.S. Mengembalikan alamat node BST baru berisi data atlet
//      dengan left dan right bernilai nullptr.
adrBST createNodeBST(Infotype_BST data) {
    adrBST P = new Node_BST;
    P->info = data;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

// I.S. Dua data atlet A dan B tersedia.
// F.S. Mengembalikan -1 jika kunci A lebih kecil,
//      1 jika kunci A lebih besar, dan 0 jika keduanya sama.
int compareBST(Infotype_BST A, Infotype_BST B) {
    int hasil = 0;

    if (A.totalPoin < B.totalPoin) {
        hasil = -1;
    } else if (A.totalPoin > B.totalPoin) {
        hasil = 1;
    } else if (A.idAtlet < B.idAtlet) {
        hasil = -1;
    } else if (A.idAtlet > B.idAtlet) {
        hasil = 1;
    }

    return hasil;
}

// I.S. BST mungkin kosong. P merupakan node baru atau nullptr.
// F.S. Node P disisipkan sesuai total poin dan ID atlet.
//      Node baru dengan kunci duplikat dibebaskan.
void insertBST(BinTree &root, adrBST P) {
    if (P != nullptr) {
        if (root == nullptr) {
            root = P;
        } else {
            int cmp = compareBST(P->info, root->info);

            if (cmp < 0) {
                insertBST(root->left, P);
            } else if (cmp > 0) {
                insertBST(root->right, P);
            } else if (P != root) {
                delete P;
            }
        }
    }
}

// I.S. BST mungkin kosong, totalPoin dan idAtlet tersedia.
// F.S. Mengembalikan alamat node dengan total poin dan ID
//      yang sesuai atau nullptr jika tidak ditemukan.
adrBST findNodeBST(BinTree root, int totalPoin, string idAtlet) {
    Infotype_BST target = {idAtlet, "", totalPoin};
    bool ditemukan = false;

    while (root != nullptr && !ditemukan) {
        int cmp = compareBST(target, root->info);

        if (cmp < 0) {
            root = root->left;
        } else if (cmp > 0) {
            root = root->right;
        } else {
            ditemukan = true;
        }
    }

    return root;
}

// I.S. BST mungkin kosong.
// F.S. Mengembalikan alamat node dengan kunci terkecil
//      atau nullptr jika BST kosong.
adrBST findMinBST(BinTree root) {
     while (root != nullptr && root->left != nullptr) {
        root = root->left;
    }

    return root;
}

// I.S. BST mungkin kosong, totalPoin dan idAtlet tersedia.
// F.S. Node dengan total poin dan ID yang sesuai dihapus
//      dan struktur BST tetap memenuhi aturan BST.
//      Jika node tidak ditemukan, BST tetap.
void deleteBST(BinTree &root, int totalPoin, string idAtlet) {
    if (root != nullptr) {
        Infotype_BST target = {idAtlet, "", totalPoin};
        int cmp = compareBST(target, root->info);

        if (cmp < 0) {
            deleteBST(root->left, totalPoin, idAtlet);
        } else if (cmp > 0) {
            deleteBST(root->right, totalPoin, idAtlet);
        } else if (root->left != nullptr && root->right != nullptr) {
            adrBST successor = findMinBST(root->right);
            root->info = successor->info;
            deleteBST(root->right, root->info.totalPoin, root->info.idAtlet);
        } else {
            adrBST hapus = root;

            if (root->left != nullptr) {
                root = root->left;
            } else {
                root = root->right;
            }

            delete hapus;
        }
    }
}

// I.S. A bernilai nullptr atau menunjuk atlet yang total poinnya sesuai dengan BST. deltaPoin adalah perubahan poin dan
//      hasil penjumlahan masih dalam rentang int.
// F.S. Jika A valid, total poin atlet diperbarui dengan nilai
//      minimal 0 dan node BST disesuaikan dengan total terbaru. Jika A bernilai nullptr, BST tetap.
void updatePoinAtletAndBST(BinTree &root, adrAtlet A, int deltaPoin) {
    if (A != nullptr) {
        int totalBaru = A->info.totalPoin + deltaPoin;

        if (totalBaru < 0) {
            totalBaru = 0;
        }

        if (totalBaru != A->info.totalPoin) {
            deleteBST(root, A->info.totalPoin, A->info.idAtlet);
            A->info.totalPoin = totalBaru;

            Infotype_BST data = {A->info.idAtlet, A->info.namaAtlet, totalBaru};
            insertBST(root, createNodeBST(data));
        }
    }
}



// I.S. root menunjuk BST yang mungkin kosong.
// F.S. Data atlet ditampilkan dalam urutan kiri, akar, kanan.
//      Struktur dan isi BST tetap.
void inOrderBST(BinTree root) {
    if (root != nullptr) {
        inOrderBST(root->left);
        cout << "[" << root->info.idAtlet << " | "
             << root->info.namaAtlet << " | Poin: "
             << root->info.totalPoin << "] ";
        inOrderBST(root->right);
    }
}

// I.S. root menunjuk BST yang mungkin kosong.
// F.S. Data atlet ditampilkan dalam urutan akar, kiri, kanan.
//      Struktur dan isi BST tetap.
void preOrderBST(BinTree root) {
    if (root != nullptr) {
        cout << "[" << root->info.idAtlet << " | "
             << root->info.namaAtlet << " | Poin: "
             << root->info.totalPoin << "] ";
        preOrderBST(root->left);
        preOrderBST(root->right);
    }
}

// I.S. root menunjuk BST yang mungkin kosong.
// F.S. Data atlet ditampilkan dalam urutan kiri, kanan, akar.
//      Struktur dan isi BST tetap.
void postOrderBST(BinTree root) {
    if (root != nullptr) {
        postOrderBST(root->left);
        postOrderBST(root->right);
        cout << "[" << root->info.idAtlet << " | "
             << root->info.namaAtlet << " | Poin: "
             << root->info.totalPoin << "] ";
    }
}

// I.S. List atlet dan BST mungkin kosong. Data atlet baru tersedia.
// F.S. Jika ID belum terdaftar, atlet ditambahkan di akhir list dan
//      ke BST dengan total poin nol. Mengembalikan true jika berhasil.
bool tambahAtlet(List_Atlet &L_Atlet, BinTree &rootBST, Infotype_Atlet data) {
    bool sukses = false;

    if (findAtlet(L_Atlet, data.idAtlet) == nullptr) {
        data.totalPoin = 0;
        insertLastAtlet(L_Atlet, createElmAtlet(data));

        Infotype_BST dataBST = {data.idAtlet, data.namaAtlet, 0};
        insertBST(rootBST, createNodeBST(dataBST));
        sukses = true;
    }

    return sukses;
}
// I.S. List turnamen mungkin kosong. Data turnamen baru tersedia.
// F.S. Jika ID belum terdaftar dan kuota positif, turnamen ditambahkan
//      di akhir list tanpa peserta. Mengembalikan true jika berhasil.
bool tambahTurnamen(List_Turnamen &L_turn, Infotype_Turnamen data) {
    bool sukses = false;
    if (data.kuota > 0 && findTurnamen(L_turn, data.idTurnamen) == nullptr) {
        insertLastTurnamen(L_turn, T);
        sukses = true;
    }
    return sukses;
}

// I.S. Data atlet, turnamen, relasi dan BST konsisten. ID atlet, ID turnamen dan poin yang diperoleh tersedia.
// F.S. Jika berhasil, relasi ditambahkan di awal list, hasil turnamen
//      diurutkan berdasarkan poin dan ID, lalu total poin dan BST diperbarui. Mengembalikan 1 jika berhasil, -1 jika atlet tidak ditemukan, -4 jika kuota penuh, atau -5 jika poin tidak valid.
int tambahRelasi(List_Atlet L_Atlet, List_Turnamen L_turn, List_Relasi &L_rel,
                 BinTree &rootBST, string idAtlet, string idTurnamen, Infotype_Relasi infoRel) {
    int status = 1;
    adrAtlet A = findAtlet(L_Atlet, idAtlet);
    adrTurnamen T = findTurnamen(L_turn, idTurnamen);

    if (A == nullptr) {
        status = -1; // ID Atlet tidak ditemukan
    } else if (T == nullptr) {
        status = -2; // ID Turnamen tidak ditemukan
    } else if (findRelasi(L_rel, idAtlet, idTurnamen) != nullptr) {
        status = -3; // Atlet sudah terdaftar di turnamen tersebut
    } else {
        int terisi = countAtletByTurnamen(L_rel, idTurnamen);
        if (terisi >= T->info.kuota) {
            status = -4; // Kuota turnamen penuh
        } else {
            adrRelasi R = createElmRelasi(A, T, infoRel);
            insertFirstRelasi(L_rel, R);
            updatePoinAtletAndBST(rootBST, A, infoRel.poinDidapat);
            status = 1;
        }
    }
    return status;
}

// ------------------------- HAPUS DATA (3 FUNGSI) -------------------------

// I.S. List atlet, relasi, hasil turnamen dan BST konsisten. ID atlet yang akan dihapus tersedia.
// F.S. Jika atlet ditemukan, semua keikutsertaannya, node BST dan elemen atlet dihapus. Mengembalikan true jika berhasil.
bool deleteAtlet(List_Atlet &L_Atlet, List_Relasi &L_rel, BinTree &rootBST, string idAtlet) {
    if (ditemukan) {
        adrRelasi R = L_rel.first;
        adrRelasi prev = nullptr;
        while (R != nullptr) {
            adrRelasi berikut = R->next;
            if (R->parent == A) {
                adrTurnamen T = R->child;
                HasilTurnamen *hasil = T->info.hasil;
                int sisa = 0;
                for (int i = 0; hasil != nullptr && i < T->info.kuota && hasil[i].atlet != nullptr; i++) {
                    if (hasil[i].atlet != A) {
                        hasil[sisa] = hasil[i];
                        sisa++;
                    }
                }
                if (sisa == 0) {
                    delete[] hasil;
                    T->info.hasil = nullptr;
                } else if (sisa < T->info.kuota) {
                    hasil[sisa] = {nullptr, 0};
                }
                if (prev == nullptr) {
                    L_rel.first = berikut;
                } else {
                    prev->next = berikut;
                }
                delete R;
            } else {
                prev = R;
            }
            R = berikut;
        }

        deleteBST(rootBST, A->info.totalPoin, idAtlet);
        if (prevA == nullptr) {
            L_Atlet.first = A->next;
        } else {
            prevA->next = A->next;
        }
        delete A;
    }
    return ditemukan;
}

// I.S. List turnamen, relasi, hasil turnamen dan BST konsisten.ID turnamen yang akan dihapus tersedia.
// F.S. Jika turnamen ditemukan, semua relasinya dihapus, poin peserta
//      dan BST diperbarui, lalu hasil dan elemen turnamen dibebaskan. Mengembalikan true jika berhasil.
bool deleteTurnamen(List_Turnamen &L_turn, List_Relasi &L_rel, BinTree &rootBST, string idTurnamen) {
    adrTurnamen T = L_turn.first;
    adrTurnamen prevT = nullptr;
    while (T != nullptr && T->info.idTurnamen != idTurnamen) {
        prevT = T;
        T = T->next;
    }

    bool ditemukan = (T != nullptr);
    if (ditemukan) {
        HasilTurnamen *hasil = T->info.hasil;
        for (int i = 0; hasil != nullptr && i < T->info.kuota && hasil[i].atlet != nullptr; i++) {
            updatePoinAtletAndBST(rootBST, hasil[i].atlet, -hasil[i].poinDidapat);
        }
        adrRelasi R = L_rel.first;
        adrRelasi prev = nullptr;
        while (R != nullptr) {
            adrRelasi berikut = R->next;
            if (R->child == T) {
                if (prev == nullptr) {
                    L_rel.first = berikut;
                } else {
                    prev->next = berikut;
                }
                delete R;
            } else {
                prev = R;
            }
            R = berikut;
        }

        if (prevT == nullptr) {
            L_turn.first = T->next;
        } else {
            prevT->next = T->next;
        }
        delete[] hasil;
        delete T;
    }
    return ditemukan;
}

// I.S. Setiap relasi mempunyai satu hasil pada turnamen yang diikuti. ID atlet dan ID turnamen tersedia.
// F.S. Jika ditemukan, relasi dan hasil peserta dihapus, urutan peserta
//      dirapatkan, lalu total poin atlet dan BST diperbarui. Mengembalikan true jika berhasil atau false jika tidak ditemukan.
bool deleteRelasi(List_Relasi &L_rel, BinTree &rootBST, string idAtlet, string idTurnamen) {
    while (R != nullptr && (R->parent->info.idAtlet != idAtlet || R->child->info.idTurnamen != idTurnamen)) {
        prev = R;
        R = R->next;
    }

    if (R != nullptr && R->child->info.hasil != nullptr) {
        adrTurnamen T = R->child;
        HasilTurnamen *hasil = T->info.hasil;
        int i = 0;
        while (i < T->info.kuota && hasil[i].atlet != nullptr &&
               hasil[i].atlet != R->parent) {
            i++;
        }
        if (i < T->info.kuota && hasil[i].atlet == R->parent) {
            updatePoinAtletAndBST(rootBST, R->parent, -hasil[i].poinDidapat);
            while (i + 1 < T->info.kuota && hasil[i + 1].atlet != nullptr) {
                hasil[i] = hasil[i + 1];
                i++;
            }
            hasil[i] = {nullptr, 0};
            if (hasil[0].atlet == nullptr) {
                delete[] hasil;
                T->info.hasil = nullptr;
            }
            if (prev == nullptr) {
                L_rel.first = R->next;
            } else {
                prev->next = R->next;
            }
            delete R;
            sukses = true;
        }
    }
    return sukses;
}

// I.S. List atlet mungkin kosong.
// F.S. Seluruh data atlet, termasuk umur dan total poin, ditampilkan. Jika list kosong, tampil pesan bahwa belum ada atlet.
void showAllAtlet(List_Atlet L_Atlet) {
    cout << "\n======================================================================\n";
    cout << "                           DAFTAR DATA ATLET\n";
    cout << "======================================================================\n";
    if (L_Atlet.first == nullptr) {
        cout << "Belum ada data atlet yang terdaftar." << endl;
    }
    int nomor = 1;
    for (adrAtlet A = L_Atlet.first; A != nullptr; A = A->next) {
        cout << nomor++ << ". [" << A->info.idAtlet << "] " << A->info.namaAtlet
             << " | Cabang: " << A->info.cabangOlahraga
             << " | Umur: " << A->info.umur
             << " | Total Poin: " << A->info.totalPoin << '\n';
    }
    cout << "======================================================================\n";
}

// I.S. List turnamen dan list relasi mungkin kosong.
// F.S. Data setiap turnamen ditampilkan beserta jumlah peserta dan
//      sisa kuota. Jika list kosong, tampil pesan bahwa belum ada turnamen.
void showAllTurnamen(List_Turnamen L_turn, List_Relasi L_rel) {
    cout << "\n======================================================================\n";
    cout << "                         DAFTAR DATA TURNAMEN\n";
    cout << "======================================================================\n";
    if (L_turn.first == nullptr) {
        cout << "Belum ada data turnamen yang terdaftar." << endl;
    }
    int nomor = 1;
    for (adrTurnamen T = L_turn.first; T != nullptr; T = T->next) {
        int terisi = 0;
        HasilTurnamen *hasil = T->info.hasil;
        while (L_rel.first != nullptr && hasil != nullptr && terisi < T->info.kuota && hasil[terisi].atlet != nullptr) {
            terisi++;
        }
        cout << nomor++ << ". [" << T->info.idTurnamen << "] " << T->info.namaTurnamen
             << " | Tingkat: " << T->info.tingkat
             << " | Peserta: " << terisi << "/" << T->info.kuota
             << " | Sisa Kuota: " << T->info.kuota - terisi << '\n';
    }
    cout << "======================================================================\n";
}

// I.S. List atlet dan list relasi mungkin kosong.
// F.S. Seluruh atlet ditampilkan beserta turnamen yang diikuti.
//      Atlet tanpa turnamen tetap ditampilkan.
void showAllAtletWithTurnamen(List_Atlet L_Atlet, List_Relasi L_rel) {
    cout << "\n--- DAFTAR ATLET DAN TURNAMEN YANG DIIKUTI ---\n";
    if (L_Atlet.first == nullptr) {
        cout << "Belum ada data atlet yang terdaftar." << endl;
    }
    while (L_Atlet.first != nullptr) {
        showTurnamenByAtlet(L_Atlet, L_rel, L_Atlet.first->info.idAtlet);
        L_Atlet.first = L_Atlet.first->next;
    }
}

// I.S. List atlet, relasi dan hasil setiap turnamen konsisten. ID atlet yang dicari tersedia.
// F.S. Jika atlet ditemukan, data atlet serta peringkat dan poin pada setiap turnamen yang diikuti ditampilkan.
void showTurnamenByAtlet(List_Atlet L_Atlet, List_Relasi L_rel, string idAtlet) {
    adrAtlet A = findAtlet(L_Atlet, idAtlet);
    if (A == nullptr) {
        cout << "Atlet dengan ID '" << idAtlet << "' tidak ditemukan." << endl;
    } else {
        cout << "\n[" << A->info.idAtlet << "] " << A->info.namaAtlet
             << " | Cabang: " << A->info.cabangOlahraga
             << " | Total Poin: " << A->info.totalPoin << endl;

        if (countTurnamenByAtlet(L_rel, idAtlet) == 0) {
            cout << "Belum mengikuti turnamen." << endl;
        } else {
            adrRelasi R = L_rel.first;
            while (R != nullptr) {
                if (R->parent == A) {
                    adrTurnamen T = R->child;
                    int jumlah = countAtletByTurnamen(L_rel, T->info.idTurnamen);
                    int i = 0;
                    while (i < jumlah && T->info.hasil[i].atlet != A) {
                        i++;
                    }
                    if (i < jumlah) {
                        cout << "   [" << T->info.idTurnamen << "] " << T->info.namaTurnamen
                             << " | Tingkat: " << T->info.tingkat
                             << " | Peringkat: " << i + 1
                             << " | Poin: " << T->info.hasil[i].poinDidapat << endl;
                    }
                }
                R = R->next;
            }
        }
    }
}

// I.S. List turnamen, relasi dan hasil setiap turnamen konsisten. ID turnamen yang dicari tersedia.
// F.S. Jika turnamen ditemukan, peserta ditampilkan menurut peringkat.
//      Poin tertinggi berada di urutan pertama. Jika seri, ID terkecil secara urutan teks didahulukan.
void showAtletByTurnamen(List_Turnamen L_turn, List_Relasi L_rel, string idTurnamen) {
    adrTurnamen T = findTurnamen(L_turn, idTurnamen);
    if (T == nullptr) {
        cout << "Turnamen dengan ID '" << idTurnamen << "' tidak ditemukan." << endl;
    } else {
        int jumlah = countAtletByTurnamen(L_rel, idTurnamen);
        cout << "\nDaftar peserta turnamen: " << T->info.namaTurnamen
             << " (" << T->info.idTurnamen << ")"
             << " | Peserta: " << jumlah << "/" << T->info.kuota << endl;

        if (jumlah == 0) {
            cout << "Belum ada atlet yang mendaftar pada turnamen ini." << endl;
        } else {
            for (int i = 0; i < jumlah; i++) {
                adrAtlet A = T->info.hasil[i].atlet;
                cout << "Peringkat: " << i + 1
                     << " | [" << A->info.idAtlet << "] " << A->info.namaAtlet
                     << " | Cabang: " << A->info.cabangOlahraga
                     << " | Poin: " << T->info.hasil[i].poinDidapat << endl;
            }
        }
    }
}

// I.S. BST boleh kosong, terurut berdasarkan total poin lalu ID.
// F.S. Klasemen tampil dari poin tertinggi, ID terkecil lebih dahulu saat seri. Jika diminta, ketiga traversal tampil. Isi BST tetap.
void showKlasemen(BinTree rootBST) {
    cout << "\n--- KLASEMEN POIN ATLET ---\n";
    if (rootBST == nullptr) {
        cout << "Belum ada data atlet.\n";
        return;
    }

    int peringkat = 1;
    adrBST batas = rootBST;
    while (batas->right != nullptr) {
        batas = batas->right;
    }

    while (batas != nullptr) {
        adrBST terakhir = nullptr;
        poinBawah = nullptr;

        while (terakhir != batas) {
            adrBST P = rootBST;
            calon = nullptr;

            while (P != nullptr) {
                if (P->info.totalPoin < batas->info.totalPoin ||
                    (terakhir != nullptr && compareBST(P->info, terakhir->info) <= 0)) {
                    if (terakhir == nullptr) {
                        poinBawah = P;
                    }
                    P = P->right;
                } else {
                    calon = P;
                    P = P->left;
                }
            }

            cout << peringkat++ << ". " << calon->info.idAtlet
                 << " | " << calon->info.namaAtlet
                 << " | " << calon->info.totalPoin << " poin\n";

            terakhir = calon;
        }
        batas = poinBawah;
    }

    char detail = 'n';
    cout << "\nTampilkan laporan teknis (y/n)? ";
    cin >> detail;

    if (detail == 'y' || detail == 'Y') {
        cout << "\nPre-order  : "; preOrderBST(rootBST);
        cout << "\nIn-order   : "; inOrderBST(rootBST);
        cout << "\nPost-order : "; postOrderBST(rootBST);
        cout << endl;
    }
}

// I.S. Judul aplikasi tersedia.
// F.S. Judul, pilihan menu dan permintaan masukan ditampilkan.
void tampilkanMenu(string judul) {
    cout << "\n=============================================================\n";
    cout << "       " << judul << endl;
    cout << "=============================================================\n";
    cout << "1.  Tambah Data Atlet Baru\n";
    cout << "2.  Tambah Data Turnamen Baru\n";
    cout << "3.  Daftarkan Atlet ke Turnamen\n";
    cout << "4.  Tampilkan Seluruh Data Atlet\n";
    cout << "5.  Tampilkan Seluruh Data Turnamen\n";
    cout << "6.  Tampilkan Seluruh Atlet Beserta Turnamen yang Diikuti\n";
    cout << "7.  Cari Turnamen Berdasarkan ID Atlet\n";
    cout << "8.  Cari Atlet Peserta Berdasarkan ID Turnamen\n";
    cout << "9.  Batalkan Keikutsertaan Atlet di Turnamen\n";
    cout << "10. Hapus Data Atlet\n";
    cout << "11. Hapus Data Turnamen\n";
    cout << "12. Tampilkan Klasemen Poin Atlet\n";
    cout << "13. Cari Atlet Berdasarkan Total Poin dan ID\n";
    cout << "0.  Keluar Program\n";
    cout << "=============================================================\n";
    cout << "Pilih menu (0-13): ";
}

// I.S. Ketiga list dan BST sudah diinisialisasi.
// F.S. Jika semuanya kosong, tiga atlet dengan total poin nol dimasukkan
//      ke list atlet dan BST, serta tiga turnamen ke list turnamen.
//      List relasi tetap kosong. Jika sudah ada data, tidak ada perubahan.
void initDataDummy(List_Atlet &L_Atlet, List_Turnamen &L_Turnamen,
                   List_Relasi &L_Relasi, BinTree &rootBST) {
    if (L_Atlet.first == nullptr && L_Turnamen.first == nullptr &&
        L_Relasi.first == nullptr && rootBST == nullptr) {
        Infotype_Atlet a1 = {"A01", "Budi Santoso", "Futsal", 20, 0};
        Infotype_Atlet a2 = {"A02", "Siti Rahma", "Badminton", 19, 0};
        Infotype_Atlet a3 = {"A03", "Rizky Pratama", "Basket", 21, 0};

        tambahAtlet(L_Atlet, rootBST, a1);
        tambahAtlet(L_Atlet, rootBST, a2);
        tambahAtlet(L_Atlet, rootBST, a3);

        Infotype_Turnamen t1 = {"T01", "Piala Rektor Cup", "Kampus", 4, nullptr};
        Infotype_Turnamen t2 = {"T02", "Bandung Open", "Regional", 2, nullptr};
        Infotype_Turnamen t3 = {"T03", "PON Nasional", "Nasional", 5, nullptr};

        tambahTurnamen(L_Turnamen, t1);
        tambahTurnamen(L_Turnamen, t2);
        tambahTurnamen(L_Turnamen, t3);
    }
}
