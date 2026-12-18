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

// ==================== PRIMITIF LIST ATLET ====================

void createListAtlet(List_Atlet &L_Atlet) {
    L_Atlet.first = nullptr;
}

adrAtlet createElmAtlet(Infotype_Atlet data_atl) {
    adrAtlet P = new Elm_Atlet;
    P->info = data_atl;
    P->next = nullptr;
    return P;
}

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

adrAtlet findAtlet(List_Atlet L_Atlet, string idAtlet) {
    adrAtlet P = L_Atlet.first;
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

// ==================== PRIMITIF LIST TURNAMEN ====================

void createListTurnamen(List_Turnamen &L_turn) {
    L_turn.first = nullptr;
}

adrTurnamen createElmTurnamen(Infotype_Turnamen data_tur) {
    adrTurnamen T = new Elm_Turnamen;
    T->info = data_tur;
    T->next = nullptr;
    return T;
}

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

adrTurnamen findTurnamen(List_Turnamen L_turn, string idTurnamen) {
    adrTurnamen T = L_turn.first;
    adrTurnamen hasil = nullptr;
    bool found = false;
    while (T != nullptr && !found) {
        if (T->info.idTurnamen == idTurnamen) {
            hasil = T;
            found = true;
        } else {
            T = T->next;
        }
    }
    return hasil;
}

// ==================== PRIMITIF LIST RELASI ====================

void createListRelasi(List_Relasi &L_rel) {
    L_rel.first = nullptr;
}

adrRelasi createElmRelasi(adrAtlet parent, adrTurnamen child, Infotype_Relasi data) {
    adrRelasi R = new Elm_Relasi;
    R->parent = parent;
    R->child = child;
    R->info = data;
    R->next = nullptr;
    return R;
}

void insertFirstRelasi(List_Relasi &L_rel, adrRelasi R) {
    if (R != nullptr) {
        R->next = L_rel.first;
        L_rel.first = R;
    }
}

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

// ==================== FUNGSI DELETE (INTEGRASI MLL & BST) ====================

bool deleteAtlet(List_Atlet &L_Atlet, List_Relasi &L_rel, BinTree &rootBST, string idAtlet) {
    adrAtlet A = findAtlet(L_Atlet, idAtlet);
    bool ditemukan = (A != nullptr);
    if (ditemukan) {
        adrRelasi R = L_rel.first;
        adrRelasi prev = nullptr;
        while (R != nullptr) {
            adrRelasi nextR = R->next;
            if (R->parent == A) {
                if (prev == nullptr) {
                    L_rel.first = nextR;
                } else {
                    prev->next = nextR;
                }
                delete R;
            } else {
                prev = R;
            }
            R = nextR;
        }

        deleteBST(rootBST, A->info.totalPoin, A->info.idAtlet);

        if (L_Atlet.first == A) {
            L_Atlet.first = A->next;
        } else {
            adrAtlet Prec = L_Atlet.first;
            while (Prec->next != A) {
                Prec = Prec->next;
            }
            Prec->next = A->next;
        }
        delete A;
    }
    return ditemukan;
}

bool deleteTurnamen(List_Turnamen &L_turn, List_Relasi &L_rel, BinTree &rootBST, string idTurnamen) {
    adrTurnamen T = findTurnamen(L_turn, idTurnamen);
    bool ditemukan = (T != nullptr);
    if (ditemukan) {
        adrRelasi R = L_rel.first;
        adrRelasi prev = nullptr;
        while (R != nullptr) {
            adrRelasi nextR = R->next;
            if (R->child == T) {
                updatePoinAtletAndBST(rootBST, R->parent, -R->info.poinDidapat);
                if (prev == nullptr) {
                    L_rel.first = nextR;
                } else {
                    prev->next = nextR;
                }
                delete R;
            } else {
                prev = R;
            }
            R = nextR;
        }

        if (L_turn.first == T) {
            L_turn.first = T->next;
        } else {
            adrTurnamen Prec = L_turn.first;
            while (Prec->next != T) {
                Prec = Prec->next;
            }
            Prec->next = T->next;
        }
        delete T;
    }
    return ditemukan;
}

bool deleteRelasi(List_Relasi &L_rel, BinTree &rootBST, string idAtlet, string idTurnamen) {
    adrRelasi P = nullptr;
    if (L_rel.first != nullptr) {
        if (L_rel.first->parent->info.idAtlet == idAtlet &&
            L_rel.first->child->info.idTurnamen == idTurnamen) {
            P = L_rel.first;
            L_rel.first = P->next;
        } else {
            adrRelasi Prec = L_rel.first;
            while (Prec->next != nullptr &&
                   !(Prec->next->parent->info.idAtlet == idAtlet &&
                     Prec->next->child->info.idTurnamen == idTurnamen)) {
                Prec = Prec->next;
            }
            if (Prec->next != nullptr) {
                P = Prec->next;
                Prec->next = P->next;
            }
        }
    }

    bool ditemukan = (P != nullptr);
    if (ditemukan) {
        updatePoinAtletAndBST(rootBST, P->parent, -P->info.poinDidapat);
        delete P;
    }
    return ditemukan;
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

// I.S. BST mungkin kosong.
// F.S. Mengembalikan alamat node dengan kunci terkecil
//      atau nullptr jika BST kosong.
adrBST findMinBST(BinTree root) {
    adrBST curr = root;

    if (curr != nullptr) {
        while (curr->left != nullptr) {
            curr = curr->left;
        }
    }

    return curr;
}

// I.S. BST mungkin kosong, totalPoin dan idAtlet tersedia.
// F.S. Node dengan total poin dan ID yang sesuai dihapus
//      dan struktur BST tetap memenuhi aturan BST.
//      Jika node tidak ditemukan, BST tetap.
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

                deleteBST(root->right, successor->info.totalPoin,
                          successor->info.idAtlet);
            }
        }
    }
}

