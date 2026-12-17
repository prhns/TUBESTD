#include "Koperasi.h"
#include <iostream>

using namespace std;

void createTree(TreeJadwal &T) {
    T.root = nullptr;
}

bool isEmptyTree(TreeJadwal T) {
    return (T.root == nullptr);
}

adrBST alokasiNodeBST(int key, adrPinjaman p, adrAnggota a) {
    adrBST N = new NodeBST;
    N->keyJatuhTempo = key;
    N->refPinjaman = p;
    N->refAnggota = a;
    N->left = nullptr;
    N->right = nullptr;
    return N;
}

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

adrBST findMinBST(adrBST root) {
    adrBST curr = root;
    if (curr != nullptr) {
        while (curr->left != nullptr) {
            curr = curr->left;
        }
    }
    return curr;
}

adrBST findMaxBST(adrBST root) {
    adrBST curr = root;
    if (curr != nullptr) {
        while (curr->right != nullptr) {
            curr = curr->right;
        }
    }
    return curr;
}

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

void deleteByPinjamanRef(adrBST &root, adrPinjaman target) {
    if (root != nullptr && target != nullptr) {
        deleteByPinjamanRef(root->left, target);
        deleteByPinjamanRef(root->right, target);

        if (root->refPinjaman == target) {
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
                deleteByPinjamanRef(root->right, succ->refPinjaman);
            }
        }
    }
}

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

void preorderBST(adrBST root) {
    if (root != nullptr) {
        cout << "  [" << root->keyJatuhTempo << "] " << root->refPinjaman->info.kodePinjaman << "\n";
        preorderBST(root->left);
        preorderBST(root->right);
    }
}

void postorderBST(adrBST root) {
    if (root != nullptr) {
        postorderBST(root->left);
        postorderBST(root->right);
        cout << "  [" << root->keyJatuhTempo << "] " << root->refPinjaman->info.kodePinjaman << "\n";
    }
}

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

int jumlahNodeBST(adrBST root) {
    int total = 0;
    if (root != nullptr) {
        total = 1 + jumlahNodeBST(root->left) + jumlahNodeBST(root->right);
    }
    return total;
}
