#include "stable.h"

int main()
{
    ListStable L;
    createListStable(L);
    initDummyData(L);

    int pilihan;
    do
    {
        cout << "\n RDR2 HORSE & STABLE MANAGEMENT " << endl;
        cout << "1. Lihat Semua Stable & Kuda" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            pilihan = -1;
        }

        switch (pilihan)
        {
        case 1:
            showAllStableAndHorses(L);
            break;
        case 0:
            cout << "Keluar dari sistem Stable..." << endl;
            break;
        default:
            cout << "Pilihan tidak valid!" << endl;
        }
    }
    while (pilihan != 0);

    return 0;
}
