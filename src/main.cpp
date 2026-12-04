#include <iostream>
#include "menu.h"
using namespace std;

int main(){
    ListPelamar L_Pelamar;
    createListPelamar(L_Pelamar);

    ListLowongan L_Lowongan;
    createListLowongan(L_Lowongan);

    menuUtama(L_Pelamar, L_Lowongan);
}