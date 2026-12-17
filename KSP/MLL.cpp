#include "Koperasi.h"
#include <iostream>

using namespace std;

void createListAnggota(ListAnggota &L) {
    L.first = nullptr;
}

bool isEmptyAnggota(ListAnggota L) {
    return (L.first == nullptr);
}

adrAnggota alokasiAnggota(DataAnggota x) {
    adrAnggota P = new ElmAnggota;
    P->info = x;
    P->firstPinjaman = nullptr;
    P->next = nullptr;
    return P;
}

adrPinjaman alokasiPinjaman(DataPinjaman x) {
    adrPinjaman C = new ElmPinjaman;
    C->info = x;
    C->next = nullptr;
    return C;
}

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

void insertFirstPinjaman(adrAnggota P, adrPinjaman C) {
    if (P != nullptr && C != nullptr) {
        C->next = P->firstPinjaman;
        P->firstPinjaman = C;
    }
}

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
