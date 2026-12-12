#include "menu.h"

void menuUtama(ListPelamar &L_Pelamar, ListLowongan &L_Lowongan, ListLamaran &L_Lamaran, adrBST &root) {
    infotypePelamar dataPel;
    infotypeLowongan dataLow;
    int pilihan = -1;

    while (pilihan != 0) {
        cout << "\n----------------------------------------------" << endl;
        cout << "                   MENU UTAMA                   " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "1. Kelola Data Pelamar          " << endl;
        cout << "2. Kelola Data Lowongan         " << endl;
        cout << "3. Transaksi Pengajuan Lamaran  " << endl;
        cout << "4. Penilaian & Ranking BST      " << endl;
        cout << "5. Laporan & Analitik Sistem    " << endl;
        cout << "6. Load Semua Data Dummy (Pelamar, Lowongan, Lamaran)" << endl;
        cout << "0. Keluar" << endl;
        cout << "----------------------------------------------" << endl;
        cout << "Pilih menu [0-6]: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                menuPelamar(L_Pelamar, L_Lowongan, L_Lamaran, root);
                break;
            case 2:
                menuLowongan(L_Lowongan, L_Lamaran, root);
                break;
            case 3:
                menuLamaran(L_Pelamar, L_Lowongan, L_Lamaran, root);
                break;
            case 4:
                menuSeleksiBST(L_Lowongan, L_Lamaran, root);
                break;
            case 5:
                menuLaporan(L_Pelamar, L_Lowongan, L_Lamaran);
                break;
            case 6:
                if (findPelamar(L_Pelamar, "PLM01") == nullptr) {
                    dataPel.idPelamar = "PLM01";
                    dataPel.nama = "Budi_Santoso";
                    dataPel.pendidikanTerakhir = "S1";
                    dataPel.pengalamanTahun = 3;
                    insertLastPelamar(L_Pelamar, allocatePelamar(dataPel));
                }
                if (findPelamar(L_Pelamar, "PLM02") == nullptr) {
                    dataPel.idPelamar = "PLM02";
                    dataPel.nama = "Sari_Rahmawati";
                    dataPel.pendidikanTerakhir = "S1";
                    dataPel.pengalamanTahun = 1;
                    insertLastPelamar(L_Pelamar, allocatePelamar(dataPel));
                }
                if (findPelamar(L_Pelamar, "PLM03") == nullptr) {
                    dataPel.idPelamar = "PLM03";
                    dataPel.nama = "Andi_Pratama";
                    dataPel.pendidikanTerakhir = "D3";
                    dataPel.pengalamanTahun = 0;
                    insertLastPelamar(L_Pelamar, allocatePelamar(dataPel));
                }
                if (findPelamar(L_Pelamar, "PLM04") == nullptr) {
                    dataPel.idPelamar = "PLM04";
                    dataPel.nama = "Dina_Amelia";
                    dataPel.pendidikanTerakhir = "S2";
                    dataPel.pengalamanTahun = 4;
                    insertLastPelamar(L_Pelamar, allocatePelamar(dataPel));
                }

                if (findLowongan(L_Lowongan, "LOW01") == nullptr) {
                    dataLow.kodeLowongan = "LOW01";
                    dataLow.posisi = "Backend_Engineer";
                    dataLow.perusahaan = "GoTo";
                    dataLow.kuota = 2;
                    dataLow.minPengalaman = 2;
                    insertLastLowongan(L_Lowongan, allocateLowongan(dataLow));
                }
                if (findLowongan(L_Lowongan, "LOW02") == nullptr) {
                    dataLow.kodeLowongan = "LOW02";
                    dataLow.posisi = "UI_UX_Designer";
                    dataLow.perusahaan = "Traveloka";
                    dataLow.kuota = 1;
                    dataLow.minPengalaman = 1;
                    insertLastLowongan(L_Lowongan, allocateLowongan(dataLow));
                }
                if (findLowongan(L_Lowongan, "LOW03") == nullptr) {
                    dataLow.kodeLowongan = "LOW03";
                    dataLow.posisi = "Junior_QA";
                    dataLow.perusahaan = "Shopee";
                    dataLow.kuota = 3;
                    dataLow.minPengalaman = 0;
                    insertLastLowongan(L_Lowongan, allocateLowongan(dataLow));
                }

                ajukanLamaran(L_Lamaran, findPelamar(L_Pelamar, "PLM01"), findLowongan(L_Lowongan, "LOW01"));
                ajukanLamaran(L_Lamaran, findPelamar(L_Pelamar, "PLM03"), findLowongan(L_Lowongan, "LOW01"));
                ajukanLamaran(L_Lamaran, findPelamar(L_Pelamar, "PLM02"), findLowongan(L_Lowongan, "LOW02"));
                ajukanLamaran(L_Lamaran, findPelamar(L_Pelamar, "PLM04"), findLowongan(L_Lowongan, "LOW01"));
                ajukanLamaran(L_Lamaran, findPelamar(L_Pelamar, "PLM04"), findLowongan(L_Lowongan, "LOW03"));

                cout << "Semua data dummy (Pelamar, Lowongan, dan Lamaran) selesai diproses!" << endl;
                break;
            case 0:
                break;
            default:
                cout << "[Error] Pilihan tidak valid, coba lagi." << endl;
                break;
        }
    }
}

