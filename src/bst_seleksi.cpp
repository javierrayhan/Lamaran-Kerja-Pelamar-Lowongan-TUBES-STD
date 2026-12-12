#include "bst_seleksi.h"
#include "relasi.h"

void createTree(adrBST &root) {
    root = nullptr;
}

bool isEmptyBST(adrBST root) {
    return root == nullptr;
}

adrBST alokasiNodeBST(int skor, adrLamaran adrLam) {
    adrBST P = new NodeBST;

    P->skor = skor;
    P->lamaran = adrLam;
    P->left = nullptr;
    P->right = nullptr;

    return P;
}

void dealokasiNodeBST(adrBST &P) {
    delete P;
    P = nullptr;
}

void insertBST(adrBST &root, adrBST P) {
    if (P != nullptr) {
        if (root == nullptr) {
            root = P;
        } else if (P->skor < root->skor) {
            insertBST(root->left, P);
        } else {
            insertBST(root->right, P);
        }
    }
}

adrBST searchBST(adrBST root, int skor) {
    adrBST Q = root;

    while (Q != nullptr && Q->skor != skor) {
        if (skor < Q->skor) {
            Q = Q->left;
        } else {
            Q = Q->right;
        }
    }
    return Q;
}

adrBST findMinBST(adrBST root) {
    adrBST Q = root;

    while (Q != nullptr && Q->left != nullptr) {
        Q = Q->left;
    }
    return Q;
}

adrBST findMaxBST(adrBST root) {
    adrBST Q = root;

    while (Q != nullptr && Q->right != nullptr) {
        Q = Q->right;
    }
    return Q;
}

void deleteBST(adrBST &root, int skor, adrLamaran adrLam) {
    adrBST target;
    adrBST succ;
    int skorSucc;
    adrLamaran lamSucc;

    if (root != nullptr) {
        // Fase FIND
        if (skor < root->skor) {
            deleteBST(root->left, skor, adrLam);
        } else if (skor > root->skor || root->lamaran != adrLam) {
            // Skor sama tapi lamaran berbeda: skor kembar disimpan di kanan
            deleteBST(root->right, skor, adrLam);
        } else {
            // Fase REPLACE
            target = root;
            if (root->left == nullptr && root->right == nullptr) {
                root = nullptr;
                dealokasiNodeBST(target);
            } else if (root->left == nullptr) {
                root = root->right;
                dealokasiNodeBST(target);
            } else if (root->right == nullptr) {
                root = root->left;
                dealokasiNodeBST(target);
            } else {
                succ = findMinBST(root->right);
                skorSucc = succ->skor;
                lamSucc = succ->lamaran;
                root->skor = skorSucc;
                root->lamaran = lamSucc;
                deleteBST(root->right, skorSucc, lamSucc);
            }
        }
    }
}

void tampilNodeBST(adrBST P) {
    if (P != nullptr) {
        cout << "Skor: " << P->skor;

        if (P->lamaran != nullptr) {
            if (P->lamaran->parent != nullptr) {
                cout << " | Pelamar: " << P->lamaran->parent->info.idPelamar
                    << " - " << P->lamaran->parent->info.nama;
            }

            if (P->lamaran->child != nullptr) {
                cout << " | Lowongan: " << P->lamaran->child->info.kodeLowongan
                    << " - " << P->lamaran->child->info.posisi;
            }

            cout << " | Status: " << P->lamaran->info.status;
        }

        cout << endl;
    }
}

void inOrder(adrBST root) {
    if (root != nullptr) {
        inOrder(root->left);
        tampilNodeBST(root);
        inOrder(root->right);
    }
}

void preOrder(adrBST root) {
    if (root != nullptr) {
        tampilNodeBST(root);
        preOrder(root->left);
        preOrder(root->right);
    }
}

v#include "bst_seleksi.h"
#include "relasi.h"

// I.S. : root belum terdefinisi.
// F.S. : Terbentuk BST kosong dengan root = nullptr.
void createTree(adrBST &root) {
    root = nullptr;
}

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Mengembalikan true jika BST kosong (root == nullptr), dan false jika tidak.
bool isEmptyBST(adrBST root) {
    return root == nullptr;
}

