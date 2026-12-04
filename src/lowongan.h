#ifndef LOWONGAN_H
#define LOWONGAN_H

#include <iostream>
#include <string>
using namespace std;

struct infotypeLowongan {
    string kodeLowongan;
    string posisi;
    string perusahaan;
    int kuota;
    int minPengalaman;
};

typedef struct elmLowongan *adrLowongan;

struct elmLowongan {
    infotypeLowongan info;
    adrLowongan next;
    adrLowongan prev;
};

struct ListLowongan {
    adrLowongan first;
    adrLowongan last;
};

// I.S. : List L sembarang (belum terinisialisasi).
// F.S. : Terbentuk list kosong L dengan L.first = nullptr dan L.last = nullptr.
void createListLowongan(ListLowongan &L);

// I.S. : List L terdefinisi (bisa kosong).
// F.S. : Mengembalikan true jika L kosong (L.first == nullptr), dan false jika tidak.
bool isEmptyLowongan(ListLowongan L);

// I.S. : Data lowongan (kodeLowongan, posisi, perusahaan, kuota, minPengalaman) terdefinisi.
// F.S. : Mengembalikan alamat node baru P dengan P->info = data, P->next = nullptr, P->prev = nullptr.
adrLowongan allocateLowongan(infotypeLowongan data);

// I.S. : P adalah alamat node lowongan yang valid (tidak nullptr).
// F.S. : Memori yang ditempati node P dideallocate (delete P) dan P di-set ke nullptr.
void deallocateLowongan(adrLowongan &P);

// I.S. : List L terdefinisi (mungkin kosong), P sudah diallocate dan kodeLowongan belum ada di L.
// F.S. : P ditambahkan sebagai elemen pertama pada L (L.first = P); jika kode duplikat, pesan error ditampilkan dan insert dibatalkan.
void insertFirstLowongan(ListLowongan &L, adrLowongan P);

// I.S. : List L terdefinisi (mungkin kosong), P sudah diallocate dan kodeLowongan belum ada di L.
// F.S. : P ditambahkan sebagai elemen terakhir pada L (L.last = P); jika kode duplikat, pesan error ditampilkan dan insert dibatalkan.
void insertLastLowongan(ListLowongan &L, adrLowongan P);

// I.S. : List L terdefinisi (mungkin kosong) dan kode yang dicari terdefinisi.
// F.S. : Mengembalikan alamat node dengan info.kodeLowongan == kode, atau nullptr jika tidak ditemukan.
adrLowongan findLowongan(ListLowongan L, string kode);

// I.S. : List L terdefinisi dan tidak kosong.
// F.S. : Elemen pertama list L dilepas dari list dan alamatnya disimpan pada P.
void deleteFirstLowongan(ListLowongan &L, adrLowongan &P);

// I.S. : List L terdefinisi dan tidak kosong.
// F.S. : Elemen terakhir list L dilepas dari list dan alamatnya disimpan pada P.
void deleteLastLowongan(ListLowongan &L, adrLowongan &P);

// I.S. : List L terdefinisi, Prec adalah elemen valid di L dan bukan elemen terakhir.
// F.S. : Elemen setelah Prec dilepas dari list L dan alamatnya disimpan pada P.
void deleteAfterLowongan(ListLowongan &L, adrLowongan Prec, adrLowongan &P);

// I.S. : List L terdefinisi (mungkin kosong) dan kode lowongan target terdefinisi.
// F.S. : Jika lowongan dengan kode tersebut ditemukan, node dilepas dari list L dan dideallocate.
void deleteLowonganByKode(ListLowongan &L, string kode);

// I.S. : List L, L_Rel, dan BST terdefinisi; kode lowongan target terdefinisi.
// F.S. : Seluruh node relasi yang menunjuk ke lowongan tersebut dihapus dari L_Rel & BST, lalu node Lowongan dihapus dari L.
// void deleteLowongan(ListLowongan &L, ListLamaran &L_Rel, adrBST &root, string kode);

// I.S. : Pointer P terdefinisi (mungkin nullptr).
// F.S. : Menampilkan detail satu lowongan ke layar jika P != nullptr.
void showDetailLowongan(adrLowongan P);

// I.S. : List L terdefinisi (mungkin kosong).
// F.S. : Seluruh data lowongan (kode, posisi, perusahaan, kuota, minPengalaman) ditampilkan ke layar, atau pesan 'Data lowongan kosong' jika L kosong.
void showAllLowongan(ListLowongan L);

// I.S. : List L terdefinisi (mungkin kosong).
// F.S. : Mengembalikan jumlah total node lowongan di dalam list L.
int countLowongan(ListLowongan L);

#endif // LOWONGAN_H
