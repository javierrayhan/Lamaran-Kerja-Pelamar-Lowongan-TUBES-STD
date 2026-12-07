#include <iostream>
#include "menu.h"
#include "bst_seleksi.h"
using namespace std;

int main() {
    ListPelamar L_Pelamar;
    createListPelamar(L_Pelamar);

    ListLowongan L_Lowongan;
    createListLowongan(L_Lowongan);

    ListLamaran L_Lamaran;
    createListLamaran(L_Lamaran);

    adrBST root;
    createTree(root);

    menuUtama(L_Pelamar, L_Lowongan, L_Lamaran, root);
}