// I.S. : skor dan pointer adrLam terdefinisi.
// F.S. : Mengembalikan node BST baru dengan skor, lamaran = adrLam, left = nullptr, right = nullptr.
adrBST alokasiNodeBST(int skor, adrLamaran adrLam) {
    adrBST P = new NodeBST;

    P->skor = skor;
    P->lamaran = adrLam;
    P->left = nullptr;
    P->right = nullptr;

    return P;
}

// I.S. : P adalah alamat node BST yang valid (tidak nullptr).
// F.S. : Memori yang ditempati node P didealokasi (delete P) dan P di-set ke nullptr.
void dealokasiNodeBST(adrBST &P) {
    delete P;
    P = nullptr;
}

// I.S. : root terdefinisi (mungkin kosong, memenuhi invariant BST); P sudah dialokasi.
// F.S. : P disisipkan pada posisi yang tepat: skor < root->skor ke kiri, skor >= root->skor ke kanan.
void insertBST(adrBST &root, adrBST P) {
    if (P != nullptr) {
        if (root == nullptr) {
            root = P;
        } else if (P->skor < root->skor) {
            insertBST(root->left, P);
        } else {
            insertBST(root->right, P);
        }
    }
}

// I.S. : root terdefinisi (mungkin kosong), skor terdefinisi.
// F.S. : Mengembalikan alamat node dengan skor == skor yang dicari, atau nullptr jika tidak ada.
adrBST searchBST(adrBST root, int skor) {
    adrBST Q = root;

    while (Q != nullptr && Q->skor != skor) {
        if (skor < Q->skor) {
            Q = Q->left;
        } else {
            Q = Q->right;
        }
    }
    return Q;
}

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Mengembalikan node dengan skor terkecil (paling kiri), atau nullptr jika pohon kosong.
adrBST findMinBST(adrBST root) {
    adrBST Q = root;

    while (Q != nullptr && Q->left != nullptr) {
        Q = Q->left;
    }
    return Q;
}

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Mengembalikan node dengan skor terbesar (paling kanan), atau nullptr jika pohon kosong.
adrBST findMaxBST(adrBST root) {
    adrBST Q = root;

    while (Q != nullptr && Q->right != nullptr) {
        Q = Q->right;
    }
    return Q;
}

// I.S. : root adalah BST valid; target (skor, adrLam) terdefinisi.
// F.S. : Fase FIND mencari node yang skor-nya sama DAN menunjuk adrLam. Fase REPLACE menghapus node
//        target: (1) daun, (2) satu anak, atau (3) dua anak diganti inorder successor (findMinBST(root->right)).
//        Jika target tidak ditemukan, pohon tidak berubah.
void deleteBST(adrBST &root, int skor, adrLamaran adrLam) {
    adrBST target;
    adrBST succ;
    int skorSucc;
    adrLamaran lamSucc;

    if (root != nullptr) {
        // Fase FIND
        if (skor < root->skor) {
            deleteBST(root->left, skor, adrLam);
        } else if (skor > root->skor || root->lamaran != adrLam) {
            // Skor sama tapi lamaran berbeda: skor kembar disimpan di kanan
            deleteBST(root->right, skor, adrLam);
        } else {
            // Fase REPLACE
            target = root;
            if (root->left == nullptr && root->right == nullptr) {
                root = nullptr;
                dealokasiNodeBST(target);
            } else if (root->left == nullptr) {
                root = root->right;
                dealokasiNodeBST(target);
            } else if (root->right == nullptr) {
                root = root->left;
                dealokasiNodeBST(target);
            } else {
                succ = findMinBST(root->right);
                skorSucc = succ->skor;
                lamSucc = succ->lamaran;
                root->skor = skorSucc;
                root->lamaran = lamSucc;
                deleteBST(root->right, skorSucc, lamSucc);
            }
        }
    }
}

