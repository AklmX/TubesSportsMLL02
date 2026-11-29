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

void createListAtlet(List_Atlet &L) {
    L.first = nullptr;
}

adrAtlet createElmAtlet(Infotype_Atlet data) {
    adrAtlet P = new Elm_Atlet;
    P->info = data;
    P->next = nullptr;
    return P;
}

void insertFirstAtlet(List_Atlet &L, adrAtlet P) {
    if (P != nullptr) {
        P->next = L.first;
        L.first = P;
    }
}

void insertLastAtlet(List_Atlet &L, adrAtlet P) {
    if (P != nullptr) {
        if (L.first == nullptr) {
            L.first = P;
        } else {
            adrAtlet Q = L.first;
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = P;
        }
    }
}

void insertAfterAtlet(List_Atlet &L, adrAtlet Prec, adrAtlet P) {
    if (L.first != nullptr && Prec != nullptr && P != nullptr) {
        P->next = Prec->next;
        Prec->next = P;
    }
}

void deleteFirstAtlet(List_Atlet &L, adrAtlet &P) {
    P = nullptr;
    if (L.first != nullptr) {
        P = L.first;
        L.first = L.first->next;
        P->next = nullptr;
    }
}

void deleteLastAtlet(List_Atlet &L, adrAtlet &P) {
    P = nullptr;
    if (L.first != nullptr) {
        if (L.first->next == nullptr) {
            P = L.first;
            L.first = nullptr;
        } else {
            adrAtlet Q = L.first;
            while (Q->next->next != nullptr) {
                Q = Q->next;
            }
            P = Q->next;
            Q->next = nullptr;
        }
    }
}

void deleteAfterAtlet(List_Atlet &L, adrAtlet Prec, adrAtlet &P) {
    P = nullptr;
    if (L.first != nullptr && Prec != nullptr && Prec->next != nullptr) {
        P = Prec->next;
        Prec->next = P->next;
        P->next = nullptr;
    }
}

adrAtlet findAtlet(List_Atlet L, string idAtlet) {
    adrAtlet P = L.first;
    adrAtlet hasil = nullptr;
    bool found = false;
    while (P != nullptr && !found) {
        if (P->info.idAtlet == idAtlet) {
            hasil = P;
            found = true;
        } else {
            P = P->next;
        }
    }
    return hasil;
}

void createListTurnamen(List_Turnamen &L) {
    L.first = nullptr;
}

adrTurnamen createElmTurnamen(Infotype_Turnamen data) {
    adrTurnamen P = new Elm_Turnamen;
    P->info = data;
    P->next = nullptr;
    return P;
}

void insertFirstTurnamen(List_Turnamen &L, adrTurnamen P) {
    if (P != nullptr) {
        P->next = L.first;
        L.first = P;
    }
}

void insertLastTurnamen(List_Turnamen &L, adrTurnamen P) {
    if (P != nullptr) {
        if (L.first == nullptr) {
            L.first = P;
        } else {
            adrTurnamen Q = L.first;
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = P;
        }
    }
}

void insertAfterTurnamen(List_Turnamen &L, adrTurnamen Prec, adrTurnamen P) {
    if (L.first != nullptr && Prec != nullptr && P != nullptr) {
        P->next = Prec->next;
        Prec->next = P;
    }
}

void deleteFirstTurnamen(List_Turnamen &L, adrTurnamen &P) {
    P = nullptr;
    if (L.first != nullptr) {
        P = L.first;
        L.first = L.first->next;
        P->next = nullptr;
    }
}

void deleteLastTurnamen(List_Turnamen &L, adrTurnamen &P) {
    P = nullptr;
    if (L.first != nullptr) {
        if (L.first->next == nullptr) {
            P = L.first;
            L.first = nullptr;
        } else {
            adrTurnamen Q = L.first;
            while (Q->next->next != nullptr) {
                Q = Q->next;
            }
            P = Q->next;
            Q->next = nullptr;
        }
    }
}

