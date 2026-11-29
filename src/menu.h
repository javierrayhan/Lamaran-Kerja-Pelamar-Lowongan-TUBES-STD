#ifndef MENU_H
#define MENU_H

#include <iostream>
#include "pelamar.h"

using namespace std;

// I.S. : Program baru dijalankan, pilihan menu utama belum diproses.
// F.S. : Menampilkan menu utama dan mengarahkan user ke sub-menu sesuai pilihan hingga memilih 0.
void menuUtama(ListPelamar &L_Pelamar);

// I.S. : ListPelamar L_Pel terdefinisi (mungkin kosong).
// F.S. : Menjalankan loop sub-menu kelola data pelamar (tambah, tampil, cari, hitung, hapus, dummy)
//        hingga user memilih 0 untuk kembali ke menu utama.
void menuPelamar(ListPelamar &L_Pelamar);

#endif
