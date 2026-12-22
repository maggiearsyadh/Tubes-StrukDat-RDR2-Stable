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

    insertLastKuda(s3, alokasiKuda({5, "Wuinda", "Mustang", "Tiger Striped Bay", 75, 75, 1, false}));
}

// subprogram mekanik RDR2

void setActiveHorse(ListStable &L, int idKuda) {
    addressStable parentTarget = NULL;
    addressKuda targetKuda = findKudaGlobal(L, idKuda, parentTarget);

    if (targetKuda == NULL) {
        cout << "[!] Kuda dengan ID " << idKuda << " tidak ditemukan" << endl;
        return;
    }

    if (targetKuda->info.isActive) {
        cout << "[!] Kuda '" << targetKuda->info.namaKuda << "' sudah menjadi ACTIVE HORSE" << endl;
        return;
    }

    // nonaktifkan status isActive pada seluruh kuda di semua Stable
    addressStable P = L.first;
    while (P != NULL) {
        addressKuda K = P->firstKuda;
        while (K != NULL) {
            K->info.isActive = false;
            K = K->nextKuda;
        }
        P = P->nextStable;
    }

    // set kuda terpilih sebagai Active Horse
    targetKuda->info.isActive = true;
    cout << "[+] Kuda '" << targetKuda->info.namaKuda << "' di " << parentTarget->info.namaStable
         << " sekarang menjadi ACTIVE HORSE" << endl;
}

void transferHorse(ListStable &L, int idKuda, int idStableTujuan) {
    addressStable stableAsal = NULL;
    addressKuda kudaTarget = findKudaGlobal(L, idKuda, stableAsal);

    if (kudaTarget == NULL) {
        cout << "[!] Kuda dengan ID " << idKuda << " tidak ditemukan!" << endl;
        return;
    }

    addressStable stableTujuan = findStable(L, idStableTujuan);
    if (stableTujuan == NULL) {
        cout << "[!] Stable tujuan dengan ID " << idStableTujuan << " tidak ditemukan!" << endl;
        return;
    }

    if (stableAsal == stableTujuan) {
        cout << "[!] Kuda '" << kudaTarget->info.namaKuda << "' sudah berada di " << stableTujuan->info.namaStable << "." << endl;
        return;
    }

    if (stableTujuan->info.jumlahKuda >= stableTujuan->info.kapasitasMax) {
        cout << "[!] Gagal transfer: Kapasitas " << stableTujuan->info.namaStable << " sudah penuh ("
             << stableTujuan->info.jumlahKuda << "/" << stableTujuan->info.kapasitasMax << ")!" << endl;
        return;
    }

    // 1. Lepas pointer node kuda dari child list Stable asal (tanpa men-delete node)
    addressKuda prev = NULL;
    addressKuda curr = stableAsal->firstKuda;
    while (curr != NULL && curr != kudaTarget) {
        prev = curr;
        curr = curr->nextKuda;
    }

    if (prev == NULL) {
        stableAsal->firstKuda = curr->nextKuda;
    } else {
        prev->nextKuda = curr->nextKuda;
    }
    curr->nextKuda = NULL;
    stableAsal->info.jumlahKuda--;

    // 2. Sambungkan node kuda tersebut ke akhir child list Stable tujuan
    insertLastKuda(stableTujuan, curr);

    cout << "[+] Kuda '" << curr->info.namaKuda << "' berhasil dipindahkan dari "
         << stableAsal->info.namaStable << " ke " << stableTujuan->info.namaStable << "" << endl;
}

// primitif QUEUE

void createQueue(CareQueue &Q) {
    Q.head = NULL;
    Q.tail = NULL;
}

bool isQueueEmpty(CareQueue Q) {
    return (Q.head == NULL);
}

addressQueue alokasiQueue(InfoCare data) {
    addressQueue P = new ElmQueue;
    P->info = data;
    P->next = NULL;
    return P;
}

void enqueueCare(CareQueue &Q, addressQueue P) {
    if (isQueueEmpty(Q)) {
        Q.head = P;
        Q.tail = P;
    } else {
        Q.tail->next = P;
        Q.tail = P;
    }
}

addressQueue dequeueCare(CareQueue &Q) {
    if (isQueueEmpty(Q)) {
        return NULL;
    }
    addressQueue P = Q.head;
    if (Q.head == Q.tail) {
        Q.head = NULL;
        Q.tail = NULL;
    } else {
        Q.head = Q.head->next;
    }
    P->next = NULL;
    return P;
}

void showCareQueue(CareQueue Q) {
    cout << "\n Antrian perawatan kuda (STABLE CARE QUEUE) " << endl;
    if (isQueueEmpty(Q)) {
        cout << "(Tidak ada kuda dalam antrean perawatan)" << endl;
        return;
    }
    addressQueue P = Q.head;
    int urutan = 1;
    while (P != NULL) {
        cout << urutan << ". [ID Kuda: " << P->info.idKuda << "] " << P->info.namaKuda
             << " | Layanan: " << P->info.jenisPerawatan << endl;
        P = P->next;
        urutan++;
    }
}

//  subprogram proses perawatan (QUEUE + MLL)

void processCareQueue(ListStable &L, CareQueue &Q) {
    if (isQueueEmpty(Q)) {
        cout << "[!] Antrian perawatan kosong, tidak ada kuda yang perlu diproses" << endl;
        return;
    }

    addressQueue frontCare = dequeueCare(Q);
    addressStable parentStable = NULL;
    addressKuda kuda = findKudaGlobal(L, frontCare->info.idKuda, parentStable);

    if (kuda == NULL) {
        cout << "[!] Kuda '" << frontCare->info.namaKuda << "' (ID: " << frontCare->info.idKuda
             << ") sudah tidak ditemukan di Stable (mungkin telah dijual), Antrian dilewati" << endl;
        delete frontCare;
        return;
    }

    // Update statistik kuda di dalam Multi Linked List sesuai paket perawatan
    int bonusHP = 0, bonusStamina = 0, bonusBonding = 0;
    if (frontCare->info.jenisPerawatan == "Grooming & Feeding") {
        bonusHP = 10;
        bonusStamina = 10;
        bonusBonding = 0;
    } else {
        // Horse Care Package
        bonusHP = 20;
        bonusStamina = 20;
        bonusBonding = 1;
    }

    kuda->info.health += bonusHP;
    if (kuda->info.health > 100) kuda->info.health = 100;

    kuda->info.stamina += bonusStamina;
    if (kuda->info.stamina > 100) kuda->info.stamina = 100;

    kuda->info.bondingLevel += bonusBonding;
    if (kuda->info.bondingLevel > 4) kuda->info.bondingLevel = 4;

    cout << "\n[+] Perawatan Selesai untuk '" << kuda->info.namaKuda << "' (" << frontCare->info.jenisPerawatan << ")!" << endl;
    cout << "    Lokasi Stable : " << parentStable->info.namaStable << endl;
    cout << "    Stats Terbaru : HP " << kuda->info.health << " | Stamina " << kuda->info.stamina
         << " | Bonding Lvl " << kuda->info.bondingLevel << endl;

    delete frontCare;
}