void deleteAfterTurnamen(List_Turnamen &L, adrTurnamen Prec, adrTurnamen &P) {
    P = nullptr;
    if (L.first != nullptr && Prec != nullptr && Prec->next != nullptr) {
        P = Prec->next;
        Prec->next = P->next;
        P->next = nullptr;
    }
}

adrTurnamen findTurnamen(List_Turnamen L, string idTurnamen) {
    adrTurnamen P = L.first;
    adrTurnamen hasil = nullptr;
    bool found = false;
    while (P != nullptr && !found) {
        if (P->info.idTurnamen == idTurnamen) {
            hasil = P;
            found = true;
        } else {
            P = P->next;
        }
    }
    return hasil;
}

void createListRelasi(List_Relasi &L) {
    L.first = nullptr;
}

adrRelasi createElmRelasi(adrAtlet parent, adrTurnamen child, Infotype_Relasi data) {
    adrRelasi P = new Elm_Relasi;
    P->parent = parent;
    P->child = child;
    P->info = data;
    P->next = nullptr;
    return P;
}

void insertFirstRelasi(List_Relasi &L, adrRelasi P) {
    if (P != nullptr) {
        P->next = L.first;
        L.first = P;
    }
}

void insertLastRelasi(List_Relasi &L, adrRelasi P) {
    if (P != nullptr) {
        if (L.first == nullptr) {
            L.first = P;
        } else {
            adrRelasi Q = L.first;
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = P;
        }
    }
}

void insertAfterRelasi(List_Relasi &L, adrRelasi Prec, adrRelasi P) {
    if (L.first != nullptr && Prec != nullptr && P != nullptr) {
        P->next = Prec->next;
        Prec->next = P;
    }
}

void deleteFirstRelasi(List_Relasi &L, adrRelasi &P) {
    P = nullptr;
    if (L.first != nullptr) {
        P = L.first;
        L.first = L.first->next;
        P->next = nullptr;
    }
}

void deleteLastRelasi(List_Relasi &L, adrRelasi &P) {
    P = nullptr;
    if (L.first != nullptr) {
        if (L.first->next == nullptr) {
            P = L.first;
            L.first = nullptr;
        } else {
            adrRelasi Q = L.first;
            while (Q->next->next != nullptr) {
                Q = Q->next;
            }
            P = Q->next;
            Q->next = nullptr;
        }
    }
}

void deleteAfterRelasi(List_Relasi &L, adrRelasi Prec, adrRelasi &P) {
    P = nullptr;
    if (L.first != nullptr && Prec != nullptr && Prec->next != nullptr) {
        P = Prec->next;
        Prec->next = P->next;
        P->next = nullptr;
    }
}

adrRelasi findRelasi(List_Relasi L, string idAtlet, string idTurnamen) {
    adrRelasi R = L.first;
    adrRelasi hasil = nullptr;
    bool found = false;
    while (R != nullptr && !found) {
        if (R->parent != nullptr && R->child != nullptr) {
            if (R->parent->info.idAtlet == idAtlet && R->child->info.idTurnamen == idTurnamen) {
                hasil = R;
                found = true;
            } else {
                R = R->next;
            }
        } else {
            R = R->next;
        }
    }
    return hasil;
}

int countAtletByTurnamen(List_Relasi L, string idTurnamen) {
    int jumlah = 0;
    adrRelasi R = L.first;
    while (R != nullptr) {
        if (R->child != nullptr && R->child->info.idTurnamen == idTurnamen) {
            jumlah = jumlah + 1;
        }
        R = R->next;
    }
    return jumlah;
}

int countTurnamenByAtlet(List_Relasi L, string idAtlet) {
    int jumlah = 0;
    adrRelasi R = L.first;
    while (R != nullptr) {
        if (R->parent != nullptr && R->parent->info.idAtlet == idAtlet) {
            jumlah = jumlah + 1;
        }
        R = R->next;
    }
    return jumlah;
}

void createTree(BinTree &root) {
    root = nullptr;
}