// I.S. : P terdefinisi (mungkin nullptr).
// F.S. : Jika P != nullptr, menampilkan satu baris: skor, pelamar, lowongan, dan status lamaran.
void tampilNodeBST(adrBST P) {
    if (P != nullptr) {
        cout << "Skor: " << P->skor;

        if (P->lamaran != nullptr) {
            if (P->lamaran->parent != nullptr) {
                cout << " | Pelamar: " << P->lamaran->parent->info.idPelamar
                    << " - " << P->lamaran->parent->info.nama;
            }

            if (P->lamaran->child != nullptr) {
                cout << " | Lowongan: " << P->lamaran->child->info.kodeLowongan
                    << " - " << P->lamaran->child->info.posisi;
            }

            cout << " | Status: " << P->lamaran->info.status;
        }

        cout << endl;
    }
}

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Menampilkan node dengan urutan Left -> Root -> Right (skor naik).
void inOrder(adrBST root) {
    if (root != nullptr) {
        inOrder(root->left);
        tampilNodeBST(root);
        inOrder(root->right);
    }
}

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Menampilkan node dengan urutan Root -> Left -> Right.
void preOrder(adrBST root) {
    if (root != nullptr) {
        tampilNodeBST(root);
        preOrder(root->left);
        preOrder(root->right);
    }
}

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Menampilkan node dengan urutan Left -> Right -> Root.
void postOrder(adrBST root) {
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        tampilNodeBST(root);
    }
}

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Menampilkan node dengan urutan Right -> Root -> Left sehingga seluruh hasil seleksi
//        terkunjungi dari skor tertinggi ke terendah.
void reverseInOrder(adrBST root) {
    if (root != nullptr) {
        reverseInOrder(root->right);
        tampilNodeBST(root);
        reverseInOrder(root->left);
    }
}

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Mengembalikan tinggi pohon (pohon kosong = 0, satu node = 1).
int heightBST(adrBST root) {
    int tinggi = 0;
    int hKiri;
    int hKanan;

    if (root != nullptr) {
        hKiri = heightBST(root->left);
        hKanan = heightBST(root->right);

        if (hKiri > hKanan) {
            tinggi = hKiri + 1;
        } else {
            tinggi = hKanan + 1;
        }
    }

    return tinggi;
}

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Mengembalikan jumlah seluruh node dalam pohon.
int countNodesBST(adrBST root) {
    int jumlah = 0;

    if (root != nullptr) {
        jumlah = 1 + countNodesBST(root->left) + countNodesBST(root->right);
    }

    return jumlah;
}

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Menampilkan skor terendah, skor tertinggi, tinggi pohon, dan jumlah node;
//        atau pesan 'BST kosong' jika root == nullptr.
void showStatistikBST(adrBST root) {
    adrBST minNode;
    adrBST maxNode;

    if (isEmptyBST(root)) {
        cout << "BST kosong, belum ada lamaran yang dinilai." << endl;
    } else {
        minNode = findMinBST(root);
        maxNode = findMaxBST(root);

        cout << "Skor terendah : " << minNode->skor << endl;
        cout << "Skor tertinggi: " << maxNode->skor << endl;
        cout << "Tinggi pohon  : " << heightBST(root) << endl;
        cout << "Jumlah node   : " << countNodesBST(root) << endl;
    }
}

// I.S. : adrLam valid dan berstatus 'Pending' (lolos syarat pengalaman) serta belum pernah dinilai
//        (skorSeleksi == -1); skor dalam rentang 0..100.
// F.S. : adrLam->info.skorSeleksi = skor, lalu node BST dialokasi dan dimasukkan lewat insertBST().
//        Jika syarat tidak terpenuhi, ditampilkan pesan error dan BST tidak berubah.
void nilaiLamaran(adrBST &root, adrLamaran adrLam, int skor) {
    adrBST P;

    if (adrLam == nullptr) {
        cout << "Lamaran tidak ditemukan." << endl;
    } else if (adrLam->info.status != "Pending") {
        cout << "Lamaran tidak berstatus Pending, tidak bisa dinilai." << endl;
    } else if (adrLam->info.skorSeleksi != -1) {
        cout << "Lamaran ini sudah pernah dinilai." << endl;
    } else if (skor < 0 || skor > 100) {
        cout << "Skor harus dalam rentang 0-100." << endl;
    } else {
        adrLam->info.skorSeleksi = skor;
        P = alokasiNodeBST(skor, adrLam);
        insertBST(root, P);

        cout << "Skor " << skor << " berhasil dicatat dan dimasukkan ke BST." << endl;
    }
}

