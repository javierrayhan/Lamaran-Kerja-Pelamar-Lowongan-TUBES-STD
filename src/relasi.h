#ifndef RELASI_H
#define RELASI_H

#include <iostream>
#include <string>
#include "pelamar.h"
#include "lowongan.h"
using namespace std;

struct NodeBST;
typedef NodeBST *adrBST;

struct infotypeLamaran {
    string status;
    string tahap;
    int skorSeleksi;
};

typedef struct elmLamaran *adrLamaran;

struct elmLamaran {
    infotypeLamaran info;
    adrPelamar parent;
    adrLowongan child;
    adrLamaran next;
    adrLamaran prev;
};

struct ListLamaran {
    adrLamaran first;
    adrLamaran last;
};



void createListLamaran(ListLamaran &L);
 // I.S. : List L (belum terinisialisasi).
// F.S. : Terbentuk list kosong L dengan L.first = nullptr dan L.last = nullptr.

bool isEmptyLamaran(ListLamaran L);
// I.S. : List L terdefinisi (bisa kosong).
// F.S. : Mengembalikan true jika L kosong (L.first == nullptr), dan false jika tidak.
adrLamaran allocateLamaran(adrPelamar P, adrLowongan Low);

// I.S. : R adalah alamat node lamaran yang valid (tidak nullptr).
// F.S. : Memori yang ditempati node R dideallocate (delete R) dan R di-set ke nullptr.
void deallocateLamaran(adrLamaran &R);

// I.S. : List L terdefinisi (mungkin kosong), R sudah diallocate.
// F.S. : R ditambahkan sebagai elemen terakhir pada list L (L.last = R).
void insertLastLamaran(ListLamaran &L, adrLamaran R);

// I.S. : List L_Rel terdefinisi (mungkin kosong), idPel dan kodeLow terdefinisi.
// F.S. : Mengembalikan alamat node lamaran dengan pasangan (idPelamar, kodeLowongan) yang sesuai, atau nullptr jika tidak ditemukan.
adrLamaran findLamaran(ListLamaran L_Rel, string idPel, string kodeLow);

// I.S. : L_Rel dan BST terdefinisi; R adalah node valid di L_Rel.
// F.S. : R dihapus dari BST (jika ada), dilepas dari L_Rel, lalu dideallocate.
void hapusNodeLamaran(ListLamaran &L_Rel, adrBST &root, adrLamaran R);

// I.S. : P dan Low valid (tidak nullptr); belum ada relasi antara P dan Low di L_Rel.
// F.S. : Node Lamaran baru dibuat. Jika cekSyaratPengalaman(P, Low) false -> status='Ditolak', skorSeleksi=0.
//        Jika true -> status='Pending', tahap='Administrasi', skorSeleksi=-1.
void ajukanLamaran(ListLamaran &L_Rel, adrPelamar P, adrLowongan Low);

// I.S. : List relasi L_Rel terdefinisi beserta kodeLow target.
// F.S. : Seluruh pelamar yang melamar pada lowongan kodeLow ditampilkan ke layar, atau pesan jika belum ada.
void showPelamarByLowongan(ListLamaran L_Rel, string kodeLow);

// I.S. : List relasi L_Rel terdefinisi beserta idPel target.
// F.S. : Seluruh lowongan yang dilamar pelamar idPel ditampilkan ke layar, atau pesan jika belum ada.
void showLowonganByPelamar(ListLamaran L_Rel, string idPel);

// I.S. : L_Rel dan BST terdefinisi; pasangan (idPel, kodeLow) terdefinisi.
// F.S. : Node relasi yang sesuai dihapus dari L_Rel, dan jika sudah memiliki skor di BST, node tersebut juga dihapus dari BST.
void deleteLamaran(ListLamaran &L_Rel, adrBST &root, string idPel, string kodeLow);

// I.S. : List L, L_Rel, dan BST terdefinisi; kode lowongan target terdefinisi.
// F.S. : Seluruh node relasi yang menunjuk ke lowongan tersebut dihapus dari L_Rel & BST, lalu node Lowongan dihapus dari L.
void deleteLowongan(ListLowongan &L, ListLamaran &L_Rel, adrBST &root, string kode);

// I.S. : List L_Pel, L_Rel, dan BST terdefinisi; idPel target terdefinisi.
// F.S. : Seluruh node relasi yang menunjuk ke pelamar tersebut dihapus dari L_Rel & BST, lalu node Pelamar dihapus dari L_Pel.
void deletePelamar(ListPelamar &L_Pel, ListLamaran &L_Rel, adrBST &root, string idPel);

// I.S. : List L_Low dan L_Rel terdefinisi.
// F.S. : Jumlah node di L_Rel dihitung untuk setiap lowongan di L_Low, lalu lowongan dengan jumlah pelamar terbanyak ditampilkan.
void showLowonganTerpopuler(ListLowongan L_Low, ListLamaran L_Rel);

// I.S. : List L_Pel dan L_Rel terdefinisi (mungkin kosong).
// F.S. : Seluruh pelamar ditampilkan beserta daftar lowongan yang dilamarnya, atau pesan jika L_Pel kosong.
void showAllPelamarWithLowongan(ListPelamar L_Pel, ListLamaran L_Rel);

// I.S. : List L_Low dan L_Rel terdefinisi (mungkin kosong).
// F.S. : Seluruh lowongan ditampilkan beserta daftar pelamarnya, atau pesan jika L_Low kosong.
void showAllLowonganWithPelamar(ListLowongan L_Low, ListLamaran L_Rel);

// I.S. : List L_Rel terdefinisi (mungkin kosong), idPel terdefinisi.
// F.S. : Mengembalikan jumlah lowongan yang dilamar oleh pelamar idPel.
int countLowonganByPelamar(ListLamaran L_Rel, string idPel);

// I.S. : List L_Rel terdefinisi (mungkin kosong), kodeLow terdefinisi.
// F.S. : Mengembalikan jumlah pelamar pada lowongan kodeLow.
int countPelamarByLowongan(ListLamaran L_Rel, string kodeLow);

// I.S. : List L_Pel dan L_Rel terdefinisi.
// F.S. : Menampilkan seluruh pelamar yang belum berstatus 'Diterima' di lowongan mana pun.
void showPelamarBelumDiterima(ListPelamar L_Pel, ListLamaran L_Rel);

// I.S. : Pointer P dan Low terdefinisi (mungkin nullptr).
// F.S. : Mengembalikan true jika pengalamanTahun pelamar >= minPengalaman lowongan, false jika tidak.
bool cekSyaratPengalaman(adrPelamar P, adrLowongan Low);

// I.S. : Pointer P valid dan List L_Low terdefinisi.
// F.S. : Menampilkan lowongan di L_Low dengan kuota > 0 dan minPengalaman <= P->info.pengalamanTahun.
void rekomendasiLowongan(adrPelamar P, ListLowongan L_Low);

#endif