void menuPelamar(ListPelamar &L_Pelamar, ListLowongan L_Lowongan, ListLamaran &L_Lamaran, adrBST &root) {
    int pilihan = -1;
    int subPilihan;
    infotypePelamar data;
    adrPelamar P;
    string id;

    while (pilihan != 0) {
        cout << "\n----------------------------------------------" << endl;
        cout << "                 KELOLA PELAMAR                 " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "1. Tambah Pelamar          " << endl;
        cout << "2. Tampilkan & Cari Pelamar       " << endl;
        cout << "3. Hapus Pelamar (by ID)   " << endl;
        cout << "4. Rekomendasi Lowongan           " << endl;
        cout << "0. Kembali ke Menu Utama           " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "Pilih opsi [0-4]: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                cout << "ID Pelamar (cth: PLM01) : ";
                cin >> data.idPelamar;

                if (findPelamar(L_Pelamar, data.idPelamar) != nullptr) {
                    cout << "ID Pelamar sudah terdaftar!" << endl;
                } else {
                    cout << "Nama (tanpa spasi)      : ";
                    cin >> data.nama;
                    cout << "Pendidikan Terakhir     : ";
                    cin >> data.pendidikanTerakhir;
                    cout << "Pengalaman (tahun)      : ";
                    cin >> data.pengalamanTahun;

                    cout << "Pilih metode penyisipan ([1] Awal List / [2] Akhir List): ";
                    cin >> subPilihan;

                    P = allocatePelamar(data);
                    if (subPilihan == 1) {
                        insertFirstPelamar(L_Pelamar, P);
                        cout << "Pelamar berhasil ditambah di awal list." << endl;
                    } else if (subPilihan == 2) {
                        insertLastPelamar(L_Pelamar, P);
                        cout << "Pelamar berhasil ditambah di akhir list." << endl;
                    } else {
                        delete P; // Mencegah memory leak jika input sub-pilihan salah
                        cout << "Metode tidak valid, penambahan dibatalkan." << endl;
                    }

                }
                break;

            case 2:
               cout << "Pilih mode ([1] Semua Pelamar / [2] Cari by ID): ";
                cin >> subPilihan;

                if (subPilihan == 1) {
                    showAllPelamar(L_Pelamar);
                    cout << "Total pelamar terdaftar: " << countPelamar(L_Pelamar) << " orang." << endl;
                } else if (subPilihan == 2) {
                    cout << "Masukkan ID Pelamar yang dicari: ";
                    cin >> id;
                    P = findPelamar(L_Pelamar, id);

                    if (P != nullptr) {
                        showDetailPelamar(P);
                    } else {
                        cout << "Pelamar tidak ditemukan." << endl;
                    }
                } else {
                    cout << "Mode tampilan tidak valid." << endl;
                }
                break;

            case 3:
                cout << "Masukkan ID Pelamar yang dihapus: ";
                cin >> id;
                deletePelamar(L_Pelamar, L_Lamaran, root, id);

            case 4:
                cout << "Masukkan ID Pelamar: ";
                cin >> id;
                P = findPelamar(L_Pelamar, id);
                rekomendasiLowongan(P, L_Lowongan);

                break;

            case 0:
                break;

            default:
                cout << "Pilihan tidak valid, coba lagi." << endl;
                break;
        }
    }
}

