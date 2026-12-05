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
                break;
            case 4:
                break;
            case 5:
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
