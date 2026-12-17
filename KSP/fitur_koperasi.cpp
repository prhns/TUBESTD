#include "Koperasi.h"
#include <iostream>

using namespace std;

bool cekKodePinjamanGlobal(ListAnggota L, string kodePinjaman) {
    bool ada = false;
    adrAnggota curr = L.first;
    while (curr != nullptr && !ada) {
        if (cariPinjamanAnggota(curr, kodePinjaman) != nullptr) {
            ada = true;
        }
        curr = curr->next;
    }
    return ada;
}

bool ajukanPinjaman(ListAnggota &L, TreeJadwal &T, string noAnggota, DataPinjaman baru) {
    bool sukses = false;
    adrAnggota P = cariAnggota(L, noAnggota);

    if (P != nullptr && !cekKodePinjamanGlobal(L, baru.kodePinjaman)) {
        int aktif = hitungPinjamanAktifAnggota(P);
        if (aktif < 2 && baru.pokokPinjaman > 0 && baru.tenorBulan > 0) {
            baru.sisaPinjaman = baru.pokokPinjaman;
            baru.status = "AKTIF";

            adrPinjaman C = alokasiPinjaman(baru);
            insertFirstPinjaman(P, C);

            adrBST N = alokasiNodeBST(baru.jatuhTempo, C, P);
            insertBST(T, N);
            sukses = true;
        }
    }
    return sukses;
}
bool catatAngsuran(ListAnggota &L, TreeJadwal &T, string noAnggota, string kodePinjaman, int bayar) {
    bool berhasil = false;
    adrAnggota P = cariAnggota(L, noAnggota);

    if (P != nullptr && bayar > 0) {
        adrPinjaman C = cariPinjamanAnggota(P, kodePinjaman);
        if (C != nullptr && C->info.status == "AKTIF") {
            C->info.sisaPinjaman -= bayar;
            if (C->info.sisaPinjaman <= 0) {
                C->info.sisaPinjaman = 0;
                C->info.status = "LUNAS";
                deleteByPinjamanRef(T.root, C);
            }
            berhasil = true;
        }
    }
    return berhasil;
}

void tampilJatuhTempoSebelum(adrBST root, int batasTanggal, bool &adaData) {
    if (root != nullptr) {
        tampilJatuhTempoSebelum(root->left, batasTanggal, adaData);

        if (root->keyJatuhTempo < batasTanggal) {
            if (root->refPinjaman->info.status == "AKTIF") {
                cout << "  - Jatuh Tempo: " << root->keyJatuhTempo
                     << " | Kode Pinjaman: " << root->refPinjaman->info.kodePinjaman
                     << " | Anggota: " << root->refAnggota->info.nama
                     << " (" << root->refAnggota->info.noAnggota << ")"
                     << " | Sisa: Rp" << root->refPinjaman->info.sisaPinjaman
                     << " | Status: " << root->refPinjaman->info.status << "\n";
                adaData = true;
            }
            tampilJatuhTempoSebelum(root->right, batasTanggal, adaData);
        }
    }
}

void tampilStatistikKoperasi(ListAnggota L) {
    if (L.first == nullptr) {
        cout << "Data anggota masih kosong.\n";
    } else {
        adrAnggota topAnggota = nullptr;
        int maxSisa = -1;

        adrAnggota pAng = L.first;
        while (pAng != nullptr) {
            int totalSisaAnggota = 0;
            adrPinjaman pPin = pAng->firstPinjaman;
            while (pPin != nullptr) {
                totalSisaAnggota += pPin->info.sisaPinjaman;
                pPin = pPin->next;
            }

            if (totalSisaAnggota > maxSisa) {
                maxSisa = totalSisaAnggota;
                topAnggota = pAng;
            }
            pAng = pAng->next;
        }

        cout << "\n--- Statistik Koperasi ---\n";
        if (topAnggota != nullptr) {
            cout << "Anggota dengan total sisa pinjaman terbesar: "
                 << topAnggota->info.nama << " (" << topAnggota->info.noAnggota << ")"
                 << " - Total Sisa: Rp" << maxSisa << "\n";
        }

        struct RekapUnit {
            string unit;
            int jumlahPeminjam;
        };

        int nUnit = 0;
        adrAnggota hitungUnitAng = L.first;
        while (hitungUnitAng != nullptr) {
            nUnit++;
            hitungUnitAng = hitungUnitAng->next;
        }

        RekapUnit *daftarUnit = new RekapUnit[nUnit];
        int terisi = 0;

        adrAnggota scanAng = L.first;
        while (scanAng != nullptr) {
            bool punyaPinjaman = (scanAng->firstPinjaman != nullptr);
            if (punyaPinjaman) {
                int idxUnit = -1;
                int i = 0;
                while (i < terisi && idxUnit == -1) {
                    if (daftarUnit[i].unit == scanAng->info.unitKerja) {
                        idxUnit = i;
                    }
                    i++;
                }

                if (idxUnit == -1) {
                    daftarUnit[terisi].unit = scanAng->info.unitKerja;
                    daftarUnit[terisi].jumlahPeminjam = 1;
                    terisi++;
                } else {
                    daftarUnit[idxUnit].jumlahPeminjam++;
                }
            }
            scanAng = scanAng->next;
        }

        if (terisi == 0) {
            cout << "Belum ada anggota yang memiliki pinjaman.\n";
        } else {
            int maxPeminjam = -1;
            int k = 0;
            while (k < terisi) {
                if (daftarUnit[k].jumlahPeminjam > maxPeminjam) {
                    maxPeminjam = daftarUnit[k].jumlahPeminjam;
                }
                k++;
            }

            cout << "Unit kerja dengan jumlah peminjam terbanyak (" << maxPeminjam << " peminjam):\n";
            int m = 0;
            while (m < terisi) {
                if (daftarUnit[m].jumlahPeminjam == maxPeminjam) {
                    cout << "  * " << daftarUnit[m].unit << "\n";
                }
                m++;
            }
        }

        delete[] daftarUnit;
    }
}
