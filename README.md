# Tubes-StrukDat-RDR2-Stable
Simulasi Replikasi Mekanik Red Dead Redemption 2: Horse &amp; Stable Management (C++ Console)


# Red Dead Redemption 2: Horse & Stable Management (C++ Console)
Tugas Besar Mata Kuliah Struktur Data — Semester Ganjil 2026/2027.

## Identitas Mahasiswa
* **Nama:** Maggie Arsyad Hadiyanto
* **NIM:** 103042680010

## Deskripsi Proyek
Program simulasi berbasis console (C++) yang mereplikasi mekanik **Horse & Stable Management** dari game *Red Dead Redemption 2*. Pemain dapat mengelola beberapa lokasi kandang (*Stable*), menitipkan dan membeli kuda, mengatur kuda utama (*Active Horse*), memindahkan kuda antar-kandang, serta melakukan perawatan kuda melalui sistem antrean.

## Struktur Data yang Digunakan
1. **Multi Linked List (Nonlinier):** Parent list berbentuk *Doubly Linked List* untuk daftar *Stable*, dan child list berbentuk *Singly Linked List* untuk daftar *Kuda* pada tiap *Stable*.
2. **Queue (Linier):** Digunakan untuk mekanik *Stable Care Queue* (antrean perawatan kuda) dengan prinsip FIFO.

## Fitur Utama
* Menampilkan seluruh daftar *Stable* beserta koleksi kuda di dalamnya.
* Menambah/membeli kuda baru ke *Stable* tertentu (dengan validasi kapasitas).
* Mencari data kuda berdasarkan ID atau nama.
* Mengatur kuda utama (*Active Horse*).
* Memindahkan kuda antar-*Stable* (*Transfer Horse*).
* Mendaftarkan dan memproses antrean perawatan kuda (*Care Queue*) untuk meningkatkan *Health*, *Stamina*, dan *Bonding Level*.
* Menjual/menghapus kuda dari *Stable*.
