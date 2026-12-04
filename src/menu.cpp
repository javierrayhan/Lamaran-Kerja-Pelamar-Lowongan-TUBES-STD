#include "menu.h"

void menuUtama(ListPelamar &L_Pelamar) {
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
        cout << "6. Load Data Dummy              " << endl;
        cout << "0. Keluar" << endl;
        cout << "----------------------------------------------" << endl;
        cout << "Pilih menu [0-6]: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                menuPelamar(L_Pelamar);
                break;
            case 2:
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

void menuPelamar(ListPelamar &L_Pelamar) {
    int pilihan = -1;
    infotypePelamar data;
    adrPelamar P, target, hapus;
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

                    P = alokasiPelamar(data);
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

                    P = alokasiPelamar(data);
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
                target = findPelamar(L_Pelamar, id);

                if (target == nullptr) {
                    cout << "Pelamar tidak ditemukan." << endl;
                } else {
                    hapus = nullptr;
                    if (target == L_Pelamar.first) {
                        deleteFirstPelamar(L_Pelamar, hapus);
                    } else if (target == L_Pelamar.last) {
                        deleteLastPelamar(L_Pelamar, hapus);
                    } else {
                        deleteAfterPelamar(L_Pelamar, target->prev, hapus);
                    }
                    dealokasiPelamar(hapus);
                    cout << "Pelamar berhasil dihapus." << endl;
                }
                break;

            case 7:
                cout << "Fitur rekomendasi butuh ListLowongan dari modul lowongan." << endl;
                break;

            case 8:
                data.idPelamar = "PLM01";
                data.nama = "Budi_Santoso";
                data.pendidikanTerakhir = "S1";
                data.pengalamanTahun = 3;
                insertLastPelamar(L_Pelamar, alokasiPelamar(data));

                data.idPelamar = "PLM02";
                data.nama = "Sari_Rahmawati";
                data.pendidikanTerakhir = "S1";
                data.pengalamanTahun = 1;
                insertLastPelamar(L_Pelamar, alokasiPelamar(data));

                data.idPelamar = "PLM03";
                data.nama = "Andi_Pratama";
                data.pendidikanTerakhir = "D3";
                data.pengalamanTahun = 0;
                insertLastPelamar(L_Pelamar, alokasiPelamar(data));

                data.idPelamar = "PLM04";
                data.nama = "Dina_Amelia";
                data.pendidikanTerakhir = "S2";
                data.pengalamanTahun = 4;
                insertLastPelamar(L_Pelamar, alokasiPelamar(data));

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