// I.S. : root BST valid, Low valid, urutan terdefinisi (awal 0).
// F.S. : Node milik Low ditelusuri dari skor tertinggi ke terendah; urutan bertambah tiap node milik Low,
//        peringkat ditampilkan, status = 'Diterima' jika urutan <= kuota, selain itu 'Ditolak'.
void rankingKuota(adrBST root, adrLowongan Low, int &urutan) {
    if (root != nullptr) {

        rankingKuota(root->right, Low, urutan);

        if (root->lamaran != nullptr && root->lamaran->child == Low) {
            urutan = urutan + 1;

            if (urutan <= Low->info.kuota) {
                root->lamaran->info.status = "Diterima";
            } else {
                root->lamaran->info.status = "Ditolak";
            }

            cout << "#" << urutan << " ";
            tampilNodeBST(root);
        }

        rankingKuota(root->left, Low, urutan);
    }
}

// I.S. : root adalah BST valid dan Low menunjuk lowongan target dengan kuota K > 0.
// F.S. : Reverse InOrder pada BST, memfilter node dengan lamaran->child == Low, menampilkan peringkat
//        #1..N, mengubah status K pelamar teratas menjadi 'Diterima' dan sisanya 'Ditolak'.
void seleksiKuotaLowongan(adrBST root, adrLowongan Low) {
    int urutan = 0;

    if (Low == nullptr) {
        cout << "Lowongan tidak ditemukan." << endl;
    } else if (Low->info.kuota <= 0) {
        cout << "Kuota lowongan ini 0, tidak ada yang bisa diterima." << endl;
    } else {
        cout << "=== Ranking Pelamar " << Low->info.kodeLowongan
            << " (kuota " << Low->info.kuota << ") ===" << endl;
        
            rankingKuota(root, Low, urutan);
#include "bst_seleksi.h"
#include "relasi.h"

// I.S. : root belum terdefinisi.
// F.S. : Terbentuk BST kosong dengan root = nullptr.
void createTree(adrBST &root) {
    root = nullptr;
}

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Mengembalikan true jika BST kosong (root == nullptr), dan false jika tidak.
bool isEmptyBST(adrBST root) {
    return root == nullptr;
}

// I.S. : skor dan pointer adrLam terdefinisi.
// F.S. : Mengembalikan node BST baru dengan skor, lamaran = adrLam, left = nullptr, right = nullptr.
adrBST alokasiNodeBST(int skor, adrLamaran adrLam) {
    adrBST P = new NodeBST;

    P->skor = skor;
    P->lamaran = adrLam;
    P->left = nullptr;
    P->right = nullptr;

    return P;
}

// I.S. : P adalah alamat node BST yang valid (tidak nullptr).
// F.S. : Memori yang ditempati node P didealokasi (delete P) dan P di-set ke nullptr.
void dealokasiNodeBST(adrBST &P) {
    delete P;
    P = nullptr;
}

// I.S. : root terdefinisi (mungkin kosong, memenuhi invariant BST); P sudah dialokasi.
// F.S. : P disisipkan pada posisi yang tepat: skor < root->skor ke kiri, skor >= root->skor ke kanan.
void insertBST(adrBST &root, adrBST P) {
    if (P != nullptr) {
        if (root == nullptr) {
            root = P;
        } else if (P->skor < root->skor) {
            insertBST(root->left, P);
        } else {
            insertBST(root->right, P);
        }
    }
}

// I.S. : root terdefinisi (mungkin kosong), skor terdefinisi.
// F.S. : Mengembalikan alamat node dengan skor == skor yang dicari, atau nullptr jika tidak ada.
adrBST searchBST(adrBST root, int skor) {
    adrBST Q = root;

    while (Q != nullptr && Q->skor != skor) {
        if (skor < Q->skor) {
            Q = Q->left;
        } else {
            Q = Q->right;
        }
    }
    return Q;
}

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Mengembalikan node dengan skor terkecil (paling kiri), atau nullptr jika pohon kosong.
adrBST findMinBST(adrBST root) {
    adrBST Q = root;

    while (Q != nullptr && Q->left != nullptr) {
        Q = Q->left;
    }
    return Q;
}

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Mengembalikan node dengan skor terbesar (paling kanan), atau nullptr jika pohon kosong.
adrBST findMaxBST(adrBST root) {
    adrBST Q = root;

    while (Q != nullptr && Q->right != nullptr) {
        Q = Q->right;
    }
    return Q;
}

// I.S. : root adalah BST valid; target (skor, adrLam) terdefinisi.
// F.S. : Fase FIND mencari node yang skor-nya sama DAN menunjuk adrLam. Fase REPLACE menghapus node
//        target: (1) daun, (2) satu anak, atau (3) dua anak diganti inorder successor (findMinBST(root->right)).
//        Jika target tidak ditemukan, pohon tidak berubah.
void deleteBST(adrBST &root, int skor, adrLamaran adrLam) {
    adrBST target;
    adrBST succ;
    int skorSucc;
    adrLamaran lamSucc;

    if (root != nullptr) {
        // Fase FIND
        if (skor < root->skor) {
            deleteBST(root->left, skor, adrLam);
        } else if (skor > root->skor || root->lamaran != adrLam) {
            // Skor sama tapi lamaran berbeda: skor kembar disimpan di kanan
            deleteBST(root->right, skor, adrLam);
        } else {
            // Fase REPLACE
            target = root;
            if (root->left == nullptr && root->right == nullptr) {
                root = nullptr;
                dealokasiNodeBST(target);
            } else if (root->left == nullptr) {
                root = root->right;
                dealokasiNodeBST(target);
            } else if (root->right == nullptr) {
                root = root->left;
                dealokasiNodeBST(target);
            } else {
                succ = findMinBST(root->right);
                skorSucc = succ->skor;
                lamSucc = succ->lamaran;
                root->skor = skorSucc;
                root->lamaran = lamSucc;
                deleteBST(root->right, skorSucc, lamSucc);
            }
        }
    }
}

// I.S. : P terdefinisi (mungkin nullptr).
// F.S. : Jika P != nullptr, menampilkan satu baris: skor, pelamar, lowongan, dan status lamaran.
void tampilNodeBST(adrBST P) {
    if (P != nullptr) {
        cout << "Skor: " << P->skor;

        if (P->lamaran != nullptr) {
            if (P->lamaran->parent != nullptr) {
                cout << " | Pelamar: " << P->lamaran->parent->info.idPelamar
                    << " - " << P->lamaran->parent->info.nama;
            }

            if (P->lamaran->child != nullptr) {
                cout << " | Lowongan: " << P->lamaran->child->info.kodeLowongan
                    << " - " << P->lamaran->child->info.posisi;
            }

            cout << " | Status: " << P->lamaran->info.status;
        }

        cout << endl;
    }
}

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Menampilkan node dengan urutan Left -> Root -> Right (skor naik).
void inOrder(adrBST root) {
    if (root != nullptr) {
        inOrder(root->left);
        tampilNodeBST(root);
        inOrder(root->right);
    }
}

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Menampilkan node dengan urutan Root -> Left -> Right.
void preOrder(adrBST root) {
    if (root != nullptr) {
        tampilNodeBST(root);
        preOrder(root->left);
        preOrder(root->right);
    }
}

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Menampilkan node dengan urutan Left -> Right -> Root.
void postOrder(adrBST root) {
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        tampilNodeBST(root);
    }
}

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Menampilkan node dengan urutan Right -> Root -> Left sehingga seluruh hasil seleksi
//        terkunjungi dari skor tertinggi ke terendah.
void reverseInOrder(adrBST root) {
    if (root != nullptr) {
        reverseInOrder(root->right);
        tampilNodeBST(root);
        reverseInOrder(root->left);
    }
}

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Mengembalikan tinggi pohon (pohon kosong = 0, satu node = 1).
int heightBST(adrBST root) {
    int tinggi = 0;
    int hKiri;
    int hKanan;

    if (root != nullptr) {
        hKiri = heightBST(root->left);
        hKanan = heightBST(root->right);

        if (hKiri > hKanan) {
            tinggi = hKiri + 1;
        } else {
            tinggi = hKanan + 1;
        }
    }

    return tinggi;
}

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Mengembalikan jumlah seluruh node dalam pohon.
int countNodesBST(adrBST root) {
    int jumlah = 0;

    if (root != nullptr) {
        jumlah = 1 + countNodesBST(root->left) + countNodesBST(root->right);
    }

    return jumlah;
}

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Menampilkan skor terendah, skor tertinggi, tinggi pohon, dan jumlah node;
//        atau pesan 'BST kosong' jika root == nullptr.
void showStatistikBST(adrBST root) {
    adrBST minNode;
    adrBST maxNode;

    if (isEmptyBST(root)) {
        cout << "BST kosong, belum ada lamaran yang dinilai." << endl;
    } else {
        minNode = findMinBST(root);
        maxNode = findMaxBST(root);

        cout << "Skor terendah : " << minNode->skor << endl;
        cout << "Skor tertinggi: " << maxNode->skor << endl;
        cout << "Tinggi pohon  : " << heightBST(root) << endl;
        cout << "Jumlah node   : " << countNodesBST(root) << endl;
    }
}

// I.S. : adrLam valid dan berstatus 'Pending' (lolos syarat pengalaman) serta belum pernah dinilai
//        (skorSeleksi == -1); skor dalam rentang 0..100.
// F.S. : adrLam->info.skorSeleksi = skor, lalu node BST dialokasi dan dimasukkan lewat insertBST().
//        Jika syarat tidak terpenuhi, ditampilkan pesan error dan BST tidak berubah.
void nilaiLamaran(adrBST &root, adrLamaran adrLam, int skor) {
    adrBST P;

    if (adrLam == nullptr) {
        cout << "Lamaran tidak ditemukan." << endl;
    } else if (adrLam->info.status != "Pending") {
        cout << "Lamaran tidak berstatus Pending, tidak bisa dinilai." << endl;
    } else if (adrLam->info.skorSeleksi != -1) {
        cout << "Lamaran ini sudah pernah dinilai." << endl;
    } else if (skor < 0 || skor > 100) {
        cout << "Skor harus dalam rentang 0-100." << endl;
    } else {
        adrLam->info.skorSeleksi = skor;
        P = alokasiNodeBST(skor, adrLam);
        insertBST(root, P);

        cout << "Skor " << skor << " berhasil dicatat dan dimasukkan ke BST." << endl;
    }
}

// I.S. : root BST valid, Low valid, urutan terdefinisi (awal 0).
// F.S. : Node milik Low ditelusuri dari skor tertinggi ke terendah; urutan bertambah tiap node milik Low,
//        peringkat ditampilkan, status = 'Diterima' jika urutan <= kuota, selain itu 'Ditolak'.
void rankingKuota(adrBST root, adrLowongan Low, int &urutan) {
    if (root != nullptr) {

        rankingKuota(root->right, Low, urutan);

        if (root->lamaran != nullptr && root->lamaran->child == Low) {
            urutan = urutan + 1;

            if (urutan <= Low->info.kuota) {
                root->lamaran->info.status = "Diterima";
            } else {
                root->lamaran->info.status = "Ditolak";
            }

            cout << "#" << urutan << " ";
            tampilNodeBST(root);
        }

        rankingKuota(root->left, Low, urutan);
    }
}

// I.S. : root adalah BST valid dan Low menunjuk lowongan target dengan kuota K > 0.
// F.S. : Reverse InOrder pada BST, memfilter node dengan lamaran->child == Low, menampilkan peringkat
//        #1..N, mengubah status K pelamar teratas menjadi 'Diterima' dan sisanya 'Ditolak'.
void seleksiKuotaLowongan(adrBST root, adrLowongan Low) {
    int urutan = 0;

    if (Low == nullptr) {
        cout << "Lowongan tidak ditemukan." << endl;
    } else if (Low->info.kuota <= 0) {
        cout << "Kuota lowongan ini 0, tidak ada yang bisa diterima." << endl;
    } else {
        cout << "=== Ranking Pelamar " << Low->info.kodeLowongan
            << " (kuota " << Low->info.kuota << ") ===" << endl;
        
            rankingKuota(root, Low, urutan);

        if (urutan == 0) {
            cout << "Belum ada lamaran bernilai untuk lowongan ini." << endl;
        }
    }
}
        if (urutan == 0) {
            cout << "Belum ada lamaran bernilai untuk lowongan ini." << endl;
        }
    }
}oid postOrder(adrBST root) {
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        tampilNodeBST(root);
    }
}

