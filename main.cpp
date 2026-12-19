#include "TubesSportsClub.h"
#include <iostream>

int main() {
    List_Atlet L_Atlet;
    List_Turnamen L_Turnamen;
    List_Relasi L_Relasi;
    BinTree rootBST;

    createListAtlet(L_Atlet);
    createListTurnamen(L_Turnamen);
    createListRelasi(L_Relasi);
    createTree(rootBST);
    initDataDummy(L_Atlet, L_Turnamen, L_Relasi, rootBST);

    int pilihan = -1;
    while (pilihan != 0) {
        tampilkanMenu("SPORTS CLUB AND TOURNAMENT MANAGEMENT SYSTEM");
        pilihan = 0;
        cin >> pilihan;

        if (pilihan == 1) {
            Infotype_Atlet dataAtlet;
            dataAtlet.umur = 0;
            dataAtlet.totalPoin = 0;

            cout << "\n--- Tambah Data Atlet Baru ---\n";
            cout << "ID Atlet        : ";
            cin >> dataAtlet.idAtlet;
            cout << "Nama Atlet      : ";
            cin >> dataAtlet.namaAtlet;
            cout << "Cabang Olahraga : ";
            cin >> dataAtlet.cabangOlahraga;
            cout << "Umur            : ";
            cin >> dataAtlet.umur;

            if (dataAtlet.umur <= 0) {
                cout << "Umur harus lebih dari nol." << endl;
            } else if (tambahAtlet(L_Atlet, rootBST, dataAtlet)) {
                cout << "Atlet berhasil ditambahkan." << endl;
            } else {
                cout << "ID atlet sudah terdaftar." << endl;
            }

        } else if (pilihan == 2) {
            Infotype_Turnamen dataTurnamen;
            dataTurnamen.kuota = 0;
            dataTurnamen.hasil = nullptr;

            cout << "\n--- Tambah Data Turnamen Baru ---\n";
            cout << "ID Turnamen   : ";
            cin >> dataTurnamen.idTurnamen;
            cout << "Nama Turnamen : ";
            cin >> dataTurnamen.namaTurnamen;
            cout << "Tingkat       : ";
            cin >> dataTurnamen.tingkat;
            cout << "Kuota Peserta : ";
            cin >> dataTurnamen.kuota;

            if (dataTurnamen.kuota <= 0) {
                cout << "Kuota harus lebih dari nol." << endl;
            } else if (tambahTurnamen(L_Turnamen, dataTurnamen)) {
                cout << "Turnamen berhasil ditambahkan." << endl;
            } else {
                cout << "ID turnamen sudah terdaftar." << endl;
            }

        } else if (pilihan == 3) {
            string idAtlet, idTurnamen;
            int poinDidapat = -1;

            cout << "\n--- Daftarkan Atlet ke Turnamen ---\n";
            cout << "ID Atlet     : ";
            cin >> idAtlet;
            cout << "ID Turnamen  : ";
            cin >> idTurnamen;
            cout << "Poin Didapat : ";
            cin >> poinDidapat;

            int hasil = tambahRelasi(L_Atlet, L_Turnamen, L_Relasi, rootBST,
                                     idAtlet, idTurnamen, poinDidapat);
            if (hasil == 1) {
                cout << "Pendaftaran berhasil. Poin dan peringkat diperbarui." << endl;
            } else if (hasil == -1) {
                cout << "ID atlet tidak ditemukan." << endl;
            } else if (hasil == -2) {
                cout << "ID turnamen tidak ditemukan." << endl;
            } else if (hasil == -3) {
                cout << "Atlet sudah terdaftar di turnamen ini." << endl;
            } else if (hasil == -4) {
                cout << "Kuota peserta sudah penuh." << endl;
            } else if (hasil == -5) {
                cout << "Poin tidak boleh negatif atau melebihi batas total poin." << endl;
            }

        } else if (pilihan == 4) {
            showAllAtlet(L_Atlet);

        } else if (pilihan == 5) {
            showAllTurnamen(L_Turnamen, L_Relasi);

        } else if (pilihan == 6) {
            showAllAtletWithTurnamen(L_Atlet, L_Relasi);

        } else if (pilihan == 7) {
            string idAtlet;
            cout << "\nMasukkan ID Atlet: ";
            cin >> idAtlet;
            showTurnamenByAtlet(L_Atlet, L_Relasi, idAtlet);

        } else if (pilihan == 8) {
            string idTurnamen;
            cout << "\nMasukkan ID Turnamen: ";
            cin >> idTurnamen;
            showAtletByTurnamen(L_Turnamen, L_Relasi, idTurnamen);

        } else if (pilihan == 9) {
            string idAtlet, idTurnamen;
            cout << "\n--- Batalkan Keikutsertaan Atlet ---\n";
            cout << "ID Atlet    : ";
            cin >> idAtlet;
            cout << "ID Turnamen : ";
            cin >> idTurnamen;

            if (deleteRelasi(L_Relasi, rootBST, idAtlet, idTurnamen)) {
                cout << "Pendaftaran dibatalkan. Poin dan peringkat diperbarui." << endl;
            } else {
                cout << "Pendaftaran atlet pada turnamen ini tidak ditemukan." << endl;
            }

        } else if (pilihan == 10) {
            string idAtlet;
            cout << "\nMasukkan ID atlet yang akan dihapus: ";
            cin >> idAtlet;

            if (deleteAtlet(L_Atlet, L_Relasi, rootBST, idAtlet)) {
                cout << "Atlet dan seluruh pendaftarannya berhasil dihapus." << endl;
            } else {
                cout << "ID atlet tidak ditemukan." << endl;
            }

        } else if (pilihan == 11) {
            string idTurnamen;
            cout << "\nMasukkan ID turnamen yang akan dihapus: ";
            cin >> idTurnamen;

            if (deleteTurnamen(L_Turnamen, L_Relasi, rootBST, idTurnamen)) {
                cout << "Turnamen berhasil dihapus. Poin peserta diperbarui." << endl;
            } else {
                cout << "ID turnamen tidak ditemukan." << endl;
            }

        } else if (pilihan == 12) {
            showKlasemen(rootBST);

        } else if (pilihan == 13) {
            int cariPoin = 0;
            string cariID;

            cout << "\n--- Cari Atlet Berdasarkan Total Poin dan ID ---\n";
            cout << "Masukkan Total Poin Atlet : ";
            cin >> cariPoin;
            cout << "Masukkan ID Atlet         : ";
            cin >> cariID;

            adrBST hasil = findNodeBST(rootBST, cariPoin, cariID);
            if (hasil != nullptr) {
                cout << "ID: " << hasil->info.idAtlet
                     << " | Nama: " << hasil->info.namaAtlet
                     << " | Total Poin: " << hasil->info.totalPoin << endl;
            } else {
                cout << "Atlet dengan total poin dan ID tersebut tidak ditemukan." << endl;
            }

        } else if (pilihan == 0) {
            cout << "\nProgram selesai. Terima kasih." << endl;

        } else {
            cout << "\nPilihan menu tidak valid. Silakan pilih angka 0 sampai 13." << endl;
        }
    }

    while (L_Turnamen.first != nullptr) {
        deleteTurnamen(L_Turnamen, L_Relasi, rootBST, L_Turnamen.first->info.idTurnamen);
    }

    while (L_Atlet.first != nullptr) {
        deleteAtlet(L_Atlet, L_Relasi, rootBST, L_Atlet.first->info.idAtlet);
    }

    return 0;
}