// I.S. A bernilai nullptr atau menunjuk atlet yang total poinnya
//      sesuai dengan BST. deltaPoin adalah perubahan poin dan
//      hasil penjumlahan masih dalam rentang int.
// F.S. Jika A valid, total poin atlet diperbarui dengan nilai
//      minimal 0 dan node BST disesuaikan dengan total terbaru.
//      Jika A bernilai nullptr, BST tetap.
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

// =========================================================================
// BAGIAN ORANG 3: INTEGRASI (CRUD UTAMA, TAMPIL DATA & MENU) - 12 FUNGSI
// =========================================================================

// ------------------------- TAMBAH DATA (3 FUNGSI) -------------------------

// 1. tambahAtlet
bool tambahAtlet(List_Atlet &L_Atlet, BinTree &rootBST, Infotype_Atlet data) {
    bool sukses = false;
    if (findAtlet(L_Atlet, data.idAtlet) == nullptr) {
        data.totalPoin = 0;
        adrAtlet P = createElmAtlet(data);
        insertLastAtlet(L_Atlet, P);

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

// 2. tambahTurnamen
bool tambahTurnamen(List_Turnamen &L_turn, Infotype_Turnamen data) {
    bool sukses = false;
    if (findTurnamen(L_turn, data.idTurnamen) == nullptr) {
        adrTurnamen T = createElmTurnamen(data);
        insertLastTurnamen(L_turn, T);
        sukses = true;
    }
    return sukses;
}

// 3. tambahRelasi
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

// 4. deleteAtlet
bool deleteAtlet(List_Atlet &L_Atlet, List_Relasi &L_rel, BinTree &rootBST, string idAtlet) {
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
        // Hapus seluruh relasi milik atlet ini terlebih dahulu
        adrRelasi rCurr = L_rel.first;
        adrRelasi rPrev = nullptr;
        while (rCurr != nullptr) {
            if (rCurr->parent == curr) {
                adrRelasi rHapus = rCurr;
                if (rPrev == nullptr) {
                    L_rel.first = rCurr->next;
                    rCurr = L_rel.first;
                } else {
                    rPrev->next = rCurr->next;
                    rCurr = rPrev->next;
                }
                rHapus->next = nullptr;
                delete rHapus;
            } else {
                rPrev = rCurr;
                rCurr = rCurr->next;
            }
        }

        // Hapus node atlet dari BST
        deleteBST(rootBST, curr->info.totalPoin, curr->info.idAtlet);

        // Hapus node atlet dari List_Atlet
        if (prev == nullptr) {
            L_Atlet.first = curr->next;
        } else {
            prev->next = curr->next;
        }
        curr->next = nullptr;
        delete curr;
        sukses = true;
    }
    return sukses;
}

// 5. deleteTurnamen
bool deleteTurnamen(List_Turnamen &L_turn, List_Relasi &L_rel, BinTree &rootBST, string idTurnamen) {
    bool sukses = false;
    adrTurnamen curr = L_turn.first;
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
        // Hapus seluruh relasi turnamen ini, kurangi poin atlet terkait, dan sinkronkan BST
        adrRelasi rCurr = L_rel.first;
        adrRelasi rPrev = nullptr;
        while (rCurr != nullptr) {
            if (rCurr->child == curr) {
                if (rCurr->parent != nullptr) {
                    updatePoinAtletAndBST(rootBST, rCurr->parent, -rCurr->info.poinDidapat);
                }
                adrRelasi rHapus = rCurr;
                if (rPrev == nullptr) {
                    L_rel.first = rCurr->next;
                    rCurr = L_rel.first;
                } else {
                    rPrev->next = rCurr->next;
                    rCurr = rPrev->next;
                }
                rHapus->next = nullptr;
                delete rHapus;
            } else {
                rPrev = rCurr;
                rCurr = rCurr->next;
            }
        }

        // Hapus node turnamen dari List_Turnamen
        if (prev == nullptr) {
            L_turn.first = curr->next;
        } else {
            prev->next = curr->next;
        }
        curr->next = nullptr;
        delete curr;
        sukses = true;
    }
    return sukses;
}