void reverseInOrder(adrBST root) {
    if (root != nullptr) {
        reverseInOrder(root->right);
        tampilNodeBST(root);
        reverseInOrder(root->left);
    }
}

int heightBST(adrBST root) {
    int tinggi = 0;
    int hKiri;
    int hKanan;

    if (root != nullptr) {
        hKiri = heightBST(root->left);
        hKanan = heightBST(root->right);

        if (hKiri > hKanan) {
            tinggi = hKiri + 1;
        } else {
            tinggi = hKanan + 1;
        }
    }

    return tinggi;
}

int countNodesBST(adrBST root) {
    int jumlah = 0;

    if (root != nullptr) {
        jumlah = 1 + countNodesBST(root->left) + countNodesBST(root->right);
    }

    return jumlah;
}

void showStatistikBST(adrBST root) {
    adrBST minNode;
    adrBST maxNode;

    if (isEmptyBST(root)) {
        cout << "BST kosong, belum ada lamaran yang dinilai." << endl;
    } else {
        minNode = findMinBST(root);
        maxNode = findMaxBST(root);

        cout << "Skor terendah : " << minNode->skor << endl;
        cout << "Skor tertinggi: " << maxNode->skor << endl;
        cout << "Tinggi pohon  : " << heightBST(root) << endl;
        cout << "Jumlah node   : " << countNodesBST(root) << endl;
    }
}