void menuLowongan(ListLowongan &L_Lowongan, ListLamaran &L_Lamaran, adrBST &root) {
    int pilihan = -1;
    int subPilihan;
    infotypeLowongan data;
    adrLowongan Low;
    string kode;

    while (pilihan != 0) {
        cout << "\n----------------------------------------------" << endl;
        cout << "                KELOLA LOWONGAN               " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "1. Tambah Lowongan                 " << endl;
        cout << "2. Tampilkan & Cari Lowongan       " << endl;
        cout << "3. Hapus Lowongan (by Kode)        " << endl;
        cout << "0. Kembali ke Menu Utama           " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "Pilih opsi [0-3]: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                cout << "Kode Lowongan (cth: LOW01) : ";
                cin >> data.kodeLowongan;

                if (findLowongan(L_Lowongan, data.kodeLowongan) != nullptr) {
                    cout << "Kode Lowongan sudah terdaftar!" << endl;
                } else {
                    cout << "Posisi (tanpa spasi)       : ";
                    cin >> data.posisi;
                    cout << "Perusahaan (tanpa spasi)   : ";
                    cin >> data.perusahaan;
                    cout << "Kuota Penerimaan           : ";
                    cin >> data.kuota;
                    cout << "Minimal Pengalaman (tahun) : ";
                    cin >> data.minPengalaman;

                    cout << "Pilih metode penyisipan ([1] Awal List / [2] Akhir List): ";
                    cin >> subPilihan;

                    Low = allocateLowongan(data);
                    if (subPilihan == 1) {
                        insertFirstLowongan(L_Lowongan, Low);
                        cout << "Lowongan berhasil ditambah di awal list." << endl;
                    } else if (subPilihan == 2) {
                        insertLastLowongan(L_Lowongan, Low);
                        cout << "Lowongan berhasil ditambah di akhir list." << endl;
                    } else {
                        delete Low;
                        cout << "Metode tidak valid, penambahan dibatalkan." << endl;
                    }
                }
                break;

            case 2:
                cout << "Pilih mode ([1] Semua Lowongan / [2] Cari by Kode): ";
                cin >> subPilihan;

                if (subPilihan == 1) {
                    showAllLowongan(L_Lowongan);
                    cout << "Total lowongan tersedia: " << countLowongan(L_Lowongan) << " posisi." << endl;
                } else if (subPilihan == 2) {
                    cout << "Masukkan Kode Lowongan yang dicari: ";
                    cin >> kode;
                    Low = findLowongan(L_Lowongan, kode);

                    if (Low != nullptr) {
                        showDetailLowongan(Low);
                    } else {
                        cout << "Lowongan tidak ditemukan." << endl;
                    }
                } else {
                    cout << "Mode tampilan tidak valid." << endl;
                }
                break;

            case 3:
               cout << "Masukkan Kode Lowongan yang dihapus: ";
                cin >> kode;
                deleteLowongan(L_Lowongan, L_Lamaran, root, kode);
                break;

            case 0:
                break;

            default:
                cout << "Pilihan tidak valid, coba lagi." << endl;
                break;
        }
    }
}

