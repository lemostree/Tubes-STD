#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include "types.h"

void createBST(adrBST &root);
adrBST allocateBST(int totalPoin, adrMahasiswa mhs);
void insertBST(adrBST &root, int totalPoin, adrMahasiswa mhs);
void searchBSTByPoin(adrBST root, int keyPoin, bool &found);
adrBST findMinBST(adrBST root);
adrBST findMaxBST(adrBST root);
void deleteBST(adrBST &root, int totalPoin, string nim);
void updateBST(adrBST &root, int poinLama, int poinBaru, adrMahasiswa mhs);
void printInOrder(adrBST root);
int countNodesBST(adrBST root);
void deleteAllBST(adrBST &root);

#endif
