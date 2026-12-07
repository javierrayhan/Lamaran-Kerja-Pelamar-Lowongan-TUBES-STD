#ifndef MENU_H
#define MENU_H

#include <iostream>
#include "pelamar.h"
#include "lowongan.h"
#include "relasi.h"
#include "bst_seleksi.h"
using namespace std;

// I.S. : ListPelamar, ListLowongan, ListLamaran, dan root BST terdefinisi (mungkin kosong).
// F.S. : Menampilkan menu utama dan mengarahkan user ke sub-menu sesuai pilihan hingga memilih 0.
void menuUtama(ListPelamar &L_Pelamar, ListLowongan &L_Lowongan, ListLamaran &L_Lamaran, adrBST &root);

// I.S. : ListPelamar, ListLowongan, ListLamaran, dan root BST terdefinisi (mungkin kosong).
// F.S. : Menjalankan loop sub-menu kelola data pelamar (tambah, tampil, cari, hitung, hapus, rekomendasi, dummy)
//        hingga user memilih 0 untuk kembali ke menu utama.
void menuPelamar(ListPelamar &L_Pelamar, ListLowongan L_Lowongan, ListLamaran &L_Lamaran, adrBST &root);

// I.S. : ListLowongan, ListLamaran, dan root BST terdefinisi (mungkin kosong).
// F.S. : Menjalankan loop sub-menu kelola data lowongan hingga user memilih 0 untuk kembali ke menu utama.
void menuLowongan(ListLowongan &L_Lowongan, ListLamaran &L_Lamaran, adrBST &root);

// I.S. : ListPelamar, ListLowongan, ListLamaran, dan root BST terdefinisi (mungkin kosong).
// F.S. : Menjalankan loop sub-menu transaksi lamaran (ajukan, cek relasi, batal, tampil per entitas, dummy)
//        sampai user memilih 0 untuk kembali ke menu utama.
void menuLamaran(ListPelamar L_Pelamar, ListLowongan L_Lowongan, ListLamaran &L_Lamaran, adrBST &root);

// I.S. : ListPelamar, ListLowongan, ListLamaran, dan root BST terdefinisi (mungkin kosong).
// F.S. : Menjalankan loop sub-menu penilaian skor, ranking kuota, traversal, dan statistik BST.
void menuSeleksiBST(ListLowongan L_Lowongan, ListLamaran L_Lamaran, adrBST &root);

// I.S. : ListPelamar, ListLowongan, dan ListLamaran terdefinisi (mungkin kosong).
// F.S. : Menjalankan loop sub-menu laporan dan analitik sistem hingga user memilih 0 untuk kembali ke menu utama.
void menuLaporan(ListPelamar L_Pelamar, ListLowongan L_Lowongan, ListLamaran L_Lamaran);

#endif
