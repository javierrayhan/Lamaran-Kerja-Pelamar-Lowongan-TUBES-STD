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
    }

    switch (pilihan) {
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        case 4:
            break;
        case 5:
            break;
        case 6:
            break;
        case 7:
            break;
        case 8:
            break;
        case 0:
            break;
        default:
            cout << "[Error] Pilihan tidak valid, coba lagi." << endl;
            break;
    }
}
