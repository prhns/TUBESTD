
#ifndef KOPERASI_H_INCLUDED
#define KOPERASI_H_INCLUDED

#include <string>

using namespace std;

struct DataAnggota {
    string noAnggota;
    string nama;
    string unitKerja;
    int simpananPokok;
};

struct DataPinjaman {
    string kodePinjaman;
    int pokokPinjaman;
    int tenorBulan;
    int sisaPinjaman;
    int jatuhTempo;
    string status;
};

typedef struct ElmPinjaman* adrPinjaman;
typedef struct ElmAnggota* adrAnggota;

struct ElmPinjaman {
    DataPinjaman info;
    adrPinjaman next;
};

struct ElmAnggota {
    DataAnggota info;
    adrPinjaman firstPinjaman;
    adrAnggota next;
};

struct ListAnggota {
    adrAnggota first;
};

typedef struct NodeBST* adrBST;

struct NodeBST {
    int keyJatuhTempo;
    adrPinjaman refPinjaman;
    adrAnggota refAnggota;
    adrBST left;
    adrBST right;
};

struct TreeJadwal {
    adrBST root;
};

//MLL
void createListAnggota(ListAnggota &L);
bool isEmptyAnggota(ListAnggota L);
adrAnggota alokasiAnggota(DataAnggota x);
adrPinjaman alokasiPinjaman(DataPinjaman x);
void insertLastAnggota(ListAnggota &L, adrAnggota P);
void insertFirstPinjaman(adrAnggota P, adrPinjaman C);
adrAnggota cariAnggota(ListAnggota L, string noAnggota);
adrPinjaman cariPinjamanAnggota(adrAnggota P, string kodePinjaman);
void hapusPinjamanDariAnggota(adrAnggota P, string kodePinjaman, adrPinjaman &terhapus);
void hapusAnggota(ListAnggota &L, string noAnggota, adrAnggota &terhapus);
void tampilkanSemuaAnggotaPinjaman(ListAnggota L);
int hitungJumlahPinjamanAnggota(adrAnggota P);
int hitungPinjamanAktifAnggota(adrAnggota P);

//BST
void createTree(TreeJadwal &T);
bool isEmptyTree(TreeJadwal T);
adrBST alokasiNodeBST(int key, adrPinjaman p, adrAnggota a);
void insertBST(TreeJadwal &T, adrBST newNode);
adrBST searchBST(adrBST root, int key);
adrBST findMinBST(adrBST root);
adrBST findMaxBST(adrBST root);
void deleteNodeBST(adrBST &root, int key);
void deleteByPinjamanRef(adrBST &root, adrPinjaman target);
void inorderBST(adrBST root);
void preorderBST(adrBST root);
void postorderBST(adrBST root);
int tinggiBST(adrBST root);
int jumlahNodeBST(adrBST root);

//Fungsi Wajib (Topik 3)
bool ajukanPinjaman(ListAnggota &L, TreeJadwal &T, string noAnggota, DataPinjaman baru);
bool catatAngsuran(ListAnggota &L, TreeJadwal &T, string noAnggota, string kodePinjaman, int bayar);
void tampilJatuhTempoSebelum(adrBST root, int batasTanggal, bool &adaData);
void tampilStatistikKoperasi(ListAnggota L);

#endif // KOPERASI_H_INCLUDED
