#ifndef BST_SELEKSI_H
#define BST_SELEKSI_H

#include <iostream>
#include <string>
#include "pelamar.h"
#include "lowongan.h"
using namespace std;

struct elmLamaran;
typedef elmLamaran *adrLamaran;

struct NodeBST;
typedef NodeBST *adrBST;

struct NodeBST {
    int skor;
    adrLamaran lamaran;
    adrBST left;
    adrBST right;
};

// I.S. : root belum terdefinisi.
// F.S. : Terbentuk BST kosong dengan root = nullptr.
void createTree(adrBST &root);

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Mengembalikan true jika BST kosong (root == nullptr), dan false jika tidak.
bool isEmptyBST(adrBST root);

// I.S. : skor dan pointer adrLam terdefinisi.
// F.S. : Mengembalikan node BST baru dengan skor, lamaran = adrLam, left = nullptr, right = nullptr.
adrBST alokasiNodeBST(int skor, adrLamaran adrLam);

// I.S. : P adalah alamat node BST yang valid (tidak nullptr).
// F.S. : Memori yang ditempati node P didealokasi (delete P) dan P di-set ke nullptr.
void dealokasiNodeBST(adrBST &P);

// I.S. : root terdefinisi (mungkin kosong, memenuhi invariant BST); P sudah dialokasi.
// F.S. : P disisipkan pada posisi yang tepat: skor < root->skor ke kiri, skor >= root->skor ke kanan.
void insertBST(adrBST &root, adrBST P);

// I.S. : root terdefinisi (mungkin kosong), skor terdefinisi.
// F.S. : Mengembalikan alamat node dengan skor == skor yang dicari, atau nullptr jika tidak ada.
adrBST searchBST(adrBST root, int skor);

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Mengembalikan node dengan skor terkecil (paling kiri), atau nullptr jika pohon kosong.
adrBST findMinBST(adrBST root);

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Mengembalikan node dengan skor terbesar (paling kanan), atau nullptr jika pohon kosong.
adrBST findMaxBST(adrBST root);

// I.S. : root adalah BST valid; target (skor, adrLam) terdefinisi.
// F.S. : Fase FIND mencari node yang skor-nya sama DAN menunjuk adrLam. Fase REPLACE menghapus node
//        target: (1) daun, (2) satu anak, atau (3) dua anak diganti inorder successor (findMinBST(root->right)).
//        Jika target tidak ditemukan, pohon tidak berubah.
void deleteBST(adrBST &root, int skor, adrLamaran adrLam);

// ===================== TRAVERSAL & STATISTIK =====================

// I.S. : P terdefinisi (mungkin nullptr).
// F.S. : Jika P != nullptr, menampilkan satu baris: skor, pelamar, lowongan, dan status lamaran.
void tampilNodeBST(adrBST P);

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Menampilkan node dengan urutan Left -> Root -> Right (skor naik).
void inOrder(adrBST root);

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Menampilkan node dengan urutan Root -> Left -> Right.
void preOrder(adrBST root);

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Menampilkan node dengan urutan Left -> Right -> Root.
void postOrder(adrBST root);

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Menampilkan node dengan urutan Right -> Root -> Left sehingga seluruh hasil seleksi
//        terkunjungi dari skor tertinggi ke terendah.
void reverseInOrder(adrBST root);

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Mengembalikan tinggi pohon (pohon kosong = 0, satu node = 1).
int heightBST(adrBST root);

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Mengembalikan jumlah seluruh node dalam pohon.
int countNodesBST(adrBST root);

// I.S. : root terdefinisi (mungkin kosong).
// F.S. : Menampilkan skor terendah, skor tertinggi, tinggi pohon, dan jumlah node;
//        atau pesan 'BST kosong' jika root == nullptr.
void showStatistikBST(adrBST root);

// I.S. : adrLam valid dan berstatus 'Pending' (lolos syarat pengalaman) serta belum pernah dinilai
//        (skorSeleksi == -1); skor dalam rentang 0..100.
// F.S. : adrLam->info.skorSeleksi = skor, lalu node BST dialokasi dan dimasukkan lewat insertBST().
//        Jika syarat tidak terpenuhi, ditampilkan pesan error dan BST tidak berubah.
void nilaiLamaran(adrBST &root, adrLamaran adrLam, int skor);

// I.S. : root BST valid, Low valid, urutan terdefinisi (awal 0).
// F.S. : Node milik Low ditelusuri dari skor tertinggi ke terendah; urutan bertambah tiap node milik Low,
//        peringkat ditampilkan, status = 'Diterima' jika urutan <= kuota, selain itu 'Ditolak'.
void rankingKuota(adrBST root, adrLowongan Low, int &urutan);

// I.S. : root adalah BST valid dan Low menunjuk lowongan target dengan kuota K > 0.
// F.S. : Reverse InOrder pada BST, memfilter node dengan lamaran->child == Low, menampilkan peringkat
//        #1..N, mengubah status K pelamar teratas menjadi 'Diterima' dan sisanya 'Ditolak'.
void seleksiKuotaLowongan(adrBST root, adrLowongan Low);

#endif