adrBST createNodeBST(Infotype_BST data) {
    adrBST P = new Node_BST;
    P->info = data;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

int compareBST(Infotype_BST A, Infotype_BST B) {
    int hasil = 0;
    if (A.totalPoin < B.totalPoin) {
        hasil = -1;
    } else if (A.totalPoin > B.totalPoin) {
        hasil = 1;
    } else {
        if (A.idAtlet < B.idAtlet) {
            hasil = -1;
        } else if (A.idAtlet > B.idAtlet) {
            hasil = 1;
        } else {
            hasil = 0;
        }
    }
    return hasil;
}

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
            }
        }
    }
}

adrBST findNodeBST(BinTree root, int totalPoin, string idAtlet) {
    adrBST hasil = nullptr;
    if (root != nullptr) {
        Infotype_BST target;
        target.totalPoin = totalPoin;
        target.idAtlet = idAtlet;
        target.namaAtlet = "";
        int cmp = compareBST(target, root->info);
        if (cmp == 0) {
            hasil = root;
        } else if (cmp < 0) {
            hasil = findNodeBST(root->left, totalPoin, idAtlet);
        } else {
            hasil = findNodeBST(root->right, totalPoin, idAtlet);
        }
    }
    return hasil;
}

adrBST findMinBST(BinTree root) {
    adrBST curr = root;
    if (curr != nullptr) {
        while (curr->left != nullptr) {
            curr = curr->left;
        }
    }
    return curr;
}

void deleteBST(BinTree &root, int totalPoin, string idAtlet) {
    if (root != nullptr) {
        Infotype_BST target;
        target.totalPoin = totalPoin;
        target.idAtlet = idAtlet;
        target.namaAtlet = "";
        int cmp = compareBST(target, root->info);
        if (cmp < 0) {
            deleteBST(root->left, totalPoin, idAtlet);
        } else if (cmp > 0) {
            deleteBST(root->right, totalPoin, idAtlet);
        } else {
            if (root->left == nullptr && root->right == nullptr) {
                delete root;
                root = nullptr;
            } else if (root->left == nullptr) {
                adrBST temp = root;
                root = root->right;
                delete temp;
            } else if (root->right == nullptr) {
                adrBST temp = root;
                root = root->left;
                delete temp;
            } else {
                adrBST successor = findMinBST(root->right);
                root->info = successor->info;
                deleteBST(root->right, successor->info.totalPoin, successor->info.idAtlet);
            }
        }
    }
}

void updatePoinAtletAndBST(BinTree &root, adrAtlet A, int deltaPoin) {
    if (A != nullptr) {
        deleteBST(root, A->info.totalPoin, A->info.idAtlet);
        A->info.totalPoin = A->info.totalPoin + deltaPoin;
        if (A->info.totalPoin < 0) {
            A->info.totalPoin = 0;
        }
        Infotype_BST dataBaru;
        dataBaru.idAtlet = A->info.idAtlet;
        dataBaru.namaAtlet = A->info.namaAtlet;
        dataBaru.totalPoin = A->info.totalPoin;
        adrBST nodeBaru = createNodeBST(dataBaru);
        insertBST(root, nodeBaru);
    }
}

void inOrderBST(BinTree root) {
    if (root != nullptr) {
        inOrderBST(root->left);
        cout << formatKolom(root->info.idAtlet, 8) << "| "
             << formatKolom(root->info.namaAtlet, 24) << "| "
             << formatKolom(to_string(root->info.totalPoin), 12) << endl;
        inOrderBST(root->right);
    }
}

void preOrderBST(BinTree root) {
    if (root != nullptr) {
        cout << "[" << root->info.idAtlet << " | " << root->info.namaAtlet
             << " | Poin: " << root->info.totalPoin << "] ";
        preOrderBST(root->left);
        preOrderBST(root->right);
    }
}

