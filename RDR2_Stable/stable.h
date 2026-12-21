
#ifndef STABLE_H
#define STABLE_H

#include <iostream>
#include <string>

using namespace std;

// Tipe data bentukan

// child list: data kuda (Singly Linked List)
struct InfoKuda {
    int idKuda;
    string namaKuda;
    string breed;       // Jenis misal: Arabian, Missouri Fox Trotter, Mustang
    string coat;        // Warna bulu: White, Silver Dapple, Dark
    int health;         // 0 - 100
    int stamina;        // 0 - 100
    int bondingLevel;   // 1 - 4
    bool isActive;      // true jika sedang jadi kuda utama
};

struct ElmKuda {
    InfoKuda info;
    ElmKuda* nextKuda;
};

typedef ElmKuda* addressKuda;

// parent list: data stable (Doubly Linked List)
struct InfoStable {
    int idStable;
    string namaStable;
    string lokasi;
    int kapasitasMax;
    int jumlahKuda;
};

struct ElmStable {
    InfoStable info;
    ElmStable* nextStable;
    ElmStable* prevStable;
    addressKuda firstKuda; // pointer ke child list kuda
};

typedef ElmStable* addressStable;

struct ListStable {
    addressStable first;
    addressStable last;
};

// Queue: antrean perawatan kuda (FIFO)
struct InfoCare {
    int idKuda;
    string namaKuda;
    string jenisPerawatan; // "Grooming & Feeding" atau "Horse Care Package"
};

struct ElmQueue {
    InfoCare info;
    ElmQueue* next;
};

typedef ElmQueue* addressQueue;

struct CareQueue {
    addressQueue head;
    addressQueue tail;
};

//primitif multi linked list
void createListStable(ListStable &L);
addressStable alokasiStable(InfoStable data);
addressKuda alokasiKuda(InfoKuda data);

void insertLastStable(ListStable &L, addressStable P);
void insertLastKuda(addressStable S, addressKuda K);

addressStable findStable(ListStable L, int idStable);
addressKuda findKudaGlobal(ListStable L, int idKuda, addressStable &parentStable);
void deleteKuda(addressStable S, int idKuda);

void showAllStableAndHorses(ListStable L);

// primitif queue
void createQueue(CareQueue &Q);
bool isQueueEmpty(CareQueue Q);
addressQueue alokasiQueue(InfoCare data);
void enqueueCare(CareQueue &Q, addressQueue P);
addressQueue dequeueCare(CareQueue &Q);
void showCareQueue(CareQueue Q);

// subprogram mekanink RDR2
void initDummyData(ListStable &L);
void setActiveHorse(ListStable &L, int idKuda);
void transferHorse(ListStable &L, int idKuda, int idStableTujuan);
void processCareQueue(ListStable &L, CareQueue &Q);

#endif
