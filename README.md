# SPORTS CLUB AND TOURNAMENT MANAGEMENT SYSTEM

**Tugas Besar Struktur Data** · C++ · MLL-02 · Atlet ↔ Turnamen (N:M)

Aplikasi berbasis terminal untuk mengelola atlet, turnamen, dan pendaftaran peserta. Pengguna memasukkan poin yang diperoleh atlet di setiap turnamen. Program kemudian menghitung **peringkat turnamen** dan **klasemen umum** secara otomatis.

## Anggota kelompok

| Nama | NIM |
|---|---|
| Ahmad Kayla Wirananda | `103012530029` |
| Renanda Dava Putra Rasyid | `103012500212` |
| Mahsa Muhammad Zahran | `103012500056` |

## Cara menjalankan

Gunakan kompiler yang mendukung C++11 atau versi lebih baru. Unduh ZIP dari GitHub dan ekstrak, atau jalankan perintah berikut.

```bash
git clone https://github.com/AklmX/TubesSportsMLL02.git
cd TubesSportsMLL02
```

### Code::Blocks

Buka [Tubes SportsClub MLL-02.cbp](./Tubes%20SportsClub%20MLL-02.cbp) di folder utama repositori, lalu pilih **Build and Run** (`F9`).

### Terminal

Jalankan perintah ini dari folder yang berisi `main.cpp`.

```bash
g++ -std=c++11 main.cpp TubesSportsClub.cpp -o sportsclub
```

Jalankan `.\sportsclub.exe` di Windows PowerShell atau `./sportsclub` di Linux dan macOS.

> Program memuat empat atlet dan empat turnamen tanpa pendaftaran awal. Data hanya tersimpan selama program berjalan. Untuk masukan teks yang terdiri dari beberapa kata, gunakan garis bawah, misalnya `Bulu_Tangkis`.

## Menu aplikasi

| Menu | Fungsi |
|---|---|
| `1` dan `2` | Tambah atlet dan turnamen. |
| `3` | Daftarkan atlet dengan memasukkan ID atlet, ID turnamen, dan poin. |
| `4` dan `5` | Lihat data atlet, daftar turnamen, dan sisa kuota. |
| `6` | Lihat seluruh atlet beserta turnamen yang diikuti. |
| `7` dan `8` | Cari turnamen berdasarkan ID atlet atau peserta berdasarkan ID turnamen. |
| `9` | Batalkan pendaftaran dan kurangi poin dari turnamen tersebut. |
| `10` dan `11` | Hapus atlet atau turnamen beserta relasi terkait. |
| `12` | Tampilkan klasemen umum dan pilih `y` untuk melihat traversal *pre-order*, *in-order*, dan *post-order*. |
| `13` | Cari atlet berdasarkan total poin dan ID atlet. |
| `0` | Keluar dari aplikasi. |

## Contoh peringkat turnamen dan klasemen umum

Satu atlet dapat mengikuti beberapa turnamen, dan satu turnamen dapat diikuti banyak atlet. Untuk mencoba relasi ini, pilih menu **3** sebanyak tiga kali. Masukkan setiap nilai secara terpisah sesuai urutan kolom.

| ID atlet | ID turnamen | Poin |
|---|---|---:|
| `A01` | `T01` | 8 |
| `B01` | `T01` | 8 |
| `A01` | `T02` | 5 |

```mermaid
flowchart LR
    A["A01 · Budi Santoso"] ---|8 poin| T1["T01 · Piala Rektor Cup"]
    B["B01 · Siti Rahma"] ---|8 poin| T1
    A ---|5 poin| T2["T02 · Bandung Open"]
```

- Pilih **menu 8** dan masukkan `T01`. Budi dan Siti sama-sama memperoleh 8 poin. Budi berada di peringkat pertama karena ID `A01` mendahului `B01` saat poin seri.
- Buka **menu 12** untuk melihat klasemen umum. Budi memimpin dengan 17 poin (4 poin awal + 8 + 5). Siti mengumpulkan 15 poin (7 poin awal + 8). Pilih `n` untuk kembali ke menu utama.
- Pilih **menu 9**, lalu masukkan `A01` dan `T02` untuk membatalkan pendaftaran Budi. Totalnya kembali menjadi 12 poin. Di menu 12, Siti kini memimpin klasemen. Peringkat di T01 tetap sama.

## Struktur data

**Multi Linked List versi 2 (MLL-02)** menggunakan tiga *singly linked list* terpisah.

| List | Isi elemen | Penambahan |
|---|---|---|
| Atlet (*parent*) | ID, nama, cabang olahraga, umur, dan total poin | `insertLastAtlet` |
| Turnamen (*child*) | ID, nama, tingkat, kuota, dan hasil peserta | `insertLastTurnamen` |
| Relasi | Tiga pointer `parent`, `child`, dan `next` | `insertFirstRelasi` |

Setiap turnamen menyimpan poin peserta dalam larik `HasilTurnamen`. Program menyisipkan hasil sesuai urutan poin tertinggi, lalu ID terkecil jika seri. Posisi peserta menentukan peringkatnya.

**Binary Search Tree (BST)** menyimpan total poin dan ID atlet sebagai kunci. Saat total poin berubah, program menghapus kunci lama dan memasukkan kunci baru. Prosedur `cetakPeringkat` mengunjungi setiap node satu kali dalam urutan kanan → akar → kiri. Pencetakan klasemen untuk *n* atlet membutuhkan waktu **O(n)**.

## Berkas utama

- [main.cpp](./main.cpp) mengatur menu dan masukan pengguna.
- [TubesSportsClub.h](./TubesSportsClub.h) mendefinisikan tipe data dan mendeklarasikan operasi ADT.
- [TubesSportsClub.cpp](./TubesSportsClub.cpp) mengimplementasikan operasi list, relasi, BST, dan pemeringkatan.
