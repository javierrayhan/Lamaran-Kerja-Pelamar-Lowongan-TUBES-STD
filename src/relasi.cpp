#include "relasi.h"
#include "bst_seleksi.h"

void createListLamaran(ListLamaran &L) {
    // I.S. : List L (belum terinisialisasi).
    // F.S. : Terbentuk list kosong L dengan L.first = nullptr dan L.last = nullptr.

    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyLamaran(ListLamaran L) {
    // I.S. : List L terdefinisi (bisa kosong).
    // F.S. : Mengembalikan true jika L kosong (L.first == nullptr), dan false jika tidak.

    return L.first == nullptr && L.last == nullptr;
}

adrLamaran allocateLamaran(adrPelamar P, adrLowongan Low) {
    // I.S. : P dan Low terdefinisi (tidak nullptr).
    // F.S. : Mengembalikan alamat node lamaran baru dengan parent = P, child = Low, status = 'Pending', tahap = 'Administrasi', skorSeleksi = -1, next = prev = nullptr.

    adrLamaran R = new elmLamaran;

    R->info.status = "Pending";
    R->info.tahap = "Administrasi";
    R->info.skorSeleksi = -1;
    R->parent = P;
    R->child = Low;
    R->next = nullptr;
    R->prev = nullptr;

    return R;
}

void deallocateLamaran(adrLamaran &R) {
    // I.S. : R adalah alamat node lamaran yang valid (tidak nullptr).
    // F.S. : Memori yang ditempati node R didealokasi (delete R) dan R di-set ke nullptr.

    delete R;

    R = nullptr;
}

void insertLastLamaran(ListLamaran &L, adrLamaran R) {
    // I.S. : List L terdefinisi (mungkin kosong), R sudah dialokasi.
    // F.S. : R ditambahkan sebagai elemen terakhir pada list L (L.last = R).

    if (isEmptyLamaran(L)) {
        L.first = R;
        L.last = R;
    } else {
        R->prev = L.last;
        L.last->next = R;
        L.last = R;
    }
}

adrLamaran findLamaran(ListLamaran L_Rel, string idPel, string kodeLow) {
    // I.S. : List L_Rel terdefinisi (mungkin kosong), idPel dan kodeLow terdefinisi.
    // F.S. : Mengembalikan alamat node lamaran dengan pasangan (idPelamar, kodeLowongan) yang sesuai, atau nullptr jika tidak ditemukan.

    adrLamaran Q = L_Rel.first;
    bool found = false;

    while (Q != nullptr && !found) {
        if (Q->parent->info.idPelamar == idPel && Q->child->info.kodeLowongan == kodeLow) {
            found = true;
        } else {
            Q = Q->next;
        }
    }

    if (found) {
        return Q;
    } else {
        return nullptr;
    }
}

void hapusNodeLamaran(ListLamaran &L_Rel, adrBST &root, adrLamaran R) {
    // I.S. : L_Rel dan BST terdefinisi; R adalah node valid di L_Rel.
    // F.S. : R dihapus dari BST (jika ada), dilepas dari L_Rel, lalu didealokasi.

    if (R->info.skorSeleksi != -1) {
        deleteBST(root, R->info.skorSeleksi, R);
    }

    if (R->prev != nullptr) {
        R->prev->next = R->next;
    } else {
        L_Rel.first = R->next;
    }

    if (R->next != nullptr) {
        R->next->prev = R->prev;
    } else {
        L_Rel.last = R->prev;
    }

    R->next = nullptr;
    R->prev = nullptr;

    deallocateLamaran(R);
}

void ajukanLamaran(ListLamaran &L_Rel, adrPelamar P, adrLowongan Low) {
    // I.S. : P dan Low valid (tidak nullptr); belum ada relasi antara P dan Low di L_Rel.
    // F.S. : Node Lamaran baru dibuat. Jika cekSyaratPengalaman(P, Low) false -> status='Ditolak', skorSeleksi=0. Jika true -> status='Pending', tahap='Administrasi', skorSeleksi=-1.

    if (P == nullptr || Low == nullptr) {
        cout << "Pelamar atau lowongan tidak valid!" << endl;
        return;
    }

    if (findLamaran(L_Rel, P->info.idPelamar, Low->info.kodeLowongan) != nullptr) {
        cout << "Pelamar " << P->info.idPelamar << " sudah melamar ke " << Low->info.kodeLowongan << "!" << endl;
        return;
    }

    adrLamaran R = allocateLamaran(P, Low);

    if (!cekSyaratPengalaman(P, Low)) {
        R->info.status = "Ditolak";
        R->info.tahap = "-";
        R->info.skorSeleksi = 0;
        cout << "Lamaran ditolak otomatis: pengalaman kurang dari syarat." << endl;
    } else {
        cout << "Lamaran berhasil diajukan (Pending - Administrasi)." << endl;
    }

    insertLastLamaran(L_Rel, R);
}

void showPelamarByLowongan(ListLamaran L_Rel, string kodeLow) {
    // I.S. : List relasi L_Rel terdefinisi beserta kodeLow target.
    // F.S. : Seluruh pelamar yang melamar pada lowongan kodeLow ditampilkan ke layar, atau pesan jika belum ada.

    adrLamaran Q = L_Rel.first;
    bool valid = false;

    cout << "=== Pelamar pada lowongan " << kodeLow << " ===" << endl;

    while (Q != nullptr) {
        if (Q->child->info.kodeLowongan == kodeLow) {
            cout << Q->parent->info.idPelamar 
                << " | " << Q->parent->info.nama
                << " | " << Q->info.status 
                << " | Tahap: " << Q->info.tahap
                << " | Skor: " << Q->info.skorSeleksi
                << endl;

            valid = true;
        }

        Q = Q->next;
    }

    if (!valid) {
        cout << "Belum ada pelamar." << endl;
    }
}

void showLowonganByPelamar(ListLamaran L_Rel, string idPel) {
    // I.S. : List relasi L_Rel terdefinisi beserta idPel target.
    // F.S. : Seluruh lowongan yang dilamar pelamar idPel ditampilkan ke layar, atau pesan jika belum ada.

    adrLamaran Q = L_Rel.first;
    bool valid = false;

    cout << "=== Lowongan yang dilamar " << idPel << " ===" << endl;
    while (Q != nullptr) {
        if (Q->parent->info.idPelamar == idPel) {
            cout << Q->child->info.kodeLowongan 
                << " | " << Q->child->info.posisi
                << " | " << Q->child->info.perusahaan
                << " | " << Q->info.status 
                << " | Tahap: " << Q->info.tahap
                << " | Skor: " << Q->info.skorSeleksi << endl;

            valid = true;
        }

        Q = Q->next;
    }

    if (!valid) {
        cout << "Belum melamar ke lowongan manapun." << endl;
    }
}

void deleteLamaran(ListLamaran &L_Rel, adrBST &root, string idPel, string kodeLow) {
    // I.S. : L_Rel dan BST terdefinisi; pasangan (idPel, kodeLow) terdefinisi.
    // F.S. : Node relasi yang sesuai dihapus dari L_Rel, dan jika sudah memiliki skor di BST, node tersebut juga dihapus dari BST.

    adrLamaran R = findLamaran(L_Rel, idPel, kodeLow);

    if (R == nullptr) {
        cout << "Lamaran " << idPel << " - " << kodeLow << " tidak ditemukan!" << endl;
    } else {
        hapusNodeLamaran(L_Rel, root, R);
        cout << "Lamaran berhasil dihapus." << endl;
    }
}

void deleteLowongan(ListLowongan &L, ListLamaran &L_Rel, adrBST &root, string kode) {
    // I.S. : List L, L_Rel, dan BST terdefinisi; kode lowongan target terdefinisi.
    // F.S. : Seluruh node relasi yang menunjuk ke lowongan tersebut dihapus dari L_Rel & BST, lalu node Lowongan dihapus dari L.

    adrLowongan target = findLowongan(L, kode);
    if (target == nullptr) {
        cout << "Lowongan dengan kode " << kode << " tidak ditemukan." << endl;

        return;
    }

    adrLamaran R = L_Rel.first;
    adrLamaran nextR;

    while (R != nullptr) {
        nextR = R->next;

        if (R->child == target) {
            hapusNodeLamaran(L_Rel, root, R);
        }

        R = nextR;
    }

    adrLowongan hapus = nullptr;

    if (target == L.first) {
        deleteFirstLowongan(L, hapus);
    } else if (target == L.last) {
        deleteLastLowongan(L, hapus);
    } else {
        deleteAfterLowongan(L, target->prev, hapus);
    }

    deallocateLowongan(hapus);
    cout << "Lowongan " << kode << " dengan seluruh lamarannya berhasil dihapus." << endl;
}

void deletePelamar(ListPelamar &L_Pel, ListLamaran &L_Rel, adrBST &root, string idPel) {
    // I.S. : List L_Pel, L_Rel, dan BST terdefinisi; idPel target terdefinisi.
    // F.S. : Seluruh node relasi yang menunjuk ke pelamar tersebut dihapus dari L_Rel & BST, lalu node Pelamar dihapus dari L_Pel.

    adrPelamar target = findPelamar(L_Pel, idPel);

    if (target == nullptr) {
        cout << "Pelamar dengan ID " << idPel << " tidak ditemukan." << endl;
        return;
    }

    adrLamaran R = L_Rel.first;
    adrLamaran nextR;

    while (R != nullptr) {
        nextR = R->next;
        if (R->parent == target) {
            hapusNodeLamaran(L_Rel, root, R);
        }
        R = nextR;
    }

    adrPelamar hapus = nullptr;

    if (target == L_Pel.first) {
        deleteFirstPelamar(L_Pel, hapus);
    } else if (target == L_Pel.last) {
        deleteLastPelamar(L_Pel, hapus);
    } else {
        deleteAfterPelamar(L_Pel, target->prev, hapus);
    }

    deallocatePelamar(hapus);
    cout << "Pelamar " << idPel << " dengan seluruh lamarannya berhasil dihapus." << endl;
}


void showLowonganTerpopuler(ListLowongan L_Low, ListLamaran L_Rel) {
    // I.S. : List L_Low dan L_Rel terdefinisi.
    // F.S. : Jumlah node di L_Rel dihitung untuk setiap lowongan di L_Low, lalu lowongan dengan jumlah pelamar terbanyak ditampilkan.

    if (isEmptyLowongan(L_Low)) {
        cout << "Data lowongan kosong" << endl;
        return;
    }

    int maxJml = -1;
    adrLowongan Q = L_Low.first;
    adrLamaran R;
    int jml;

    while (Q != nullptr) {
        jml = 0;
        R = L_Rel.first;

        while (R != nullptr) {
            if (R->child == Q) {
                jml++;
            }

            R = R->next;
        }
        
        if (jml > maxJml) {
            maxJml = jml;
        }

        Q = Q->next;
    }

    cout << "=== Lowongan Terpopuler (" << maxJml << " pelamar) ===" << endl;
    Q = L_Low.first;

    while (Q != nullptr) {
        jml = 0;
        R = L_Rel.first;

        while (R != nullptr) {
            if (R->child == Q) {
                jml++;
            }

            R = R->next;
        }

        if (jml == maxJml) {
            cout << Q->info.kodeLowongan 
                << " | " << Q->info.posisi
                << " | " << Q->info.perusahaan 
                << endl;
        }

        Q = Q->next;
    }
}

void showAllPelamarWithLowongan(ListPelamar L_Pel, ListLamaran L_Rel) {
    // I.S. : List L_Pel dan L_Rel terdefinisi (mungkin kosong).
    // F.S. : Seluruh pelamar ditampilkan beserta daftar lowongan yang dilamarnya, atau pesan jika L_Pel kosong.

    if (isEmptyPelamar(L_Pel)) {
        cout << "Data pelamar kosong" << endl;
        return;
    }

    adrPelamar Q = L_Pel.first;
    adrLamaran R;
    bool valid;

    cout << "=== Seluruh Pelamar dan Lowongan yang Dilamar ===" << endl;
    
    while (Q != nullptr) {
        cout << Q->info.idPelamar << " | " << Q->info.nama << " | "
             << Q->info.pendidikanTerakhir << " | " << Q->info.pengalamanTahun << " tahun" << endl;

        valid = false;
        R = L_Rel.first;

        while (R != nullptr) {
            if (R->parent == Q) {
                cout << "    - " << R->child->info.kodeLowongan 
                    << " | " << R->child->info.posisi
                    << " | " << R->child->info.perusahaan 
                    << " | " << R->info.status
                    << " | Tahap: " << R->info.tahap 
                    << " | Skor: " << R->info.skorSeleksi 
                    << endl;
                
                valid = true;
            }

            R = R->next;
        }

        if (!valid) {
            cout << "    (belum melamar ke lowongan manapun)" << endl;
        }

        Q = Q->next;
    }
}

void showAllLowonganWithPelamar(ListLowongan L_Low, ListLamaran L_Rel) {
    // I.S. : List L_Low dan L_Rel terdefinisi (mungkin kosong).
    // F.S. : Seluruh lowongan ditampilkan beserta daftar pelamarnya, atau pesan jika L_Low kosong.

    if (isEmptyLowongan(L_Low)) {
        cout << "Data lowongan kosong" << endl;
        return;
    }

    adrLowongan Q = L_Low.first;
    adrLamaran R;
    bool valid;

    cout << "=== Seluruh Lowongan dan Pelamarnya ===" << endl;
    while (Q != nullptr) {
        cout << Q->info.kodeLowongan
            << " | " << Q->info.posisi
            << " | " << Q->info.perusahaan
            << " | Kuota: " << Q->info.kuota 
            << endl;

        valid = false;
        R = L_Rel.first;

        while (R != nullptr) {
            if (R->child == Q) {
                cout << "    - " << R->parent->info.idPelamar
                    << " | " << R->parent->info.nama
                    << " | " << R->info.status
                    << " | Tahap: " << R->info.tahap
                    << " | Skor: " << R->info.skorSeleksi 
                    << endl;
            
                    valid = true;
            }

            R = R->next;
        }

        if (!valid) {
            cout << "    (belum ada pelamar)" << endl;
        }

        Q = Q->next;
    }
}

int countLowonganByPelamar(ListLamaran L_Rel, string idPel) {
    // I.S. : List L_Rel terdefinisi (mungkin kosong), idPel terdefinisi.
    // F.S. : Mengembalikan jumlah lowongan yang dilamar oleh pelamar idPel.

    int jml = 0;
    adrLamaran R = L_Rel.first;

    while (R != nullptr) {
        if (R->parent->info.idPelamar == idPel) {
            jml++;
        }

        R = R->next;
    }

    return jml;
}

int countPelamarByLowongan(ListLamaran L_Rel, string kodeLow) {
    // I.S. : List L_Rel terdefinisi (mungkin kosong), kodeLow terdefinisi.
    // F.S. : Mengembalikan jumlah pelamar pada lowongan kodeLow.

    int jml = 0;
    adrLamaran R = L_Rel.first;

    while (R != nullptr) {
        if (R->child->info.kodeLowongan == kodeLow) {
            jml++;
        }

        R = R->next;
    }

    return jml;
}

void showPelamarBelumDiterima(ListPelamar L_Pel, ListLamaran L_Rel) {
    // I.S. : List L_Pel dan L_Rel terdefinisi.
    // F.S. : Menampilkan seluruh pelamar yang belum berstatus 'Diterima' di lowongan mana pun.

    adrPelamar Q = L_Pel.first;
    adrLamaran R;
    bool valid = false;
    bool accept;

    cout << "=== Pelamar yang Belum Diterima di Lowongan Manapun ===" << endl;
    
    while (Q != nullptr) {
        accept = false;
        R = L_Rel.first;

        while (R != nullptr && !accept) {
            if (R->parent == Q && R->info.status == "Diterima") {
                accept = true;
            }

            R = R->next;
        }

        if (!accept) {
            cout << Q->info.idPelamar
                << " | " << Q->info.nama
                << " | " << Q->info.pendidikanTerakhir
                << " | " << Q->info.pengalamanTahun
                << " tahun" 
                << endl;

            valid = true;
        }

        Q = Q->next;
    }

    if (!valid) {
        cout << "Semua pelamar sudah diterima." << endl;
    }
}

bool cekSyaratPengalaman(adrPelamar P, adrLowongan Low) {
    // I.S. : Pointer P dan Low terdefinisi (mungkin nullptr).
    // F.S. : Mengembalikan true jika pengalamanTahun pelamar >= minPengalaman lowongan, false jika tidak.

    if (P == nullptr || Low == nullptr) {
        return false;
    }
    
    return P->info.pengalamanTahun >= Low->info.minPengalaman;
}

void rekomendasiLowongan(adrPelamar P, ListLowongan L_Low) {
    // I.S. : Pointer P valid dan List L_Low terdefinisi.
    // F.S. : Menampilkan lowongan di L_Low dengan kuota > 0 dan minPengalaman <= P->info.pengalamanTahun.

    if (P == nullptr) {
        cout << "Data pelamar tidak valid!" << endl;
        return;
    }

    adrLowongan Q = L_Low.first;
    bool valid = false;

    cout << "=== Rekomendasi Lowongan untuk " << P->info.nama
         << " (Exp: " << P->info.pengalamanTahun << " tahun) ===" << endl;

    while (Q != nullptr) {
        if (Q->info.kuota > 0 && Q->info.minPengalaman <= P->info.pengalamanTahun) {
            cout << Q->info.kodeLowongan
                << " | " << Q->info.posisi
                << " | " << Q->info.perusahaan
                << " | Kuota: " << Q->info.kuota
                << " | Min. Exp: " << Q->info.minPengalaman << " tahun" 
                << endl;

            valid = true;
        }
        
        Q = Q->next;
    }

    if (!valid) {
        cout << "Tidak ada lowongan yang sesuai dengan kualifikasi saat ini." << endl;
    }
}
