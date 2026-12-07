#include "menu.h"

void menuUtama(ListPelamar &L_Pelamar, ListLowongan &L_Lowongan, ListLamaran &L_Lamaran, adrBST &root) {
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
        cout << "0. Keluar" << endl;
        cout << "----------------------------------------------" << endl;
        cout << "Pilih menu [0-5]: ";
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
    infotypePelamar data;
    adrPelamar P;
    string id;

    while (pilihan != 0) {
        cout << "\n----------------------------------------------" << endl;
        cout << "                 KELOLA PELAMAR                 " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "1. Tambah Pelamar di Awal          " << endl;
        cout << "2. Tambah Pelamar di Akhir         " << endl;
        cout << "3. Tampilkan Semua Data Pelamar    " << endl;
        cout << "4. Cari Pelamar (by ID)            " << endl;
        cout << "5. Hitung Total Pelamar            " << endl;
        cout << "6. Hapus Pelamar (by ID)           " << endl;
        cout << "7. Rekomendasi Lowongan            " << endl;
        cout << "8. Load Dummy Data Pelamar         " << endl;
        cout << "0. Kembali ke Menu Utama           " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "Pilih opsi [0-8]: ";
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

                    P = allocatePelamar(data);
                    insertFirstPelamar(L_Pelamar, P);
                    cout << "Pelamar berhasil ditambah di awal." << endl;
                }
                break;

            case 2:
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

                    P = allocatePelamar(data);
                    insertLastPelamar(L_Pelamar, P);
                    cout << "Pelamar berhasil ditambah di akhir." << endl;
                }
                break;

            case 3:
                showAllPelamar(L_Pelamar);
                break;

            case 4:
                cout << "Masukkan ID Pelamar yang dicari: ";
                cin >> id;
                P = findPelamar(L_Pelamar, id);

                if (P != nullptr) {
                    showDetailPelamar(P);
                } else {
                    cout << "Pelamar tidak ditemukan." << endl;
                }
                break;

            case 5:
                cout << "Total pelamar terdaftar: " << countPelamar(L_Pelamar) << " orang." << endl;
                break;

            case 6:
                cout << "Masukkan ID Pelamar yang dihapus: ";
                cin >> id;
                deletePelamar(L_Pelamar, L_Lamaran, root, id);
                break;

            case 7:
                cout << "Masukkan ID Pelamar: ";
                cin >> id;
                P = findPelamar(L_Pelamar, id);
                rekomendasiLowongan(P, L_Lowongan);
                break;

            case 8:
                data.idPelamar = "PLM01";
                data.nama = "Budi_Santoso";
                data.pendidikanTerakhir = "S1";
                data.pengalamanTahun = 3;
                insertLastPelamar(L_Pelamar, allocatePelamar(data));

                data.idPelamar = "PLM02";
                data.nama = "Sari_Rahmawati";
                data.pendidikanTerakhir = "S1";
                data.pengalamanTahun = 1;
                insertLastPelamar(L_Pelamar, allocatePelamar(data));

                data.idPelamar = "PLM03";
                data.nama = "Andi_Pratama";
                data.pendidikanTerakhir = "D3";
                data.pengalamanTahun = 0;
                insertLastPelamar(L_Pelamar, allocatePelamar(data));

                data.idPelamar = "PLM04";
                data.nama = "Dina_Amelia";
                data.pendidikanTerakhir = "S2";
                data.pengalamanTahun = 4;
                insertLastPelamar(L_Pelamar, allocatePelamar(data));

                cout << "4 data dummy pelamar berhasil dimuat!" << endl;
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
    infotypeLowongan data;
    adrLowongan Low;
    string kode;

    while (pilihan != 0) {
        cout << "\n----------------------------------------------" << endl;
        cout << "                KELOLA LOWONGAN               " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "1. Tambah Lowongan (Insert Last)   " << endl;
        cout << "2. Tampilkan Semua Data Lowongan   " << endl;
        cout << "3. Cari Lowongan (by Kode)         " << endl;
        cout << "4. Hitung Total Lowongan           " << endl;
        cout << "5. Hapus Lowongan (by Kode)        " << endl;
        cout << "6. Load Dummy Data Lowongan        " << endl;
        cout << "0. Kembali ke Menu Utama           " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "Pilih opsi [0-6]: ";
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

                    Low = allocateLowongan(data);
                    insertLastLowongan(L_Lowongan, Low);
                    cout << "Lowongan berhasil ditambah di akhir." << endl;
                }
                break;

            case 2:
                showAllLowongan(L_Lowongan);
                break;

            case 3:
                cout << "Masukkan Kode Lowongan yang dicari: ";
                cin >> kode;
                Low = findLowongan(L_Lowongan, kode);

                if (Low != nullptr) {
                    showDetailLowongan(Low);
                } else {
                    cout << "Lowongan tidak ditemukan." << endl;
                }
                break;

            case 4:
                cout << "Total lowongan tersedia: " << countLowongan(L_Lowongan) << " posisi." << endl;
                break;

            case 5:
                cout << "Masukkan Kode Lowongan yang dihapus: ";
                cin >> kode;
                deleteLowongan(L_Lowongan, L_Lamaran, root, kode);
                break;

            case 6:
                data.kodeLowongan = "LOW01";
                data.posisi = "Backend_Engineer";
                data.perusahaan = "GoTo";
                data.kuota = 2;
                data.minPengalaman = 2;
                insertLastLowongan(L_Lowongan, allocateLowongan(data));

                data.kodeLowongan = "LOW02";
                data.posisi = "UI_UX_Designer";
                data.perusahaan = "Traveloka";
                data.kuota = 1;
                data.minPengalaman = 1;
                insertLastLowongan(L_Lowongan, allocateLowongan(data));

                data.kodeLowongan = "LOW03";
                data.posisi = "Junior_QA";
                data.perusahaan = "Shopee";
                data.kuota = 3;
                data.minPengalaman = 0;
                insertLastLowongan(L_Lowongan, allocateLowongan(data));

                cout << "3 data dummy lowongan berhasil dimuat!" << endl;
                break;

            case 0:
                break;

            default:
                cout << "Pilihan tidak valid, coba lagi." << endl;
                break;
        }
    }
}