// I.S. : Program menunggu masukan angka dari keyboard.
// F.S. : angka berisi bilangan yang diketik user. Jika yang diketik bukan angka, input dibersihkan dan
//        angka = -1 (dianggap pilihan tidak valid) agar program tidak berputar tanpa henti.
//        Jika input sudah habis (EOF), angka = 0 sehingga menu berhenti.
void bacaAngka(int &angka) {
    bool habis;

    cin >> angka;
    if (cin.fail()) {
        habis = cin.eof();
        cin.clear();
        cin.ignore(1000, '\n');
        if (habis) {
            angka = 0;
        } else {
            angka = -1;
        }
    }
}

// I.S. : ListPelamar, ListLowongan, ListLamaran, dan root BST terdefinisi (mungkin kosong).
// F.S. : Menjalankan loop sub-menu transaksi lamaran (ajukan, cek & lihat relasi, batalkan/hapus)
//        sampai user memilih 0 untuk kembali ke menu utama.
void menuLamaran(ListPelamar L_Pelamar, ListLowongan L_Lowongan, ListLamaran &L_Lamaran, adrBST &root) {
    int pilihan = -1;
    int mode;
    string idPel, kodeLow;
    adrPelamar P;
    adrLowongan Low;
    adrLamaran R;

    while (pilihan != 0) {
        cout << "\n----------------------------------------------" << endl;
        cout << "          TRANSAKSI PENGAJUAN LAMARAN         " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "1. Ajukan Lamaran Baru             " << endl;
        cout << "2. Cek & Lihat Relasi Lamaran      " << endl;
        cout << "3. Batalkan / Hapus Lamaran        " << endl;
        cout << "0. Kembali ke Menu Utama           " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "Pilih opsi [0-3]: ";
        bacaAngka(pilihan);

        switch (pilihan) {
            case 1:
                if (isEmptyPelamar(L_Pelamar) || isEmptyLowongan(L_Lowongan)) {
                    cout << "Data pelamar atau lowongan masih kosong!" << endl;
                } else {
                    cout << "Masukkan ID Pelamar    : ";
                    cin >> idPel;
                    cout << "Masukkan Kode Lowongan : ";
                    cin >> kodeLow;

                    P = findPelamar(L_Pelamar, idPel);
                    Low = findLowongan(L_Lowongan, kodeLow);

                    if (P == nullptr) {
                        cout << "ID Pelamar tidak ditemukan!" << endl;
                    } else if (Low == nullptr) {
                        cout << "Kode Lowongan tidak ditemukan!" << endl;
                    } else if (findLamaran(L_Lamaran, idPel, kodeLow) != nullptr) {
                        cout << "Pelamar " << idPel << " sudah melamar ke lowongan " << kodeLow << "!" << endl;
                    } else {
                        ajukanLamaran(L_Lamaran, P, Low);
                    }
                }
                break;

            case 2:
                cout << "Pilih sudut pandang pencarian:" << endl;
                cout << "[1] Cek Pasangan Pelamar-Lowongan" << endl;
                cout << "[2] Daftar Lamaran Pelamar" << endl;
                cout << "[3] Daftar Pelamar di Lowongan" << endl;
                cout << "Pilihan [1-3]: ";
                bacaAngka(mode);

                if (mode == 1) {
                    cout << "Masukkan ID Pelamar    : ";
                    cin >> idPel;
                    cout << "Masukkan Kode Lowongan : ";
                    cin >> kodeLow;

                    R = findLamaran(L_Lamaran, idPel, kodeLow);
                    if (R != nullptr) {
                        cout << "Relasi ditemukan! Status: " << R->info.status
                             << " | Tahap: " << R->info.tahap
                             << " | Skor: " << R->info.skorSeleksi
                             << endl;
                    } else {
                        cout << "Pelamar " << idPel << " belum melamar ke lowongan " << kodeLow << "." << endl;
                    }
                } else if (mode == 2) {
                    cout << "Masukkan ID Pelamar: ";
                    cin >> idPel;
                    P = findPelamar(L_Pelamar, idPel);

                    if (P == nullptr) {
                        cout << "ID Pelamar tidak ditemukan!" << endl;
                    } else {
                        showLowonganByPelamar(L_Lamaran, idPel);
                    }
                } else if (mode == 3) {
                    cout << "Masukkan Kode Lowongan: ";
                    cin >> kodeLow;
                    Low = findLowongan(L_Lowongan, kodeLow);

                    if (Low == nullptr) {
                        cout << "Kode Lowongan tidak ditemukan!" << endl;
                    } else {
                        showPelamarByLowongan(L_Lamaran, kodeLow);
                    }
                } else {
                    cout << "Pilihan tidak valid, coba lagi." << endl;
                }
                break;

            case 3:
                cout << "Masukkan ID Pelamar    : ";
                cin >> idPel;
                cout << "Masukkan Kode Lowongan : ";
                cin >> kodeLow;

                deleteLamaran(L_Lamaran, root, idPel, kodeLow);
                break;

            case 0:
                break;

            default:
                cout << "Pilihan tidak valid, coba lagi." << endl;
                break;
        }
    }
}