void postOrderBST(BinTree root) {
    if (root != nullptr) {
        postOrderBST(root->left);
        postOrderBST(root->right);
        cout << "[" << root->info.idAtlet << " | " << root->info.namaAtlet
             << " | Poin: " << root->info.totalPoin << "] ";
    }
}

bool tambahAtlet(List_Atlet &L_Atlet, BinTree &rootBST, Infotype_Atlet data) {
    bool sukses = false;
    if (findAtlet(L_Atlet, data.idAtlet) == nullptr) {
        data.totalPoin = 0;
        adrAtlet P = createElmAtlet(data);
        insertFirstAtlet(L_Atlet, P);

        Infotype_BST dataBST;
        dataBST.idAtlet = data.idAtlet;
        dataBST.namaAtlet = data.namaAtlet;
        dataBST.totalPoin = 0;
        adrBST nodeBST = createNodeBST(dataBST);
        insertBST(rootBST, nodeBST);
        sukses = true;
    }
    return sukses;
}

bool tambahAtletAfter(List_Atlet &L_Atlet, BinTree &rootBST, string idPrec, Infotype_Atlet data) {
    bool sukses = false;
    adrAtlet Prec = findAtlet(L_Atlet, idPrec);
    if (Prec != nullptr && findAtlet(L_Atlet, data.idAtlet) == nullptr) {
        data.totalPoin = 0;
        adrAtlet P = createElmAtlet(data);
        insertAfterAtlet(L_Atlet, Prec, P);

        Infotype_BST dataBST;
        dataBST.idAtlet = data.idAtlet;
        dataBST.namaAtlet = data.namaAtlet;
        dataBST.totalPoin = 0;
        adrBST nodeBST = createNodeBST(dataBST);
        insertBST(rootBST, nodeBST);
        sukses = true;
    }
    return sukses;
}

bool tambahTurnamen(List_Turnamen &L_Turnamen, Infotype_Turnamen data) {
    bool sukses = false;
    if (findTurnamen(L_Turnamen, data.idTurnamen) == nullptr) {
        adrTurnamen P = createElmTurnamen(data);
        insertLastTurnamen(L_Turnamen, P);
        sukses = true;
    }
    return sukses;
}

bool tambahTurnamenAfter(List_Turnamen &L_Turnamen, string idPrec, Infotype_Turnamen data) {
    bool sukses = false;
    adrTurnamen Prec = findTurnamen(L_Turnamen, idPrec);
    if (Prec != nullptr && findTurnamen(L_Turnamen, data.idTurnamen) == nullptr) {
        adrTurnamen P = createElmTurnamen(data);
        insertAfterTurnamen(L_Turnamen, Prec, P);
        sukses = true;
    }
    return sukses;
}

int tambahRelasi(List_Atlet L_Atlet, List_Turnamen L_Turnamen, List_Relasi &L_Relasi, BinTree &rootBST, string idAtlet, string idTurnamen, Infotype_Relasi infoRel) {
    int status = 1;
    adrAtlet A = findAtlet(L_Atlet, idAtlet);
    adrTurnamen T = findTurnamen(L_Turnamen, idTurnamen);
    if (A == nullptr) {
        status = -1;
    } else if (T == nullptr) {
        status = -2;
    } else if (findRelasi(L_Relasi, idAtlet, idTurnamen) != nullptr) {
        status = -3;
    } else {
        int terisi = countAtletByTurnamen(L_Relasi, idTurnamen);
        if (terisi >= T->info.kuota) {
            status = -4;
        } else {
            adrRelasi R = createElmRelasi(A, T, infoRel);
            insertLastRelasi(L_Relasi, R);
            updatePoinAtletAndBST(rootBST, A, infoRel.poinDidapat);
            status = 1;
        }
    }
    return status;
}

