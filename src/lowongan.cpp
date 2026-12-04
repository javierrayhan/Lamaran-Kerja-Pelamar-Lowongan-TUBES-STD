#include "lowongan.h"
//#include "relasi.h"

void createListLowongan(ListLowongan &L) {
    // I.S. : List L (belum terinisialisasi).
    // F.S. : Terbentuk list kosong L dengan L.first = nullptr dan L.last = nullptr.

    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyLowongan(ListLowongan L) {
    // I.S. : List L terdefinisi (bisa kosong).
    // F.S. : Mengembalikan true jika L kosong (L.first == nullptr), dan false jika tidak.

    return L.first == nullptr && L.last == nullptr;
}

adrLowongan allocateLowongan(infotypeLowongan x) {
    // I.S. : Data lowongan (kodeLowongan, posisi, perusahaan, kuota, minPengalaman) terdefinisi.
    // F.S. : Mengembalikan alamat elemen baru P dengan P->info = x, P->next = nullptr, P->prev = nullptr.

    adrLowongan P = new elmLowongan;

    P->info = x;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

void deallocateLowongan(adrLowongan &P) {
    // I.S. : P adalah alamat node lowongan yang valid (tidak nullptr).
    // F.S. : Memori yang ditempati node P dideallocate (delete P) dan P di-set ke nullptr.

    delete P;
    P = nullptr;
}

adrLowongan findLowongan(ListLowongan L, string kode) {
    // I.S. : List L terdefinisi (mungkin kosong) dan kode yang dicari terdefinisi.
    // F.S. : Mengembalikan alamat elemen lowongan dengan info.kodeLowongan == kode, atau nullptr jika tidak ditemukan.

    adrLowongan Q = L.first;
    while (Q != nullptr && Q->info.kodeLowongan != kode) {
        Q = Q->next;
    }
    return Q;
}

void insertFirstLowongan(ListLowongan &L, adrLowongan P) {
    // I.S. : List L terdefinisi (mungkin kosong), P sudah diallocate dan kodeLowongan belum ada di L.
    // F.S. : P ditambahkan sebagai elemen pertama pada L (L.first = P); jika kode duplikat, pesan error ditampilkan dan insert dibatalkan.

    if (findLowongan(L, P->info.kodeLowongan) != nullptr) {
        cout << "Kode lowongan " << P->info.kodeLowongan << " sudah terdaftar" << endl;
        deallocateLowongan(P);
        return;
    }
    if (isEmptyLowongan(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertLastLowongan(ListLowongan &L, adrLowongan P) {
    // I.S. : List L terdefinisi (mungkin kosong), P sudah diallocate dan kodeLowongan belum ada di L.
    // F.S. : P ditambahkan sebagai elemen terakhir pada L (L.last = P); jika kode duplikat, pesan error ditampilkan dan insert dibatalkan.

    if (findLowongan(L, P->info.kodeLowongan) != nullptr) {
        cout << "Kode lowongan " << P->info.kodeLowongan << " sudah terdaftar" << endl;
        deallocateLowongan(P);
        return;
    }
    if (isEmptyLowongan(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void deleteFirstLowongan(ListLowongan &L, adrLowongan &P) {
    // I.S. : List L terdefinisi dan tidak kosong.
    // F.S. : Elemen pertama list L dilepas dari list dan alamatnya disimpan pada P.

    if (L.first == L.last) {
        P = L.first;
        L.first = nullptr;
        L.last = nullptr;
    } else {
        P = L.first;
        L.first = L.first->next;
        L.first->prev = nullptr;
        P->next = nullptr;
    }
}

void deleteLastLowongan(ListLowongan &L, adrLowongan &P) {
    // I.S. : List L terdefinisi dan tidak kosong.
    // F.S. : Elemen terakhir list L dilepas dari list dan alamatnya disimpan pada P.

    if (L.first == L.last) {
        P = L.last;
        L.first = nullptr;
        L.last = nullptr;
    } else {
        P = L.last;
        L.last = L.last->prev;
        L.last->next = nullptr;
        P->prev = nullptr;
    }
}

void deleteAfterLowongan(ListLowongan &L, adrLowongan Prec, adrLowongan &P) {
    // I.S. : List L terdefinisi, Prec adalah elemen valid di L dan bukan elemen terakhir.
    // F.S. : Elemen setelah Prec dilepas dari list L dan alamatnya disimpan pada P.

    if (Prec == nullptr || Prec->next == nullptr) {
        P = nullptr;
    } else if (Prec->next == L.last) {
        deleteLastLowongan(L, P);
    } else {
        P = Prec->next;
        Prec->next = P->next;
        P->next->prev = Prec;
        P->next = nullptr;
        P->prev = nullptr;
    }
}

void deleteLowonganByKode(ListLowongan &L, string kode) {
    // I.S. : List L terdefinisi (mungkin kosong) dan kode lowongan target terdefinisi.
    // F.S. : Jika lowongan dengan kode tersebut ditemukan, node dilepas dari list L dan dideallocate.

    adrLowongan target = findLowongan(L, kode);
    adrLowongan hapus = nullptr;

    if (target == nullptr) {
        cout << "Lowongan dengan kode " << kode << " tidak ditemukan." << endl;
    } else {
        // relasi belum dibuat
        // bst belum dibuat
        if (target == L.first) {
            deleteFirstLowongan(L, hapus);
        } else if (target == L.last) {
            deleteLastLowongan(L, hapus);
        } else {
            deleteAfterLowongan(L, target->prev, hapus);
        }
        deallocateLowongan(hapus);
        cout << "Lowongan " << kode << " berhasil dihapus." << endl;
    }
}

/*
void deleteLowongan(ListLowongan &L, ListLamaran &L_Rel, adrBST &root, string kode) {
    // I.S. : List L, L_Rel, dan BST terdefinisi; kode lowongan target terdefinisi.
    // F.S. : Seluruh node relasi yang menunjuk ke lowongan tersebut dihapus dari L_Rel & BST, lalu node Lowongan dihapus dari L.
    // relasi & bst belum dibuat
}*/

void showDetailLowongan(adrLowongan P) {
    // I.S. : Pointer P terdefinisi (mungkin nullptr).
    // F.S. : Menampilkan detail satu lowongan ke layar jika P != nullptr.

    if (P != nullptr) {
        cout << "Kode Lowongan   : " << P->info.kodeLowongan << endl;
        cout << "Posisi          : " << P->info.posisi << endl;
        cout << "Perusahaan      : " << P->info.perusahaan << endl;
        cout << "Kuota           : " << P->info.kuota << endl;
        cout << "Min. Pengalaman : " << P->info.minPengalaman << " tahun" << endl;
        cout << "----------------------------------------" << endl;
    }
}

void showAllLowongan(ListLowongan L) {
    // I.S. : List L terdefinisi (mungkin kosong).
    // F.S. : Seluruh data lowongan (kode, posisi, perusahaan, kuota, minPengalaman) ditampilkan ke layar, atau pesan 'Data lowongan kosong' jika L kosong.

    if (isEmptyLowongan(L)) {
        cout << "Data lowongan kosong" << endl;
    } else {
        adrLowongan Q = L.first;
        int no = 1;
        cout << "=== DAFTAR LOWONGAN (" << countLowongan(L) << " posisi) ===" << endl;
        while (Q != nullptr) {
            cout << "[" << no << "]" << endl;
            showDetailLowongan(Q);
            Q = Q->next;
            no++;
        }
    }
}

int countLowongan(ListLowongan L) {
    // I.S. : List L terdefinisi (mungkin kosong).
    // F.S. : Mengembalikan jumlah total node lowongan di dalam list L.

    int jumlah = 0;
    adrLowongan Q = L.first;
    while (Q != nullptr) {
        jumlah++;
        Q = Q->next;
    }
    return jumlah;
}
