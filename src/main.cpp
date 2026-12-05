#include <iostream>
#include "menu.h"
using namespace std;

int main() {
    ListPelamar L_Pelamar;
    createListPelamar(L_Pelamar);

    ListLowongan L_Lowongan;
    createListLowongan(L_Lowongan);

    ListLamaran L_Lamaran;
    createListLamaran(L_Lamaran);

    adrBST root = nullptr;

    menuUtama(L_Pelamar, L_Lowongan, L_Lamaran, root);
}