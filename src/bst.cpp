#include <iostream>
#include <iomanip>
#include "bst.h"

using namespace std;

void createBST(adrBST &root) {
    root = NULL;
}

adrBST allocateBST(int totalPoin, adrMahasiswa mhs) {
    adrBST P = new NodeBST;
    P->totalPoin = totalPoin;
    P->mhs = mhs;
    P->left = NULL;
    P->right = NULL;
    return P;
}

static bool isLessKey(int p1, string nim1, int p2, string nim2) {
    bool result = false;
    if (p1 < p2) {
        result = true;
    } else if (p1 == p2 && nim1 < nim2) {
        result = true;
    }
    return result;
}

void insertBST(adrBST &root, int totalPoin, adrMahasiswa mhs) {
    if (root == NULL) {
        root = allocateBST(totalPoin, mhs);
    } else {
        string nimBaru = mhs->info.nim;
        string nimNode = root->mhs->info.nim;
        if (isLessKey(totalPoin, nimBaru, root->totalPoin, nimNode)) {
            insertBST(root->left, totalPoin, mhs);
        } else if (totalPoin != root->totalPoin || nimBaru != nimNode) {
            insertBST(root->right, totalPoin, mhs);
        }
    }
}

void searchBSTByPoin(adrBST root, int keyPoin, bool &found) {
    if (root != NULL) {
        if (keyPoin <= root->totalPoin) {
            searchBSTByPoin(root->left, keyPoin, found);
        }
        if (root->totalPoin == keyPoin) {
            found = true;
            cout << "  - [" << root->mhs->info.nim << "] "
                 << root->mhs->info.nama << " (" << root->mhs->info.prodi
                 << ", " << root->mhs->info.angkatan << ") | Total Poin: "
                 << root->totalPoin << endl;
        }
        if (keyPoin >= root->totalPoin) {
            searchBSTByPoin(root->right, keyPoin, found);
        }
    }
}

adrBST findMinBST(adrBST root) {
    adrBST curr = root;
    if (curr != NULL) {
        while (curr->left != NULL) {
            curr = curr->left;
        }
    }
    return curr;
}

adrBST findMaxBST(adrBST root) {
    adrBST curr = root;
    if (curr != NULL) {
        while (curr->right != NULL) {
            curr = curr->right;
        }
    }
    return curr;
}

void deleteBST(adrBST &root, int totalPoin, string nim) {
    if (root != NULL) {
        string nimNode = root->mhs->info.nim;
        if (isLessKey(totalPoin, nim, root->totalPoin, nimNode)) {
            deleteBST(root->left, totalPoin, nim);
        } else if (totalPoin != root->totalPoin || nim != nimNode) {
            deleteBST(root->right, totalPoin, nim);
        } else {
            if (root->left == NULL && root->right == NULL) {
                delete root;
                root = NULL;
            } else if (root->left == NULL) {
                adrBST temp = root;
                root = root->right;
                delete temp;
            } else if (root->right == NULL) {
                adrBST temp = root;
                root = root->left;
                delete temp;
            } else {
                adrBST succ = findMinBST(root->right);
                root->totalPoin = succ->totalPoin;
                root->mhs = succ->mhs;
                deleteBST(root->right, succ->totalPoin, succ->mhs->info.nim);
            }
        }
    }
}

void updateBST(adrBST &root, int poinLama, int poinBaru, adrMahasiswa mhs) {
    if (mhs != NULL) {
        deleteBST(root, poinLama, mhs->info.nim);
        insertBST(root, poinBaru, mhs);
    }
}

void printInOrder(adrBST root) {
    if (root != NULL) {
        printInOrder(root->left);
        cout << "  " << setw(4) << root->totalPoin << " poin | "
             << left << setw(12) << root->mhs->info.nim << " | "
             << setw(22) << root->mhs->info.nama << " | "
             << root->mhs->info.prodi << " (" << root->mhs->info.angkatan << ")"
             << right << endl;
        printInOrder(root->right);
    }
}

int countNodesBST(adrBST root) {
    int total = 0;
    if (root != NULL) {
        total = 1 + countNodesBST(root->left) + countNodesBST(root->right);
    }
    return total;
}

void deleteAllBST(adrBST &root) {
    if (root != NULL) {
        deleteAllBST(root->left);
        deleteAllBST(root->right);
        delete root;
        root = NULL;
    }
}