// I.S. : ListPelamar, ListLowongan, dan ListLamaran terdefinisi (mungkin kosong).
// F.S. : Menjalankan loop sub-menu laporan dan analitik sistem (relasi keseluruhan, jumlah relasi,
//        lowongan terpopuler, pelamar belum diterima) hingga user memilih 0 untuk kembali ke menu utama.
void menuLaporan(ListPelamar L_Pelamar, ListLowongan L_Lowongan, ListLamaran L_Lamaran) {
    int pilihan = -1;
    int mode;
    string idPel, kodeLow;
    adrPelamar P;
    adrLowongan Low;
    int total;

    while (pilihan != 0) {
        cout << "\n----------------------------------------------" << endl;
        cout << "           LAPORAN & ANALITIK SISTEM          " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "1. Tampilkan Relasi Keseluruhan           " << endl;
        cout << "2. Hitung Jumlah Relasi                   " << endl;
        cout << "3. Lowongan Paling Banyak Dilamar         " << endl;
        cout << "4. Pelamar yang Belum Diterima Dimanapun  " << endl;
        cout << "0. Kembali ke Menu Utama                  " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "Pilih opsi [0-4]: ";
        bacaAngka(pilihan);

        switch (pilihan) {
            case 1:
                cout << "Pilih tampilan:" << endl;
                cout << "[1] Semua Pelamar & Lamarannya" << endl;
                cout << "[2] Semua Lowongan & Pelamarnya" << endl;
                cout << "Pilihan [1-2]: ";
                bacaAngka(mode);

                if (mode == 1) {
                    showAllPelamarWithLowongan(L_Pelamar, L_Lamaran);
                } else if (mode == 2) {
                    showAllLowonganWithPelamar(L_Lowongan, L_Lamaran);
                } else {
                    cout << "Pilihan tidak valid, coba lagi." << endl;
                }
                break;

            case 2:
                cout << "Pilih jenis hitungan:" << endl;
                cout << "[1] Jumlah Lamaran Pelamar" << endl;
                cout << "[2] Jumlah Pelamar Lowongan" << endl;
                cout << "Pilihan [1-2]: ";
                bacaAngka(mode);

                if (mode == 1) {
                    cout << "Masukkan ID Pelamar: ";
                    cin >> idPel;
                    P = findPelamar(L_Pelamar, idPel);

                    if (P == nullptr) {
                        cout << "ID Pelamar tidak ditemukan!" << endl;
                    } else {
                        total = countLowonganByPelamar(L_Lamaran, idPel);
                        cout << "Total lamaran pelamar " << idPel << ": " << total << " lowongan." << endl;
                    }
                } else if (mode == 2) {
                    cout << "Masukkan Kode Lowongan: ";
                    cin >> kodeLow;
                    Low = findLowongan(L_Lowongan, kodeLow);

                    if (Low == nullptr) {
                        cout << "Kode Lowongan tidak ditemukan!" << endl;
                    } else {
                        total = countPelamarByLowongan(L_Lamaran, kodeLow);
                        cout << "Total pelamar lowongan " << kodeLow << ": " << total << " orang." << endl;
                    }
                } else {
                    cout << "Pilihan tidak valid, coba lagi." << endl;
                }
                break;

            case 3:
                showLowonganTerpopuler(L_Lowongan, L_Lamaran);
                break;

            case 4:
                showPelamarBelumDiterima(L_Pelamar, L_Lamaran);
                break;

            case 0:
                break;

            default:
                cout << "Pilihan tidak valid, coba lagi." << endl;
                break;
        }
    }
}