void deleteAllRelasiByAtlet(List_Relasi &L_Relasi, string idAtlet) {
    adrRelasi curr = L_Relasi.first;
    adrRelasi prev = nullptr;
    adrRelasi hapus = nullptr;
    while (curr != nullptr) {
        if (curr->parent != nullptr && curr->parent->info.idAtlet == idAtlet) {
            if (prev == nullptr) {
                deleteFirstRelasi(L_Relasi, hapus);
                curr = L_Relasi.first;
            } else if (curr->next == nullptr) {
                deleteLastRelasi(L_Relasi, hapus);
                curr = nullptr;
            } else {
                deleteAfterRelasi(L_Relasi, prev, hapus);
                curr = prev->next;
            }
            delete hapus;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}

void deleteAllRelasiByTurnamen(List_Relasi &L_Relasi, BinTree &rootBST, string idTurnamen) {
    adrRelasi curr = L_Relasi.first;
    adrRelasi prev = nullptr;
    adrRelasi hapus = nullptr;
    while (curr != nullptr) {
        if (curr->child != nullptr && curr->child->info.idTurnamen == idTurnamen) {
            if (curr->parent != nullptr) {
                updatePoinAtletAndBST(rootBST, curr->parent, -curr->info.poinDidapat);
            }
            if (prev == nullptr) {
                deleteFirstRelasi(L_Relasi, hapus);
                curr = L_Relasi.first;
            } else if (curr->next == nullptr) {
                deleteLastRelasi(L_Relasi, hapus);
                curr = nullptr;
            } else {
                deleteAfterRelasi(L_Relasi, prev, hapus);
                curr = prev->next;
            }
            delete hapus;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}

bool deleteAtletByID(List_Atlet &L_Atlet, List_Relasi &L_Relasi, BinTree &rootBST, string idAtlet) {
    bool sukses = false;
    adrAtlet curr = L_Atlet.first;
    adrAtlet prev = nullptr;
    bool found = false;
    while (curr != nullptr && !found) {
        if (curr->info.idAtlet == idAtlet) {
            found = true;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
    if (found && curr != nullptr) {
        deleteAllRelasiByAtlet(L_Relasi, idAtlet);
        deleteBST(rootBST, curr->info.totalPoin, curr->info.idAtlet);
        adrAtlet hapus = nullptr;
        if (prev == nullptr) {
            deleteFirstAtlet(L_Atlet, hapus);
        } else if (curr->next == nullptr) {
            deleteLastAtlet(L_Atlet, hapus);
        } else {
            deleteAfterAtlet(L_Atlet, prev, hapus);
        }
        delete hapus;
        sukses = true;
    }
    return sukses;
}

bool deleteTurnamenByID(List_Turnamen &L_Turnamen, List_Relasi &L_Relasi, BinTree &rootBST, string idTurnamen) {
    bool sukses = false;
    adrTurnamen curr = L_Turnamen.first;
    adrTurnamen prev = nullptr;
    bool found = false;
    while (curr != nullptr && !found) {
        if (curr->info.idTurnamen == idTurnamen) {
            found = true;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
    if (found && curr != nullptr) {
        deleteAllRelasiByTurnamen(L_Relasi, rootBST, idTurnamen);
        adrTurnamen hapus = nullptr;
        if (prev == nullptr) {
            deleteFirstTurnamen(L_Turnamen, hapus);
        } else if (curr->next == nullptr) {
            deleteLastTurnamen(L_Turnamen, hapus);
        } else {
            deleteAfterTurnamen(L_Turnamen, prev, hapus);
        }
        delete hapus;
        sukses = true;
    }
    return sukses;
}

bool deleteRelasi(List_Relasi &L_Relasi, BinTree &rootBST, string idAtlet, string idTurnamen) {
    bool sukses = false;
    adrRelasi curr = L_Relasi.first;
    adrRelasi prev = nullptr;
    bool found = false;
    while (curr != nullptr && !found) {
        if (curr->parent != nullptr && curr->child != nullptr) {
            if (curr->parent->info.idAtlet == idAtlet && curr->child->info.idTurnamen == idTurnamen) {
                found = true;
            } else {
                prev = curr;
                curr = curr->next;
            }
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
    if (found && curr != nullptr) {
        updatePoinAtletAndBST(rootBST, curr->parent, -curr->info.poinDidapat);
        adrRelasi hapus = nullptr;
        if (prev == nullptr) {
            deleteFirstRelasi(L_Relasi, hapus);
        } else if (curr->next == nullptr) {
            deleteLastRelasi(L_Relasi, hapus);
        } else {
            deleteAfterRelasi(L_Relasi, prev, hapus);
        }
        delete hapus;
        sukses = true;
    }
    return sukses;
}

void showAllAtlet(List_Atlet L_Atlet) {
    cout << "\n---------------------------------------------------------------------------\n";
    cout << formatKolom("ID", 8) << "| "
         << formatKolom("Nama Atlet", 24) << "| "
         << formatKolom("Cabang", 16) << "| "
         << formatKolom("Umur", 6) << "| "
         << formatKolom("Total Poin", 12) << endl;
    cout << "---------------------------------------------------------------------------\n";
    if (L_Atlet.first == nullptr) {
        cout << "Belum ada data atlet yang terdaftar." << endl;
    } else {
        adrAtlet P = L_Atlet.first;
        while (P != nullptr) {
            cout << formatKolom(P->info.idAtlet, 8) << "| "
                 << formatKolom(P->info.namaAtlet, 24) << "| "
                 << formatKolom(P->info.cabangOlahraga, 16) << "| "
                 << formatKolom(to_string(P->info.umur), 6) << "| "
                 << formatKolom(to_string(P->info.totalPoin), 12) << endl;
            P = P->next;
        }
    }
    cout << "---------------------------------------------------------------------------\n";
}

void showAllTurnamen(List_Turnamen L_Turnamen, List_Relasi L_Relasi) {
    cout << "\n--------------------------------------------------------------------------------\n";
    cout << formatKolom("ID", 8) << "| "
         << formatKolom("Nama Turnamen", 26) << "| "
         << formatKolom("Tingkat", 14) << "| "
         << formatKolom("Peserta", 10) << "| "
         << formatKolom("Sisa Kuota", 12) << endl;
    cout << "--------------------------------------------------------------------------------\n";
    if (L_Turnamen.first == nullptr) {
        cout << "Belum ada data turnamen yang terdaftar." << endl;
    } else {
        adrTurnamen P = L_Turnamen.first;
        while (P != nullptr) {
            int terisi = countAtletByTurnamen(L_Relasi, P->info.idTurnamen);
            int sisa = P->info.kuota - terisi;
            string infoPeserta = to_string(terisi) + "/" + to_string(P->info.kuota);
            cout << formatKolom(P->info.idTurnamen, 8) << "| "
                 << formatKolom(P->info.namaTurnamen, 26) << "| "
                 << formatKolom(P->info.tingkat, 14) << "| "
                 << formatKolom(infoPeserta, 10) << "| "
                 << formatKolom(to_string(sisa), 12) << endl;
            P = P->next;
        }
    }
    cout << "--------------------------------------------------------------------------------\n";
}

void showAllAtletWithTurnamen(List_Atlet L_Atlet, List_Relasi L_Relasi) {
    cout << "\n================================================================================\n";
    cout << "                 DAFTAR ATLET BESERTA TURNAMEN YANG DIIKUTI\n";
    cout << "================================================================================\n";
    if (L_Atlet.first == nullptr) {
        cout << "Belum ada data atlet yang terdaftar." << endl;
    } else {
        adrAtlet A = L_Atlet.first;
        while (A != nullptr) {
            cout << "[" << A->info.idAtlet << "] " << A->info.namaAtlet
                 << " | Cabang: " << A->info.cabangOlahraga
                 << " | Total Poin: " << A->info.totalPoin << endl;

            adrRelasi R = L_Relasi.first;
            int hitung = 0;
            while (R != nullptr) {
                if (R->parent == A && R->child != nullptr) {
                    hitung = hitung + 1;
                    cout << "   " << hitung << ". "
                         << formatKolom("[" + R->child->info.idTurnamen + "] " + R->child->info.namaTurnamen, 32)
                         << " | Tingkat: " << formatKolom(R->child->info.tingkat, 12)
                         << " | Peringkat: " << formatKolom(to_string(R->info.peringkat), 4)
                         << " | Poin: +" << R->info.poinDidapat << endl;
                }
                R = R->next;
            }
            if (hitung == 0) {
                cout << "   (Belum mengikuti turnamen apapun)" << endl;
            }
            cout << "--------------------------------------------------------------------------------\n";
            A = A->next;
        }
    }
}

void showTurnamenByAtlet(List_Atlet LAtlet, List_Relasi LRelasi, string idAtlet) {
    adrAtlet A = findAtlet(LAtlet, idAtlet);
    if (A == nullptr) {
        cout << "Atlet dengan ID '" << idAtlet << "' tidak ditemukan." << endl;
    } else {
        cout << "\nTurnamen yang diikuti oleh " << A->info.namaAtlet
             << " (" << A->info.idAtlet << "):" << endl;
        cout << "--------------------------------------------------------------------------------\n";
        adrRelasi R = LRelasi.first;
        int nomor = 0;
        while (R != nullptr) {
            if (R->parent == A && R->child != nullptr) {
                nomor = nomor + 1;
                cout << nomor << ". "
                     << formatKolom("[" + R->child->info.idTurnamen + "] " + R->child->info.namaTurnamen, 32)
                     << " | Tingkat: " << formatKolom(R->child->info.tingkat, 12)
                     << " | Peringkat: " << formatKolom(to_string(R->info.peringkat), 4)
                     << " | Poin: +" << R->info.poinDidapat << endl;
            }
            R = R->next;
        }
        if (nomor == 0) {
            cout << "Atlet ini belum terdaftar di turnamen manapun." << endl;
        }
        cout << "--------------------------------------------------------------------------------\n";
    }
}

void showAtletByTurnamen(List_Turnamen L_Turnamen, List_Relasi L_Relasi, string idTurnamen) {
    adrTurnamen T = findTurnamen(L_Turnamen, idTurnamen);
    if (T == nullptr) {
        cout << "Turnamen dengan ID '" << idTurnamen << "' tidak ditemukan." << endl;
    } else {
        int terisi = countAtletByTurnamen(L_Relasi, idTurnamen);
        cout << "\nDaftar Peserta Turnamen: " << T -> info.namaTurnamen
             << " (" << T->info.idTurnamen << ") - Kuota: "
             << terisi << "/" << T -> info.kuota << endl;
        cout << "--------------------------------------------------------------------------------\n";
        adrRelasi R = L_Relasi.first;
        int nomor = 0;
        while (R != nullptr) {
            if (R->child == T && R->parent != nullptr) {
                nomor = nomor + 1;
                cout << nomor << ". "
                     << formatKolom("[" + R->parent->info.idAtlet + "] " + R->parent->info.namaAtlet, 30)
                     << " | Cabang: " << formatKolom(R->parent->info.cabangOlahraga, 14)
                     << " | Peringkat: " << formatKolom(to_string(R->info.peringkat), 4)
                     << " | Poin: +" << R->info.poinDidapat << endl;
            }
            R = R->next;
        }
        if (nomor == 0) {
            cout << "Belum ada atlet yang mendaftar pada turnamen ini." << endl;
        }
        cout << "--------------------------------------------------------------------------------\n";
    }
}

void showStatistikKlub(List_Atlet L_Atlet, List_Turnamen L_Turnamen, List_Relasi L_Relasi) {
    int totalAtlet = 0;
    int totalTurnamen = 0;
    int totalRelasi = 0;

    adrAtlet A = L_Atlet.first;
    adrAtlet atletTeraktif = nullptr;
    int maxTurnamen = -1;

    while (A != nullptr) {
        totalAtlet = totalAtlet + 1;
        int jmlT = countTurnamenByAtlet(L_Relasi, A->info.idAtlet);
        if (jmlT > maxTurnamen) {
            maxTurnamen = jmlT;
            atletTeraktif = A;
        }
        A = A -> next;
    }

    adrTurnamen T = L_Turnamen.first;
    adrTurnamen turnamenTeramai = nullptr;
    int maxAtlet = -1;

    while (T != nullptr) {
        totalTurnamen = totalTurnamen + 1;
        int jmlA = countAtletByTurnamen(L_Relasi, T->info.idTurnamen);
        if (jmlA > maxAtlet) {
            maxAtlet = jmlA;
            turnamenTeramai = T;
        }
        T = T->next;
    }

    adrRelasi R = L_Relasi.first;
    while (R != nullptr) {
        totalRelasi = totalRelasi + 1;
        R = R->next;
    }

    cout << "\n===========================================================================\n";
    cout << "                       STATISTIK SPORTS CLUB\n";
    cout << "===========================================================================\n";
    cout << "Total Atlet Terdaftar      : " << totalAtlet << " atlet" << endl;
    cout << "Total Turnamen Terdaftar   : " << totalTurnamen << " turnamen" << endl;
    cout << "Total Partisipasi (Relasi) : " << totalRelasi << " partisipasi" << endl;

    if (atletTeraktif != nullptr && maxTurnamen > 0) {
        cout << "Atlet Paling Aktif         : " << atletTeraktif->info.namaAtlet
             << " (" << atletTeraktif->info.idAtlet << ") - "
             << maxTurnamen << " turnamen" << endl;
    } else {
        cout << "Atlet Paling Aktif         : -" << endl;
    }

    if (turnamenTeramai != nullptr && maxAtlet > 0) {
        cout << "Turnamen Paling Diminati   : " << turnamenTeramai->info.namaTurnamen
             << " (" << turnamenTeramai->info.idTurnamen << ") - "
             << maxAtlet << " peserta" << endl;
    } else {
        cout << "Turnamen Paling Diminati   : -" << endl;
    }
    cout << "===========================================================================\n";
}

void tampilkanMenu() {
    cout << "\n=============================================================\n";
    cout << "       SPORTS CLUB AND TOURNAMENT MANAGEMENT SYSTEM\n";
    cout << "           Multi Linked-List (MLL-02) & Binary Search Tree\n";
    cout << "=============================================================\n";
    cout << "1.  Tambah Data Atlet Baru (Insert First - Parent)\n";
    cout << "2.  Sisipkan Data Atlet Setelah ID Tertentu (Insert After - Parent)\n";
    cout << "3.  Tambah Data Turnamen Baru (Insert Last - Child)\n";
    cout << "4.  Sisipkan Data Turnamen Setelah ID Tertentu (Insert After - Child)\n";
    cout << "5.  Daftarkan Atlet ke Turnamen / Tambah Relasi (Insert Last)\n";
    cout << "6.  Tampilkan Semua Data Atlet\n";
    cout << "7.  Tampilkan Semua Data Turnamen\n";
    cout << "8.  Tampilkan Semua Atlet Beserta Turnamen yang Diikuti\n";
    cout << "9.  Cari Turnamen Berdasarkan ID Atlet\n";
    cout << "10. Cari Atlet Peserta Berdasarkan ID Turnamen\n";
    cout << "11. Hapus Relasi Tertentu (Batal Ikut Turnamen)\n";
    cout << "12. Hapus Data Atlet (Hapus Atlet & Semua Relasinya)\n";
    cout << "13. Hapus Data Turnamen (Hapus Turnamen & Update Poin)\n";
    cout << "14. Tampilkan Klasemen Poin Atlet (BST Traversal)\n";
    cout << "15. Cari Atlet pada BST Berdasarkan Poin & ID\n";
    cout << "16. Tampilkan Statistik Sports Club\n";
    cout << "0.  Keluar Program\n";
    cout << "=============================================================\n";
    cout << "Pilih menu (0-16): ";
}
