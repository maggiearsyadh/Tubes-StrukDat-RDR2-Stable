#include "stable.h"

int main() {
    ListStable L;
    CareQueue Q;

    createListStable(L);
    createQueue(Q);
    initDummyData(L);

    int pilihan;
    do {
        cout << "     -RDR2 HORSE & STABLE MANAGEMENT SYSTEM-   " << endl;
        cout << "1. Lihat Semua Stable & Kuda" << endl;
        cout << "2. Beli / Tambah Kuda Baru ke Stable" << endl;
        cout << "3. Cari Kuda (berdasarkan ID)" << endl;
        cout << "4. Jual / Hapus Kuda dari Stable" << endl;
        cout << "5. Set Kuda Utama (Active Horse)" << endl;
        cout << "6. Pindahkan Kuda Antar-Stable (Transfer Horse)" << endl;
        cout << "7. Daftarkan Kuda ke Antrean Perawatan (Enqueue)" << endl;
        cout << "8. Lihat Antrean Perawatan Saat Ini" << endl;
        cout << "9. Proses Antrean Perawatan Terdepan (Dequeue)" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            pilihan = -1;
        }

        if (pilihan == 1) {
            showAllStableAndHorses(L);
        }
        else if (pilihan == 2) {
            int idStable;
            cout << "\nMasukkan ID Stable tujuan (101=Valentine, 102=Saint Denis, 103=Strawberry): ";
            cin >> idStable;

            addressStable S = findStable(L, idStable);
            if (S == NULL) {
                cout << "[!] Stable tidak ditemukan!" << endl;
            } else if (S->info.jumlahKuda >= S->info.kapasitasMax) {
                cout << "[!] Kapasitas " << S->info.namaStable << " sudah penuh ("
                     << S->info.jumlahKuda << "/" << S->info.kapasitasMax << ")!" << endl;
            } else {
                InfoKuda kBaru;
                addressStable cekParent;
                cout << "ID Kuda Baru (angka unik): ";
                cin >> kBaru.idKuda;

                if (findKudaGlobal(L, kBaru.idKuda, cekParent) != NULL) {
                    cout << "[!] ID Kuda sudah dipakai, gunakan ID lain!" << endl;
                } else {
                    cin.ignore();
                    cout << "Nama Kuda: ";
                    getline(cin, kBaru.namaKuda);
                    cout << "Ras (Breed): ";
                    getline(cin, kBaru.breed);
                    cout << "Warna Bulu (Coat): ";
                    getline(cin, kBaru.coat);

                    kBaru.health = 75;
                    kBaru.stamina = 75;
                    kBaru.bondingLevel = 1;
                    kBaru.isActive = false;

                    insertLastKuda(S, alokasiKuda(kBaru));
                    cout << "[+] Kuda '" << kBaru.namaKuda << "' berhasil ditambahkan ke " << S->info.namaStable << "!" << endl;
                }
            }
        }
        else if (pilihan == 3) {
            int idCari;
            cout << "\nMasukkan ID Kuda yang dicari: ";
            cin >> idCari;

            addressStable lokasiStable = NULL;
            addressKuda hasil = findKudaGlobal(L, idCari, lokasiStable);
            if (hasil == NULL) {
                cout << "[!] Kuda dengan ID " << idCari << " tidak ditemukan di semua Stable" << endl;
            } else {
                cout << "\n--- Kuda Ditemukan ---" << endl;
                cout << "Nama    : " << hasil->info.namaKuda << (hasil->info.isActive ? " [ACTIVE HORSE]" : "") << endl;
                cout << "Breed   : " << hasil->info.breed << " (" << hasil->info.coat << ")" << endl;
                cout << "Stats   : HP " << hasil->info.health << " | Stamina " << hasil->info.stamina << " | Bonding Lvl " << hasil->info.bondingLevel << endl;
                cout << "Lokasi  : " << lokasiStable->info.namaStable << " (" << lokasiStable->info.lokasi << ")" << endl;
            }
        }
        else if (pilihan == 4) {
            int idHapus;
            cout << "\nMasukkan ID Kuda yang ingin dijual/dihapus: ";
            cin >> idHapus;

            addressStable lokasiStable = NULL;
            addressKuda target = findKudaGlobal(L, idHapus, lokasiStable);
            if (target == NULL) {
                cout << "[!] Kuda tidak ditemukan!" << endl;
            } else if (target->info.isActive) {
                cout << "[!] Tidak bisa menjual kuda yang sedang menjadi ACTIVE HORSE, Ganti kuda utama terlebih dahulu" << endl;
            } else {
                deleteKuda(lokasiStable, idHapus);
            }
        }
        else if (pilihan == 5) {
            int idAktif;
            cout << "\nMasukkan ID Kuda yang ingin dijadikan ACTIVE HORSE: ";
            cin >> idAktif;
            setActiveHorse(L, idAktif);
        }
        else if (pilihan == 6) {
            int idPindah, idTujuan;
            cout << "\nMasukkan ID Kuda yang akan dipindahkan: ";
            cin >> idPindah;
            cout << "Masukkan ID Stable tujuan (101=Valentine, 102=Saint Denis, 103=Strawberry): ";
            cin >> idTujuan;
            transferHorse(L, idPindah, idTujuan);
        }
        else if (pilihan == 7) {
            int idRawat, pilihPaket;
            cout << "\nMasukkan ID Kuda yang akan didaftarkan perawatan: ";
            cin >> idRawat;

            addressStable parent = NULL;
            addressKuda k = findKudaGlobal(L, idRawat, parent);
            if (k == NULL) {
                cout << "[!] Kuda dengan ID " << idRawat << " tidak ditemukan" << endl;
            } else {
                cout << "Pilih Paket Perawatan:" << endl;
                cout << "1. Grooming & Feeding (+10 HP, +10 Stamina)" << endl;
                cout << "2. Horse Care Package (+20 HP, +20 Stamina, +1 Bonding Level)" << endl;
                cout << "Pilihan paket (1/2): ";
                cin >> pilihPaket;

                InfoCare dataCare;
                dataCare.idKuda = k->info.idKuda;
                dataCare.namaKuda = k->info.namaKuda;
                dataCare.jenisPerawatan = (pilihPaket == 2) ? "Horse Care Package" : "Grooming & Feeding";

                enqueueCare(Q, alokasiQueue(dataCare));
                cout << "[+] '" << k->info.namaKuda << "' masuk ke antrean perawatan (" << dataCare.jenisPerawatan << ")." << endl;
            }
        }
        else if (pilihan == 8) {
            showCareQueue(Q);
        }
        else if (pilihan == 9) {
            processCareQueue(L, Q);
        }
        else if (pilihan == 0) {
            cout << "Keluar dari sistem Stable..." << endl;
        }
        else {
            cout << "Pilihan tidak valid!" << endl;
        }
    } while (pilihan != 0);

    return 0;
}
