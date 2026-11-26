#include "Koperasi.h"
#include <iostream>

using namespace std;

/* I.S. : Sembarang
   F.S. : Tree jadwal jatuh tempo terinisialisasi kosong (root == nullptr) */
void createTree(TreeJadwal &T) {
    T.root = nullptr;
}

bool isEmptyTree(TreeJadwal T) {
    return (T.root == nullptr);
}

/* I.S. : key, p, dan a terdefinisi
   F.S. : Mengembalikan node BST baru dengan anak kiri dan kanan nullptr */
adrBST alokasiNodeBST(int key, adrPinjaman p, adrAnggota a) {
    adrBST N = new NodeBST;
    N->keyJatuhTempo = key;
    N->refPinjaman = p;
    N->refAnggota = a;
    N->left = nullptr;
    N->right = nullptr;
    return N;
}

/* I.S. : T terdefinisi, newNode teralokasi
   F.S. : newNode masuk ke BST (key < root ke kiri, key >= root ke kanan) */
void insertBST(TreeJadwal &T, adrBST newNode) {
    if (newNode != nullptr) {
        newNode->left = nullptr;
        newNode->right = nullptr;

        if (T.root == nullptr) {
            T.root = newNode;
        } else {
            adrBST curr = T.root;
            bool masuk = false;

            while (!masuk) {
                if (newNode->keyJatuhTempo < curr->keyJatuhTempo) {
                    if (curr->left == nullptr) {
                        curr->left = newNode;
                        masuk = true;
                    } else {
                        curr = curr->left;
                    }
                } else {
                    if (curr->right == nullptr) {
                        curr->right = newNode;
                        masuk = true;
                    } else {
                        curr = curr->right;
                    }
                }
            }
        }
    }
}

/* I.S. : root dan key terdefinisi
   F.S. : Mengembalikan pointer node pertama yang cocok dengan key, atau nullptr */
adrBST searchBST(adrBST root, int key) {
    adrBST curr = root;
    adrBST hasil = nullptr;
    bool ketemu = false;

    while (curr != nullptr && !ketemu) {
        if (curr->keyJatuhTempo == key) {
            hasil = curr;
            ketemu = true;
        } else if (key < curr->keyJatuhTempo) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return hasil;
}

/* I.S. : root terdefinisi
   F.S. : Mengembalikan node dengan nilai key terkecil pada subpohon root */
adrBST findMinBST(adrBST root) {
    adrBST curr = root;
    if (curr != nullptr) {
        while (curr->left != nullptr) {
            curr = curr->left;
        }
    }
    return curr;
}

/* I.S. : root terdefinisi
   F.S. : Mengembalikan node dengan nilai key terbesar pada subpohon root */
adrBST findMaxBST(adrBST root) {
    adrBST curr = root;
    if (curr != nullptr) {
        while (curr->right != nullptr) {
            curr = curr->right;
        }
    }
    return curr;
}

/* I.S. : root dan key terdefinisi
   F.S. : Node dengan key tersebut dihapus (menangani daun, 1 anak, dan 2 anak) */
void deleteNodeBST(adrBST &root, int key) {
    if (root != nullptr) {
        if (key < root->keyJatuhTempo) {
            deleteNodeBST(root->left, key);
        } else if (key > root->keyJatuhTempo) {
            deleteNodeBST(root->right, key);
        } else {
            if (root->left == nullptr && root->right == nullptr) {
                delete root;
                root = nullptr;
            } else if (root->left == nullptr) {
                adrBST temp = root;
                root = root->right;
                delete temp;
            } else if (root->right == nullptr) {
                adrBST temp = root;
                root = root->left;
                delete temp;
            } else {
                adrBST succ = findMinBST(root->right);
                root->keyJatuhTempo = succ->keyJatuhTempo;
                root->refPinjaman = succ->refPinjaman;
                root->refAnggota = succ->refAnggota;
                deleteNodeBST(root->right, succ->keyJatuhTempo);
            }
        }
    }
}

/* I.S. : root dan target terdefinisi
   F.S. : Menghapus node BST yang menunjuk ke pinjaman target jika ada */
void deleteByPinjamanRef(adrBST &root, adrPinjaman target) {
    if (root != nullptr && target != nullptr) {
        deleteByPinjamanRef(root->left, target);
        deleteByPinjamanRef(root->right, target);

        if (root->refPinjaman == target) {
            deleteNodeBST(root, root->keyJatuhTempo);
        }
    }
}

/* I.S. : root terdefinisi
   F.S. : Menampilkan traversal In-Order (urut tanggal jatuh tempo menaik) */
void inorderBST(adrBST root) {
    if (root != nullptr) {
        inorderBST(root->left);
        cout << "  [" << root->keyJatuhTempo << "] Pinjaman: "
             << root->refPinjaman->info.kodePinjaman
             << " | Anggota: " << root->refAnggota->info.nama
             << " | Sisa: Rp" << root->refPinjaman->info.sisaPinjaman
             << " (" << root->refPinjaman->info.status << ")\n";
        inorderBST(root->right);
    }
}

/* I.S. : root terdefinisi
   F.S. : Menampilkan traversal Pre-Order */
void preorderBST(adrBST root) {
    if (root != nullptr) {
        cout << "  [" << root->keyJatuhTempo << "] " << root->refPinjaman->info.kodePinjaman << "\n";
        preorderBST(root->left);
        preorderBST(root->right);
    }
}

/* I.S. : root terdefinisi
   F.S. : Menampilkan traversal Post-Order */
void postorderBST(adrBST root) {
    if (root != nullptr) {
        postorderBST(root->left);
        postorderBST(root->right);
        cout << "  [" << root->keyJatuhTempo << "] " << root->refPinjaman->info.kodePinjaman << "\n";
    }
}

/* I.S. : root terdefinisi
   F.S. : Mengembalikan tinggi pohon (pohon kosong = -1, satu node = 0) */
int tinggiBST(adrBST root) {
    int hasil = -1;
    if (root != nullptr) {
        int kiri = tinggiBST(root->left);
        int kanan = tinggiBST(root->right);
        if (kiri > kanan) {
            hasil = kiri + 1;
        } else {
            hasil = kanan + 1;
        }
    }
    return hasil;
}

/* I.S. : root terdefinisi
   F.S. : Mengembalikan jumlah seluruh node pada BST */
int jumlahNodeBST(adrBST root) {
    int total = 0;
    if (root != nullptr) {
        total = 1 + jumlahNodeBST(root->left) + jumlahNodeBST(root->right);
    }
    return total;
}
