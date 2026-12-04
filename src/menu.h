#ifndef MENU_H
#define MENU_H

#include <iostream>
#include "pelamar.h"
#include "lowongan.h"

using namespace std;

// I.S. : ListPelamar dan ListLowongan terdefinisi (mungkin kosong).
// F.S. : Menampilkan menu utama dan mengarahkan user ke sub-menu sesuai pilihan hingga memilih 0.
void menuUtama(ListPelamar &L_Pelamar, ListLowongan &L_Lowongan);

// I.S. : ListPelamar L_Pel terdefinisi (mungkin kosong).
// F.S. : Menjalankan loop sub-menu kelola data pelamar (tambah, tampil, cari, hitung, hapus, dummy)
//        hingga user memilih 0 untuk kembali ke menu utama.
void menuPelamar(ListPelamar &L_Pelamar);

// I.S. : ListLowongan L_Lowongan terdefinisi (mungkin kosong).
// F.S. : Menjalankan loop sub-menu kelola data lowongan hingga user memilih 0 untuk kembali.
void menuLowongan(ListLowongan &L_Lowongan);

#endif