void menuLamaran(ListPelamar L_Pelamar, ListLowongan L_Lowongan, ListLamaran &L_Lamaran, adrBST &root) {
    int pilihan = -1;
    string idPel, kodeLow;
    adrPelamar P;
    adrLowongan Low;
    adrLamaran R;

    while (pilihan != 0) {
        cout << "\n----------------------------------------------" << endl;
        cout << "          TRANSAKSI PENGAJUAN LAMARAN         " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "1. Ajukan Lamaran Baru             " << endl;
        cout << "2. Cek Relasi Pelamar - Lowongan   " << endl;
        cout << "3. Batalkan / Hapus Lamaran        " << endl;
        cout << "4. Lihat Lamaran Milik Pelamar     " << endl;
        cout << "5. Lihat Pelamar pada Lowongan     " << endl;
        cout << "6. Load Dummy Data Lamaran         " << endl;
        cout << "0. Kembali ke Menu Utama           " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "Pilih opsi [0-6]: ";
        cin >> pilihan;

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
                    } else {
                        ajukanLamaran(L_Lamaran, P, Low);
                    }
                }

                break;

            case 2:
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

                break;

            case 3:
                cout << "Masukkan ID Pelamar    : ";
                cin >> idPel;
                cout << "Masukkan Kode Lowongan : ";
                cin >> kodeLow;

                deleteLamaran(L_Lamaran, root, idPel, kodeLow);
                break;

            case 4:
                cout << "Masukkan ID Pelamar: ";
                cin >> idPel;
                P = findPelamar(L_Pelamar, idPel);

                if (P == nullptr) {
                    cout << "ID Pelamar tidak ditemukan!" << endl;
                } else {
                    showLowonganByPelamar(L_Lamaran, idPel);
                }
                break;

            case 5:
                cout << "Masukkan Kode Lowongan: ";
                cin >> kodeLow;
                Low = findLowongan(L_Lowongan, kodeLow);

                if (Low == nullptr) {
                    cout << "Kode Lowongan tidak ditemukan!" << endl;
                } else {
                    showPelamarByLowongan(L_Lamaran, kodeLow);
                }
                break;

            case 6:
                if (isEmptyPelamar(L_Pelamar) || isEmptyLowongan(L_Lowongan)) {
                    cout << "Load dummy pelamar (Menu 1) dan lowongan (Menu 2) dulu!" << endl;
                } else {
                    ajukanLamaran(L_Lamaran, findPelamar(L_Pelamar, "PLM01"), findLowongan(L_Lowongan, "LOW01"));
                    ajukanLamaran(L_Lamaran, findPelamar(L_Pelamar, "PLM03"), findLowongan(L_Lowongan, "LOW01"));
                    ajukanLamaran(L_Lamaran, findPelamar(L_Pelamar, "PLM02"), findLowongan(L_Lowongan, "LOW02"));
                    ajukanLamaran(L_Lamaran, findPelamar(L_Pelamar, "PLM04"), findLowongan(L_Lowongan, "LOW01"));
                    ajukanLamaran(L_Lamaran, findPelamar(L_Pelamar, "PLM04"), findLowongan(L_Lowongan, "LOW03"));
                    
                    cout << "Dummy lamaran selesai diproses!" << endl;
                }
                break;

            case 0:
                break;

            default:
                cout << "Pilihan tidak valid, coba lagi." << endl;
                break;
        }
    }
}

