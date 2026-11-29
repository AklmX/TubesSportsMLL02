#include "TubesSportsClub.h"

int main() {
    List_Atlet L_Atlet;
    List_Turnamen L_Turnamen;
    List_Relasi L_Relasi;
    BinTree rootBST;

    createListAtlet(L_Atlet);
    createListTurnamen(L_Turnamen);
    createListRelasi(L_Relasi);
    createTree(rootBST);

    int pilihan = -1;
    while (pilihan != 0) {
        tampilkanMenu();
        cin >> pilihan;

        if (pilihan == 1) {
            Infotype_Atlet dataAtlet;
            cout << "\n--- Tambah Data Atlet Baru (Insert First) ---\n";
            cout << "ID Atlet        : ";
            cin >> dataAtlet.idAtlet;
            cout << "Nama Atlet      : ";
            cin >> dataAtlet.namaAtlet;
            cout << "Cabang Olahraga : ";
            cin >> dataAtlet.cabangOlahraga;
            cout << "Umur            : ";
            cin >> dataAtlet.umur;

            if (tambahAtlet(L_Atlet, rootBST, dataAtlet)) {
                cout << "Berhasil menambahkan atlet '" << dataAtlet.namaAtlet << "' di awal list." << endl;
            } else {
                cout << "Gagal: ID Atlet '" << dataAtlet.idAtlet << "' sudah terdaftar." << endl;
            }

        } else if (pilihan == 2) {
            string idPrec;
            Infotype_Atlet dataAtlet;
            cout << "\n--- Sisipkan Data Atlet Setelah ID Tertentu (Insert After) ---\n";
            cout << "Sisipkan setelah ID Atlet : ";
            cin >> idPrec;
            cout << "ID Atlet Baru             : ";
            cin >> dataAtlet.idAtlet;
            cout << "Nama Atlet Baru           : ";
            cin >> dataAtlet.namaAtlet;
            cout << "Cabang Olahraga           : ";
            cin >> dataAtlet.cabangOlahraga;
            cout << "Umur                      : ";
            cin >> dataAtlet.umur;

            if (tambahAtletAfter(L_Atlet, rootBST, idPrec, dataAtlet)) {
                cout << "Berhasil menyisipkan atlet '" << dataAtlet.namaAtlet << "' setelah ID '" << idPrec << "'." << endl;
            } else {
                cout << "Gagal: ID Acuan tidak ditemukan atau ID Atlet baru sudah digunakan." << endl;
            }

        } else if (pilihan == 3) {
            Infotype_Turnamen dataTurnamen;
            cout << "\n--- Tambah Data Turnamen Baru (Insert Last) ---\n";
            cout << "ID Turnamen   : ";
            cin >> dataTurnamen.idTurnamen;
            cout << "Nama Turnamen : ";
            cin >> dataTurnamen.namaTurnamen;
            cout << "Tingkat       : ";
            cin >> dataTurnamen.tingkat;
            cout << "Kuota Peserta : ";
            cin >> dataTurnamen.kuota;

            if (tambahTurnamen(L_Turnamen, dataTurnamen)) {
                cout << "Berhasil menambahkan turnamen '" << dataTurnamen.namaTurnamen << "' di akhir list." << endl;
            } else {
                cout << "Gagal: ID Turnamen '" << dataTurnamen.idTurnamen << "' sudah terdaftar." << endl;
            }

        } else if (pilihan == 4) {
            string idPrec;
            Infotype_Turnamen dataTurnamen;
            cout << "\n--- Sisipkan Data Turnamen Setelah ID Tertentu (Insert After) ---\n";
            cout << "Sisipkan setelah ID Turnamen : ";
            cin >> idPrec;
            cout << "ID Turnamen Baru             : ";
            cin >> dataTurnamen.idTurnamen;
            cout << "Nama Turnamen Baru           : ";
            cin >> dataTurnamen.namaTurnamen;
            cout << "Tingkat                      : ";
            cin >> dataTurnamen.tingkat;
            cout << "Kuota Peserta                : ";
            cin >> dataTurnamen.kuota;

            if (tambahTurnamenAfter(L_Turnamen, idPrec, dataTurnamen)) {
                cout << "Berhasil menyisipkan turnamen '" << dataTurnamen.namaTurnamen << "' setelah ID '" << idPrec << "'." << endl;
            } else {
                cout << "Gagal: ID Acuan tidak ditemukan atau ID Turnamen baru sudah digunakan." << endl;
            }

        } else if (pilihan == 5) {
            string idAtlet, idTurnamen;
            Infotype_Relasi infoRel;
            cout << "\n--- Daftarkan Atlet ke Turnamen (Insert Last Relasi) ---\n";
            cout << "ID Atlet       : ";
            cin >> idAtlet;
            cout << "ID Turnamen    : ";
            cin >> idTurnamen;
            cout << "Peringkat      : ";
            cin >> infoRel.peringkat;
            cout << "Poin Didapat   : ";
            cin >> infoRel.poinDidapat;

            int hasil = tambahRelasi(L_Atlet, L_Turnamen, L_Relasi, rootBST, idAtlet, idTurnamen, infoRel);
            if (hasil == 1) {
                cout << "Berhasil mendaftarkan atlet ke turnamen dan memperbarui poin di BST." << endl;
            } else if (hasil == -1) {
                cout << "Gagal: ID Atlet tidak ditemukan." << endl;
            } else if (hasil == -2) {
                cout << "Gagal: ID Turnamen tidak ditemukan." << endl;
            } else if (hasil == -3) {
                cout << "Gagal: Atlet sudah terdaftar pada turnamen tersebut." << endl;
            } else if (hasil == -4) {
                cout << "Gagal: Kuota peserta turnamen sudah penuh." << endl;
            }

        } else if (pilihan == 6) {
            showAllAtlet(L_Atlet);

        } else if (pilihan == 7) {
            showAllTurnamen(L_Turnamen, L_Relasi);

        } else if (pilihan == 8) {
            showAllAtletWithTurnamen(L_Atlet, L_Relasi);

        } else if (pilihan == 9) {
            string idAtlet;
            cout << "\nMasukkan ID Atlet: ";
            cin >> idAtlet;
            showTurnamenByAtlet(L_Atlet, L_Relasi, idAtlet);

        } else if (pilihan == 10) {
            string idTurnamen;
            cout << "\nMasukkan ID Turnamen: ";
            cin >> idTurnamen;
            showAtletByTurnamen(L_Turnamen, L_Relasi, idTurnamen);

        } else if (pilihan == 11) {
            string idAtlet, idTurnamen;
            cout << "\n--- Hapus Relasi Tertentu ---\n";
            cout << "ID Atlet    : ";
            cin >> idAtlet;
            cout << "ID Turnamen : ";
            cin >> idTurnamen;

            if (deleteRelasi(L_Relasi, rootBST, idAtlet, idTurnamen)) {
                cout << "Berhasil menghapus relasi dan memperbarui poin atlet." << endl;
            } else {
                cout << "Gagal: Relasi antara atlet dan turnamen tersebut tidak ditemukan." << endl;
            }

        } else if (pilihan == 12) {
            string idAtlet;
            cout << "\n--- Hapus Data Atlet ---\n";
            cout << "ID Atlet yang akan dihapus: ";
            cin >> idAtlet;

            if (deleteAtletByID(L_Atlet, L_Relasi, rootBST, idAtlet)) {
                cout << "Berhasil menghapus data atlet beserta seluruh relasi dan node BST." << endl;
            } else {
                cout << "Gagal: ID Atlet tidak ditemukan." << endl;
            }

        } else if (pilihan == 13) {
            string idTurnamen;
            cout << "\n--- Hapus Data Turnamen ---\n";
            cout << "ID Turnamen yang akan dihapus: ";
            cin >> idTurnamen;

            if (deleteTurnamenByID(L_Turnamen, L_Relasi, rootBST, idTurnamen)) {
                cout << "Berhasil menghapus data turnamen dan menyinkronkan poin atlet terkait." << endl;
            } else {
                cout << "Gagal: ID Turnamen tidak ditemukan." << endl;
            }

        } else if (pilihan == 14) {
            cout << "\n=============================================================\n";
            cout << "         KLASEMEN POIN ATLET (IN-ORDER BST TRAVERSAL)\n";
            cout << "=============================================================\n";
            if (rootBST == nullptr) {
                cout << "BST masih kosong." << endl;
            } else {
                cout << formatKolom("ID", 8) << "| "
                     << formatKolom("Nama Atlet", 24) << "| "
                     << formatKolom("Total Poin", 12) << endl;
                cout << "-------------------------------------------------------------\n";
                inOrderBST(rootBST);
                cout << "-------------------------------------------------------------\n";
                cout << "Pre-Order  : ";
                preOrderBST(rootBST);
                cout << "\nPost-Order : ";
                postOrderBST(rootBST);
                cout << endl;
            }

        } else if (pilihan == 15) {
            int cariPoin;
            string cariID;
            cout << "\n--- Pencarian Cepat Atlet pada BST ---\n";
            cout << "Masukkan Total Poin Atlet : ";
            cin >> cariPoin;
            cout << "Masukkan ID Atlet         : ";
            cin >> cariID;

            adrBST hasil = findNodeBST(rootBST, cariPoin, cariID);
            if (hasil != nullptr) {
                cout << "Node ditemukan di BST -> ID: " << hasil->info.idAtlet
                     << " | Nama: " << hasil->info.namaAtlet
                     << " | Total Poin: " << hasil->info.totalPoin << endl;
            } else {
                cout << "Node dengan kombinasi poin dan ID tersebut tidak ditemukan di BST." << endl;
            }

        } else if (pilihan == 16) {
            showStatistikKlub(L_Atlet, L_Turnamen, L_Relasi);

        } else if (pilihan == 0) {
            cout << "\nProgram selesai. Terima kasih." << endl;

        } else {
            cout << "\nPilihan menu tidak valid. Silakan pilih angka 0 sampai 16." << endl;
        }
    }

    return 0;
}