// I.S. : ListLowongan, ListLamaran, dan root BST terdefinisi (mungkin kosong).
// F.S. : Menjalankan loop sub-menu penilaian skor, ranking kuota, pencarian skor, traversal, dan
//        statistik BST hingga user memilih 0 untuk kembali ke menu utama.
void menuSeleksiBST(ListLowongan L_Lowongan, ListLamaran L_Lamaran, adrBST &root) {
    int pilihan = -1;
    int mode;
    int skor;
    string idPel, kodeLow;
    adrLamaran R;
    adrLowongan Low;
    adrBST hasil;

    while (pilihan != 0) {
        cout << "\n----------------------------------------------" << endl;
        cout << "           PENILAIAN & RANKING BST            " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "1. Beri Skor Seleksi & Insert BST         " << endl;
        cout << "2. Ranking & Seleksi Kuota Lowongan       " << endl;
        cout << "3. Cari di BST (by Skor)                  " << endl;
        cout << "4. Traversal BST (Pilih Urutan)           " << endl;
        cout << "5. Statistik Pohon BST                    " << endl;
        cout << "0. Kembali ke Menu Utama                  " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "Pilih opsi [0-5]: ";
        bacaAngka(pilihan);

        switch (pilihan) {
            case 1:
                cout << "Masukkan ID Pelamar           : ";
                cin >> idPel;
                cout << "Masukkan Kode Lowongan        : ";
                cin >> kodeLow;
                cout << "Masukkan Skor Seleksi (0-100) : ";
                bacaAngka(skor);

                R = findLamaran(L_Lamaran, idPel, kodeLow);
                if (R == nullptr) {
                    cout << "Pelamar " << idPel << " belum melamar ke lowongan " << kodeLow << "." << endl;
                } else {
                    nilaiLamaran(root, R, skor);
                }
                break;

            case 2:
                cout << "Masukkan Kode Lowongan: ";
                cin >> kodeLow;
                Low = findLowongan(L_Lowongan, kodeLow);

                if (Low == nullptr) {
                    cout << "Kode Lowongan tidak ditemukan!" << endl;
                } else {
                    seleksiKuotaLowongan(root, Low);
                }
                break;

            case 3:
                cout << "Masukkan Skor yang dicari: ";
                bacaAngka(skor);
                hasil = searchBST(root, skor);

                if (hasil != nullptr) {
                    tampilNodeBST(hasil);
                } else {
                    cout << "Node dengan skor " << skor << " tidak ditemukan di BST." << endl;
                }
                break;

            case 4:
                if (isEmptyBST(root)) {
                    cout << "BST kosong, belum ada lamaran yang dinilai." << endl;
                } else {
                    cout << "Pilih metode traversal:" << endl;
                    cout << "[1] In-Order (Naik)" << endl;
                    cout << "[2] Reverse In-Order (Turun)" << endl;
                    cout << "[3] Pre-Order" << endl;
                    cout << "[4] Post-Order" << endl;
                    cout << "Pilihan [1-4]: ";
                    bacaAngka(mode);

                    if (mode == 1) {
                        inOrder(root);
                    } else if (mode == 2) {
                        reverseInOrder(root);
                    } else if (mode == 3) {
                        preOrder(root);
                    } else if (mode == 4) {
                        postOrder(root);
                    } else {
                        cout << "Pilihan tidak valid, coba lagi." << endl;
                    }
                }
                break;

            case 5:
                showStatistikBST(root);
                break;

            case 0:
                break;

            default:
                cout << "Pilihan tidak valid, coba lagi." << endl;
                break;
        }
    }
}