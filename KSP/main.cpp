#include "Koperasi.h"
#include <iostream>

using namespace std;

int main() {
    ListAnggota L;
    TreeJadwal T;
    createListAnggota(L);
    createTree(T);

    int pilihan = -1;
    bool selesai = false;

    while (!selesai) {
        cout << "\n=== KOPERASI SIMPAN PINJAM (TOPIK 3) ===\n";
        cout << "1. Tambah Anggota\n";
        cout << "2. Ajukan Pinjaman (Maks. 2 Aktif)\n";
        cout << "3. Catat Angsuran\n";
        cout << "4. Tampilkan Pinjaman Jatuh Tempo Sebelum Tanggal (YYYYMMDD)\n";
        cout << "5. Statistik Anggota & Unit Kerja Terbanyak\n";
        cout << "6. Tampilkan Semua Anggota & Pinjaman (MLL)\n";
        cout << "7. Info & Traversal BST Jadwal\n";
        cout << "0. Exit (Keluar)\n";
        cout << "Pilihan: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Input harus berupa angka!\n";
        } else {
            if (pilihan == 1) {
                DataAnggota a;
                cout << "No Anggota : ";
                cin >> a.noAnggota;
                cout << "Nama       : ";
                cin.ignore();
                getline(cin, a.nama);
                cout << "Unit Kerja : ";
                getline(cin, a.unitKerja);
                cout << "Simp Pokok : ";
                cin >> a.simpananPokok;

                if (cariAnggota(L, a.noAnggota) == nullptr) {
                    insertLastAnggota(L, alokasiAnggota(a));
                    cout << "Anggota berhasil ditambahkan.\n";
                } else {
                    cout << "Nomor anggota sudah terdaftar.\n";
                }
            } else if (pilihan == 2) {
                string noAng;
                DataPinjaman p;
                cout << "No Anggota            : ";
                cin >> noAng;
                cout << "Kode Pinjaman         : ";
                cin >> p.kodePinjaman;
                cout << "Pokok Pinjaman        : ";
                cin >> p.pokokPinjaman;
                cout << "Tenor (bulan)         : ";
                cin >> p.tenorBulan;
                cout << "Jatuh Tempo (YYYYMMDD): ";
                cin >> p.jatuhTempo;

               if (ajukanPinjaman(L, T, noAng, p)) {
                    cout << "Pinjaman berhasil diajukan dan masuk jadwal BST.\n";
                } else {
                    cout << "Gagal mengajukan: anggota tidak ditemukan atau sudah punya 2 pinjaman aktif.\n";
                }
            } else if (pilihan == 3) {
                string noAng, kodePjm;
                int bayar;
                cout << "No Anggota    : ";
                cin >> noAng;
                cout << "Kode Pinjaman : ";
                cin >> kodePjm;
                cout << "Nominal Bayar : ";
                cin >> bayar;

                if (catatAngsuran(L, T, noAng, kodePjm, bayar)) {
                    adrAnggota a = cariAnggota(L, noAng);
                    adrPinjaman p = cariPinjamanAnggota(a, kodePjm);
                    cout << "Angsuran tercatat. Sisa pinjaman: Rp" << p->info.sisaPinjaman
                         << " | Status: " << p->info.status << "\n";
                } else {
                    cout << "Angsuran gagal dicatat (cek data anggota/pinjaman/status).\n";
                }
            } else if (pilihan == 4) {
                int batas;
                bool ada = false;
                cout << "Batas tanggal (YYYYMMDD): ";
                cin >> batas;
                cout << "Pinjaman jatuh tempo sebelum " << batas << ":\n";
                tampilJatuhTempoSebelum(T.root, batas, ada);
                if (!ada) {
                    cout << "  Tidak ada pinjaman jatuh tempo sebelum tanggal tersebut.\n";
                }
            } else if (pilihan == 5) {
                tampilStatistikKoperasi(L);
            } else if (pilihan == 6) {
                tampilkanSemuaAnggotaPinjaman(L);
            } else if (pilihan == 7) {
                cout << "Jumlah node BST : " << jumlahNodeBST(T.root)
                     << " | Tinggi BST : " << tinggiBST(T.root) << "\n";
                cout << "In-Order:\n";
                inorderBST(T.root);
                cout << "Pre-Order:\n";
                preorderBST(T.root);
                cout << "Post-Order:\n";
                postorderBST(T.root);
            } else if (pilihan == 0) {
                selesai = true;
                cout << "Program dihentikan. Sampai jumpa!\n";
            } else {
                cout << "Pilihan tidak valid.\n";
            }
        }
    }

    return 0;
}
