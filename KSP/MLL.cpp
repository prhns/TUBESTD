#include "Koperasi.h"
#include <iostream>

using namespace std;

/* I.S. : Sembarang
   F.S. : List anggota terinisialisasi kosong (first == nullptr) */
void createListAnggota(ListAnggota &L) {
    L.first = nullptr;
}

bool isEmptyAnggota(ListAnggota L) {
    return (L.first == nullptr);
}

/* I.S. : Data anggota terdefinisi
   F.S. : Mengembalikan alamat elemen anggota baru dengan list pinjaman kosong */
adrAnggota alokasiAnggota(DataAnggota x) {
    adrAnggota P = new ElmAnggota;
    P->info = x;
    P->firstPinjaman = nullptr;
    P->next = nullptr;
    return P;
}

/* I.S. : Data pinjaman terdefinisi
   F.S. : Mengembalikan alamat elemen pinjaman baru */
adrPinjaman alokasiPinjaman(DataPinjaman x) {
    adrPinjaman C = new ElmPinjaman;
    C->info = x;
    C->next = nullptr;
    return C;
}

/* I.S. : L terdefinisi, P teralokasi
   F.S. : P ditambahkan pada posisi paling akhir list anggota */
void insertLastAnggota(ListAnggota &L, adrAnggota P) {
    if (P != nullptr) {
        if (L.first == nullptr) {
            L.first = P;
        } else {
            adrAnggota curr = L.first;
            while (curr->next != nullptr) {
                curr = curr->next;
            }
            curr->next = P;
        }
        P->next = nullptr;
    }
}

/* I.S. : P terdefinisi, C teralokasi
   F.S. : C ditambahkan pada posisi paling awal list pinjaman milik P */
void insertFirstPinjaman(adrAnggota P, adrPinjaman C) {
    if (P != nullptr && C != nullptr) {
        C->next = P->firstPinjaman;
        P->firstPinjaman = C;
    }
}

/* I.S. : L dan noAnggota terdefinisi
   F.S. : Mengembalikan pointer anggota jika ditemukan, atau nullptr jika tidak ada */
adrAnggota cariAnggota(ListAnggota L, string noAnggota) {
    adrAnggota curr = L.first;
    adrAnggota hasil = nullptr;
    bool ketemu = false;

    while (curr != nullptr && !ketemu) {
        if (curr->info.noAnggota == noAnggota) {
            hasil = curr;
            ketemu = true;
        } else {
            curr = curr->next;
        }
    }
    return hasil;
}

/* I.S. : P dan kodePinjaman terdefinisi
   F.S. : Mengembalikan pointer pinjaman milik P jika ditemukan, atau nullptr jika tidak ada */
adrPinjaman cariPinjamanAnggota(adrAnggota P, string kodePinjaman) {
    adrPinjaman hasil = nullptr;
    if (P != nullptr) {
        adrPinjaman curr = P->firstPinjaman;
        bool ketemu = false;

        while (curr != nullptr && !ketemu) {
            if (curr->info.kodePinjaman == kodePinjaman) {
                hasil = curr;
                ketemu = true;
            } else {
                curr = curr->next;
            }
        }
    }
    return hasil;
}

/* I.S. : P dan kodePinjaman terdefinisi
   F.S. : Elemen pinjaman dilepas dari list P dan dikembalikan lewat parameter terhapus */
void hapusPinjamanDariAnggota(adrAnggota P, string kodePinjaman, adrPinjaman &terhapus) {
    terhapus = nullptr;
    if (P != nullptr && P->firstPinjaman != nullptr) {
        adrPinjaman prev = nullptr;
        adrPinjaman curr = P->firstPinjaman;
        bool ketemu = false;

        while (curr != nullptr && !ketemu) {
            if (curr->info.kodePinjaman == kodePinjaman) {
                ketemu = true;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }

        if (ketemu) {
            if (prev == nullptr) {
                P->firstPinjaman = curr->next;
            } else {
                prev->next = curr->next;
            }
            curr->next = nullptr;
            terhapus = curr;
        }
    }
}

/* I.S. : L dan noAnggota terdefinisi
   F.S. : Elemen anggota beserta seluruh list pinjamannya dilepas dari L */
void hapusAnggota(ListAnggota &L, string noAnggota, adrAnggota &terhapus) {
    terhapus = nullptr;
    if (L.first != nullptr) {
        adrAnggota prev = nullptr;
        adrAnggota curr = L.first;
        bool ketemu = false;

        while (curr != nullptr && !ketemu) {
            if (curr->info.noAnggota == noAnggota) {
                ketemu = true;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }

        if (ketemu) {
            adrPinjaman pDel = curr->firstPinjaman;
            while (pDel != nullptr) {
                adrPinjaman nextPin = pDel->next;
                pDel->next = nullptr;
                delete pDel;
                pDel = nextPin;
            }
            curr->firstPinjaman = nullptr;

            if (prev == nullptr) {
                L.first = curr->next;
            } else {
                prev->next = curr->next;
            }
            curr->next = nullptr;
            terhapus = curr;
        }
    }
}

/* I.S. : L terdefinisi
   F.S. : Seluruh data anggota beserta daftar pinjamannya tampil ke layar */
void tampilkanSemuaAnggotaPinjaman(ListAnggota L) {
    if (L.first == nullptr) {
        cout << "Belum ada data anggota koperasi.\n";
    } else {
        adrAnggota pAng = L.first;
        int idx = 1;
        while (pAng != nullptr) {
            cout << "\n[" << idx << "] No Anggota : " << pAng->info.noAnggota
                 << " | Nama : " << pAng->info.nama
                 << " | Unit : " << pAng->info.unitKerja
                 << " | Simp. Pokok : Rp" << pAng->info.simpananPokok << "\n";

            adrPinjaman pPin = pAng->firstPinjaman;
            if (pPin == nullptr) {
                cout << "    -> Tidak memiliki riwayat pinjaman.\n";
            } else {
                while (pPin != nullptr) {
                    cout << "    -> Kode: " << pPin->info.kodePinjaman
                         << " | Pokok: Rp" << pPin->info.pokokPinjaman
                         << " | Sisa: Rp" << pPin->info.sisaPinjaman
                         << " | Tenor: " << pPin->info.tenorBulan << " bln"
                         << " | Jatuh Tempo: " << pPin->info.jatuhTempo
                         << " | Status: " << pPin->info.status << "\n";
                    pPin = pPin->next;
                }
            }
            pAng = pAng->next;
            idx++;
        }
    }
}

/* I.S. : P terdefinisi
   F.S. : Mengembalikan total jumlah elemen pinjaman milik P */
int hitungJumlahPinjamanAnggota(adrAnggota P) {
    int total = 0;
    if (P != nullptr) {
        adrPinjaman curr = P->firstPinjaman;
        while (curr != nullptr) {
            total++;
            curr = curr->next;
        }
    }
    return total;
}

/* I.S. : P terdefinisi
   F.S. : Mengembalikan jumlah pinjaman dengan status "AKTIF" milik P */
int hitungPinjamanAktifAnggota(adrAnggota P) {
    int aktif = 0;
    if (P != nullptr) {
        adrPinjaman curr = P->firstPinjaman;
        while (curr != nullptr) {
            if (curr->info.status == "AKTIF") {
                aktif++;
            }
            curr = curr->next;
        }
    }
    return aktif;
}