void menuLaporan(ListPelamar L_Pelamar, ListLowongan L_Lowongan, ListLamaran L_Lamaran) {
    int pilihan = -1;
    string idPel, kodeLow;
    adrPelamar P;
    adrLowongan Low;
    int total;

    while (pilihan != 0) {
        cout << "\n----------------------------------------------" << endl;
        cout << "           LAPORAN & ANALITIK SISTEM          " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "1. Tampilkan Semua Pelamar & Lamarannya   " << endl;
        cout << "2. Tampilkan Semua Lowongan & Pelamarnya  " << endl;
        cout << "3. Hitung Jumlah Lamaran Pelamar Tertentu " << endl;
        cout << "4. Hitung Jumlah Pelamar Lowongan Tertentu" << endl;
        cout << "5. Lowongan Paling Banyak Dilamar         " << endl;
        cout << "6. Pelamar yang Belum Diterima Dimanapun  " << endl;
        cout << "0. Kembali ke Menu Utama                  " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "Pilih opsi [0-6]: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                showAllPelamarWithLowongan(L_Pelamar, L_Lamaran);
                break;

            case 2:
                showAllLowonganWithPelamar(L_Lowongan, L_Lamaran);
                break;

            case 3:
                cout << "Masukkan ID Pelamar: ";
                cin >> idPel;
                P = findPelamar(L_Pelamar, idPel);

                if (P == nullptr) {
                    cout << "ID Pelamar tidak ditemukan!" << endl;
                } else {
                    total = countLowonganByPelamar(L_Lamaran, idPel);
                    cout << "Total lamaran pelamar " << idPel << ": " << total << " lowongan." << endl;
                }
                break;

            case 4:
                cout << "Masukkan Kode Lowongan: ";
                cin >> kodeLow;
                Low = findLowongan(L_Lowongan, kodeLow);

                if (Low == nullptr) {
                    cout << "Kode Lowongan tidak ditemukan!" << endl;
                } else {
                    total = countPelamarByLowongan(L_Lamaran, kodeLow);
                    cout << "Total pelamar lowongan " << kodeLow << ": " << total << " orang." << endl;
                }
                break;

            case 5:
                showLowonganTerpopuler(L_Lowongan, L_Lamaran);
                break;

            case 6:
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

void menuSeleksiBST(ListLowongan L_Lowongan, ListLamaran L_Lamaran, adrBST &root) {
    int pilihan = -1;
    int skor;
    string idPel, kodeLow;
    adrLamaran R;
    adrLowongan Low;
    adrBST search;

    while (pilihan != 0) {
        cout << "\n----------------------------------------------" << endl;
        cout << "           PENILAIAN & RANKING BST            " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "1. Beri Skor Seleksi Lamaran & Insert BST " << endl;
        cout << "2. Ranking & Terima Sesuai Kuota Lowongan " << endl;
        cout << "3. Cari Lamaran di BST (by Skor)         " << endl;
        cout << "4. Traversal In-Order (Skor Naik)        " << endl;
        cout << "5. Traversal Pre-Order                   " << endl;
        cout << "6. Traversal Post-Order                  " << endl;
        cout << "7. Traversal Reverse In-Order (Skor Turun) " << endl;
        cout << "8. Statistik BST (Min, Max, Tinggi, Count) " << endl;
        cout << "0. Kembali ke Menu Utama                  " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "Pilih opsi [0-8]: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                cout << "Masukkan ID Pelamar    : ";
                cin >> idPel;
                cout << "Masukkan Kode Lowongan : ";
                cin >> kodeLow;

                R = findLamaran(L_Lamaran, idPel, kodeLow);

                if (R == nullptr) {
                    cout << "Data lamaran tidak ditemukan." << endl;
                } else {
                    cout << "Masukkan Skor Seleksi (0-100): ";
                    cin >> skor;

                    nilaiLamaran(root, R, skor);
                }

                break;
            case 2:
                cout << "Masukkan Kode Lowongan: ";
                cin >> kodeLow;

                Low = findLowongan(L_Lowongan, kodeLow);

                seleksiKuotaLowongan(root, Low);

                break;
            case 3:
                cout << "Masukkan Skor yang dicari: ";
                cin >> skor;

                search = searchBST(root, skor);

                if (search != nullptr) {
                    tampilNodeBST(search);
                } else {
                    cout << "Node dengan skor " << skor << " tidak ditemukan di BST." << endl;
                }
                
                break;
            case 4:
                inOrder(root);
                break;
            case 5:
                preOrder(root);
                break;
            case 6:
                postOrder(root);
                break;
            case 7:
                reverseInOrder(root);
                break;
            case 8:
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
