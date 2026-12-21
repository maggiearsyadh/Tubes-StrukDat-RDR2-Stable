#include "stable.h"

// primitf multil linkrd list

void createListStable(ListStable &L) {
    L.first = NULL;
    L.last = NULL;
}

addressStable alokasiStable(InfoStable data) {
    addressStable P = new ElmStable;
    P->info = data;
    P->nextStable = NULL;
    P->prevStable = NULL;
    P->firstKuda = NULL;
    return P;
}

addressKuda alokasiKuda(InfoKuda data) {
    addressKuda K = new ElmKuda;
    K->info = data;
    K->nextKuda = NULL;
    return K;
}

void insertLastStable(ListStable &L, addressStable P) {
    if (L.first == NULL) {
        L.first = P;
        L.last = P;
    } else {
        P->prevStable = L.last;
        L.last->nextStable = P;
        L.last = P;
    }
}

void insertLastKuda(addressStable S, addressKuda K) {
    if (S == NULL) return;

    if (S->info.jumlahKuda >= S->info.kapasitasMax) {
        cout << "[!] Gagal: Kapasitas Stable " << S->info.namaStable << " sudah penuh!" << endl;
        return;
    }

    if (S->firstKuda == NULL) {
        S->firstKuda = K;
    } else {
        addressKuda Q = S->firstKuda;
        while (Q->nextKuda != NULL) {
            Q = Q->nextKuda;
        }
        Q->nextKuda = K;
    }
    S->info.jumlahKuda++;
}

addressStable findStable(ListStable L, int idStable) {
    addressStable P = L.first;
    while (P != NULL) {
        if (P->info.idStable == idStable) {
            return P;
        }
        P = P->nextStable;
    }
    return NULL;
}

addressKuda findKudaGlobal(ListStable L, int idKuda, addressStable &parentStable) {
    parentStable = NULL;
    addressStable P = L.first;
    while (P != NULL) {
        addressKuda K = P->firstKuda;
        while (K != NULL) {
            if (K->info.idKuda == idKuda) {
                parentStable = P;
                return K;
            }
            K = K->nextKuda;
        }
        P = P->nextStable;
    }
    return NULL;
}

void deleteKuda(addressStable S, int idKuda) {
    if (S == NULL || S->firstKuda == NULL) {
        cout << "[!] Kandang kosong atau Stable tidak ditemukan." << endl;
        return;
    }

    addressKuda prev = NULL;
    addressKuda curr = S->firstKuda;

    while (curr != NULL && curr->info.idKuda != idKuda) {
        prev = curr;
        curr = curr->nextKuda;
    }

    if (curr == NULL) {
        cout << "[!] Kuda dengan ID " << idKuda << " tidak ditemukan di " << S->info.namaStable << "." << endl;
        return;
    }

    if (curr->info.isActive) {
        cout << "[!] Kuda '" << curr->info.namaKuda
             << "' sedang menjadi Active Horse, tidak bisa dijual." << endl;
        return;
    }

    if (prev == NULL) {
        S->firstKuda = curr->nextKuda;
    } else {
        prev->nextKuda = curr->nextKuda;
    }

    cout << "[+] Kuda '" << curr->info.namaKuda << "' berhasil dijual/dihapus dari " << S->info.namaStable << "." << endl;
    delete curr;
    S->info.jumlahKuda--;
}

void showAllStableAndHorses(ListStable L) {
    cout << "\n" << endl;
    cout << " RED DEAD REDEMPTION 2 - STABLE MANAGEMENT " << endl;
    cout << " " << endl;

    if (L.first == NULL) {
        cout << "Belum ada data stable terdaftar" << endl;
        return;
    }

    addressStable P = L.first;
    while (P != NULL) {
        cout << "\n[STABLE ID: " << P->info.idStable << "] " << P->info.namaStable
             << " (" << P->info.lokasi << ") | Kapasitas: "
             << P->info.jumlahKuda << "/" << P->info.kapasitasMax << endl;
        cout << "-------------------------------------------------------" << endl;

        addressKuda K = P->firstKuda;
        if (K == NULL) {
            cout << "   (Kandang kosong)" << endl;
        } else {
            while (K != NULL) {
                cout << "   - [" << K->info.idKuda << "] " << K->info.namaKuda
                     << " | Breed: " << K->info.breed
                     << " (" << K->info.coat << ")" << endl;
                cout << "     HP: " << K->info.health
                     << " | Stamina: " << K->info.stamina
                     << " | Bonding: Lvl " << K->info.bondingLevel
                     << (K->info.isActive ? " [ACTIVE HORSE]" : "") << endl;
                K = K->nextKuda;
            }
        }
        P = P->nextStable;
    }
    cout << "\n=======================================================" << endl;
}

// dummy data awal

void initDummyData(ListStable &L) {
    addressStable s1 = alokasiStable({101, "Valentine Stable", "New Hanover", 3, 0});
    addressStable s2 = alokasiStable({102, "Saint Denis Stable", "Lemoyne", 4, 0});
    addressStable s3 = alokasiStable({103, "Strawberry Stable", "West Elizabeth", 2, 0});

    insertLastStable(L, s1);
    insertLastStable(L, s2);
    insertLastStable(L, s3);

    insertLastKuda(s1, alokasiKuda({1, "Boadicea", "Hungarian Halfbred", "Liver Chestnut", 85, 80, 3, true}));
    insertLastKuda(s1, alokasiKuda({2, "Buell", "Dutch Warmblood", "Cremello Gold", 90, 85, 4, false}));

    insertLastKuda(s2, alokasiKuda({3, "Shadowfax", "Arabian", "White", 95, 100, 4, false}));
    insertLastKuda(s2, alokasiKuda({4, "Cerberus", "Turkoman", "Dark Bay", 90, 90, 2, false}));
}
