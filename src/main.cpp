#include <iostream>
#include "menu.h"
using namespace std;

int main(){
    ListPelamar L_pelamar;
    createListPelamar(L_pelamar);

    menuUtama(L_pelamar);
}