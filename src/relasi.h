#ifndef RELASI_H_INCLUDED
#define RELASI_H_INCLUDED

#include "types.h"

adrRelasi allocateRelasi(adrKomunitas K, InfoRelasi info);

adrRelasi findRelasi(adrMahasiswa mhs, adrKomunitas K);

bool isRelated(adrMahasiswa mhs, adrKomunitas K);

int countKomunitasByMhs(adrMahasiswa mhs);

int joinKomunitas(adrMahasiswa mhs, adrKomunitas K, adrBST &root, InfoRelasi info);

bool deleteRelasi(adrMahasiswa mhs, adrKomunitas K, adrBST &root);

bool tambahPoinKeaktifan(adrMahasiswa mhs, adrKomunitas K, adrBST &root, int tambahanPoin);

#endif