// 6. deleteRelasi
bool deleteRelasi(List_Relasi &L_rel, BinTree &rootBST, string idAtlet, string idTurnamen) {
    bool sukses = false;
    adrRelasi curr = L_rel.first;
    adrRelasi prev = nullptr;
    bool found = false;

    while (curr != nullptr && !found) {
        if (curr->parent != nullptr && curr->child != nullptr &&
            curr->parent->info.idAtlet == idAtlet &&
            curr->child->info.idTurnamen == idTurnamen) {
            found = true;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }

    if (found && curr != nullptr) {
        updatePoinAtletAndBST(rootBST, curr->parent, -curr->info.poinDidapat);

        if (prev == nullptr) {
            L_rel.first = curr->next;
        } else {
            prev->next = curr->next;
        }
        curr->next = nullptr;
        delete curr;
        sukses = true;
    }
    return sukses;
}

// ---------------------- TAMPIL DATA & MENU (6 FUNGSI) ----------------------

// 7. showAllAtlet
void showAllAtlet(List_Atlet L_Atlet) {
    cout << "\n======================================================================\n";
    cout << "                           DAFTAR DATA ATLET\n";
    cout << "======================================================================\n";
    if (L_Atlet.first == nullptr) {
        cout << "Belum ada data atlet yang terdaftar." << endl;
    } else {
        adrAtlet P = L_Atlet.first;
        int nomor = 1;
        while (P != nullptr) {
            cout << nomor << ". [" << P->info.idAtlet << "] " << P->info.namaAtlet
                 << " | Cabang: " << P->info.cabangOlahraga
                 << " | Umur: " << P->info.umur
                 << " | Total Poin: " << P->info.totalPoin << endl;
            nomor = nomor + 1;
            P = P->next;
        }
    }
    cout << "======================================================================\n";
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

// 8. showAllTurnamen
void showAllTurnamen(List_Turnamen L_turn, List_Relasi L_rel) {
    cout << "\n======================================================================\n";
    cout << "                         DAFTAR DATA TURNAMEN\n";
    cout << "======================================================================\n";
    if (L_turn.first == nullptr) {
        cout << "Belum ada data turnamen yang terdaftar." << endl;
    } else {
        adrTurnamen P = L_turn.first;
        int nomor = 1;
        while (P != nullptr) {
            int terisi = countAtletByTurnamen(L_rel, P->info.idTurnamen);
            int sisa = P->info.kuota - terisi;
            cout << nomor << ". [" << P->info.idTurnamen << "] " << P->info.namaTurnamen
                 << " | Tingkat: " << P->info.tingkat
                 << " | Peserta: " << terisi << "/" << P->info.kuota
                 << " | Sisa Kuota: " << sisa << endl;
            nomor = nomor + 1;
            P = P->next;
        }
    }
    cout << "======================================================================\n";
}

// 9. showAllAtletWithTurnamen
void showAllAtletWithTurnamen(List_Atlet L_Atlet, List_Relasi L_rel) {
    cout << "\n======================================================================\n";
    cout << "             DAFTAR ATLET BESERTA TURNAMEN YANG DIIKUTI\n";
    cout << "======================================================================\n";
    if (L_Atlet.first == nullptr) {
        cout << "Belum ada data atlet yang terdaftar." << endl;
    } else {
        adrAtlet A = L_Atlet.first;
        while (A != nullptr) {
            cout << "[" << A->info.idAtlet << "] " << A->info.namaAtlet
                 << " | Cabang: " << A->info.cabangOlahraga
                 << " | Total Poin: " << A->info.totalPoin << endl;

            adrRelasi R = L_rel.first;
            int hitung = 0;
            while (R != nullptr) {
                if (R->parent == A && R->child != nullptr) {
                    hitung = hitung + 1;
                    cout << "   " << hitung << ". [" << R->child->info.idTurnamen << "] "
                         << R->child->info.namaTurnamen
                         << " | Tingkat: " << R->child->info.tingkat
                         << " | Peringkat: " << R->info.peringkat
                         << " | Poin: +" << R->info.poinDidapat << endl;
                }
                R = R->next;
            }
            if (hitung == 0) {
                cout << "   (Belum mengikuti turnamen apapun)" << endl;
            }
            cout << "----------------------------------------------------------------------\n";
            A = A->next;
        }
    }
}

// 10. showTurnamenByAtlet
void showTurnamenByAtlet(List_Atlet L_Atlet, List_Relasi L_rel, string idAtlet) {
    adrAtlet A = findAtlet(L_Atlet, idAtlet);
    if (A == nullptr) {
        cout << "Atlet dengan ID '" << idAtlet << "' tidak ditemukan." << endl;
    } else {
        cout << "\nTurnamen yang diikuti oleh " << A->info.namaAtlet
             << " (" << A->info.idAtlet << "):" << endl;
        cout << "----------------------------------------------------------------------\n";
        adrRelasi R = L_rel.first;
        int nomor = 0;
        while (R != nullptr) {
            if (R->parent == A && R->child != nullptr) {
                nomor = nomor + 1;
                cout << nomor << ". [" << R->child->info.idTurnamen << "] "
                     << R->child->info.namaTurnamen
                     << " | Tingkat: " << R->child->info.tingkat
                     << " | Peringkat: " << R->info.peringkat
                     << " | Poin: +" << R->info.poinDidapat << endl;
            }
            R = R->next;
        }
        if (nomor == 0) {
            cout << "Atlet ini belum terdaftar di turnamen manapun." << endl;
        }
        cout << "----------------------------------------------------------------------\n";
    }
}

// 11. showAtletByTurnamen
void showAtletByTurnamen(List_Turnamen L_turn, List_Relasi L_rel, string idTurnamen) {
    adrTurnamen T = findTurnamen(L_turn, idTurnamen);
    if (T == nullptr) {
        cout << "Turnamen dengan ID '" << idTurnamen << "' tidak ditemukan." << endl;
    } else {
        int terisi = countAtletByTurnamen(L_rel, idTurnamen);
        cout << "\nDaftar Peserta Turnamen: " << T->info.namaTurnamen
             << " (" << T->info.idTurnamen << ") - Kuota: "
             << terisi << "/" << T->info.kuota << endl;
        cout << "----------------------------------------------------------------------\n";
        adrRelasi R = L_rel.first;
        int nomor = 0;
        while (R != nullptr) {
            if (R->child == T && R->parent != nullptr) {
                nomor = nomor + 1;
                cout << nomor << ". [" << R->parent->info.idAtlet << "] "
                     << R->parent->info.namaAtlet
                     << " | Cabang: " << R->parent->info.cabangOlahraga
                     << " | Peringkat: " << R->info.peringkat
                     << " | Poin: +" << R->info.poinDidapat << endl;
            }
            R = R->next;
        }
        if (nomor == 0) {
            cout << "Belum ada atlet yang mendaftar pada turnamen ini." << endl;
        }
        cout << "----------------------------------------------------------------------\n";
    }
}

// 12. tampilkanMenu
void tampilkanMenu() {
    cout << "\n=============================================================\n";
    cout << "       SPORTS CLUB AND TOURNAMENT MANAGEMENT SYSTEM\n";
    cout << "=============================================================\n";
    cout << "1.  Tambah Data Atlet Baru\n";
    cout << "2.  Tambah Data Turnamen Baru\n";
    cout << "3.  Daftarkan Atlet ke Turnamen (Tambah Relasi)\n";
    cout << "4.  Tampilkan Seluruh Data Atlet\n";
    cout << "5.  Tampilkan Seluruh Data Turnamen\n";
    cout << "6.  Tampilkan Seluruh Atlet Beserta Turnamen yang Diikuti\n";
    cout << "7.  Cari Turnamen Berdasarkan ID Atlet\n";
    cout << "8.  Cari Atlet Peserta Berdasarkan ID Turnamen\n";
    cout << "9.  Hapus Relasi Tertentu (Batalkan Ikut Turnamen)\n";
    cout << "10. Hapus Data Atlet Beserta Seluruh Relasinya\n";
    cout << "11. Hapus Data Turnamen Beserta Relasi & Penyesuaian Poin\n";
    cout << "12. Tampilkan Klasemen Poin Atlet (Traversal BST)\n";
    cout << "13. Cari Atlet pada BST Berdasarkan Total Poin & ID\n";
    cout << "0.  Keluar Program\n";
    cout << "=============================================================\n";
    cout << "Pilih menu (0-13): ";
}

void initDataDummy(List_Atlet &L_Atlet, List_Turnamen &L_Turnamen, List_Relasi &L_Relasi, BinTree &rootBST) {
    // 1. Data Dummy Atlet (Parent)
    Infotype_Atlet a1 = {"A01", "Budi Santoso", "Futsal", 20, 0};
    Infotype_Atlet a2 = {"A02", "Siti Rahma", "Badminton", 19, 0};
    Infotype_Atlet a3 = {"A03", "Rizky Pratama", "Basket", 21, 0};
    Infotype_Atlet a4 = {"A04", "Dewi Lestari", "Renang", 20, 0};
    Infotype_Atlet a5 = {"A05", "Fajar Nugroho", "Atletik", 22, 0};
    Infotype_Atlet a6 = {"A06", "Nadia Putri", "Tenis Meja", 18, 0};

    tambahAtlet(L_Atlet, rootBST, a1);
    tambahAtlet(L_Atlet, rootBST, a2);
    tambahAtlet(L_Atlet, rootBST, a3);
    tambahAtlet(L_Atlet, rootBST, a4);
    tambahAtlet(L_Atlet, rootBST, a5);
    tambahAtlet(L_Atlet, rootBST, a6);

    // 2. Data Dummy Turnamen (Child)
    Infotype_Turnamen t1 = {"T01", "Piala Rektor Cup", "Kampus", 4};
    Infotype_Turnamen t2 = {"T02", "Bandung Open", "Regional", 2};
    Infotype_Turnamen t3 = {"T03", "PON Nasional", "Nasional", 5};
    Infotype_Turnamen t4 = {"T04", "ASEAN University Games", "Internasional", 3};

    tambahTurnamen(L_Turnamen, t1);
    tambahTurnamen(L_Turnamen, t2);
    tambahTurnamen(L_Turnamen, t3);
    tambahTurnamen(L_Turnamen, t4);

    // 3. Data Dummy Relasi (Atlet mengikuti Turnamen + Peringkat & Poin)
    Infotype_Relasi r1 = {1, 100};
    Infotype_Relasi r2 = {2, 75};
    Infotype_Relasi r3 = {3, 50};
    Infotype_Relasi r4 = {1, 120};
    Infotype_Relasi r5 = {2, 80};
    Infotype_Relasi r6 = {4, 40};
    Infotype_Relasi r7 = {1, 150};

    tambahRelasi(L_Atlet, L_Turnamen, L_Relasi, rootBST, "A01", "T01", r1); // A01: +100
    tambahRelasi(L_Atlet, L_Turnamen, L_Relasi, rootBST, "A01", "T03", r2); // A01: total 175
    tambahRelasi(L_Atlet, L_Turnamen, L_Relasi, rootBST, "A02", "T02", r4); // A02: +120
    tambahRelasi(L_Atlet, L_Turnamen, L_Relasi, rootBST, "A02", "T04", r3); // A02: total 170
    tambahRelasi(L_Atlet, L_Turnamen, L_Relasi, rootBST, "A03", "T01", r5); // A03: +80
    tambahRelasi(L_Atlet, L_Turnamen, L_Relasi, rootBST, "A03", "T02", r6); // A03: total 120 (T02 jadi penuh 2/2)
    tambahRelasi(L_Atlet, L_Turnamen, L_Relasi, rootBST, "A04", "T03", r7); // A04: total 150
    tambahRelasi(L_Atlet, L_Turnamen, L_Relasi, rootBST, "A05", "T01", r4); // A05: total 120 (sama dengan A03 untuk uji tie-breaker BST)
    // A06 sengaja belum ikut turnamen (totalPoin = 0) untuk uji kasus kosong
}