void nilaiLamaran(adrBST &root, adrLamaran adrLam, int skor) {
    adrBST P;

    if (adrLam == nullptr) {
        cout << "Lamaran tidak ditemukan." << endl;
    } else if (adrLam->info.status != "Pending") {
        cout << "Lamaran tidak berstatus Pending, tidak bisa dinilai." << endl;
    } else if (adrLam->info.skorSeleksi != -1) {
        cout << "Lamaran ini sudah pernah dinilai." << endl;
    } else if (skor < 0 || skor > 100) {
        cout << "Skor harus dalam rentang 0-100." << endl;
    } else {
        adrLam->info.skorSeleksi = skor;
        P = alokasiNodeBST(skor, adrLam);
        insertBST(root, P);

        cout << "Skor " << skor << " berhasil dicatat dan dimasukkan ke BST." << endl;
    }
}

void rankingKuota(adrBST root, adrLowongan Low, int &urutan) {
    if (root != nullptr) {

        rankingKuota(root->right, Low, urutan);

        if (root->lamaran != nullptr && root->lamaran->child == Low) {
            urutan = urutan + 1;

            if (urutan <= Low->info.kuota) {
                root->lamaran->info.status = "Diterima";
            } else {
                root->lamaran->info.status = "Ditolak";
            }

            cout << "#" << urutan << " ";
            tampilNodeBST(root);
        }

        rankingKuota(root->left, Low, urutan);
    }
}

void seleksiKuotaLowongan(adrBST root, adrLowongan Low) {
    int urutan = 0;

    if (Low == nullptr) {
        cout << "Lowongan tidak ditemukan." << endl;
    } else if (Low->info.kuota <= 0) {
        cout << "Kuota lowongan ini 0, tidak ada yang bisa diterima." << endl;
    } else {
        cout << "=== Ranking Pelamar " << Low->info.kodeLowongan
            << " (kuota " << Low->info.kuota << ") ===" << endl;
        
            rankingKuota(root, Low, urutan);

        if (urutan == 0) {
            cout << "Belum ada lamaran bernilai untuk lowongan ini." << endl;
        }
    }
}
