#ifndef MAHASISWA_H_INCLUDED
#define MAHASISWA_H_INCLUDED

#include "types.h"

void createListMahasiswa(ListMahasiswa &L);

bool isEmptyMahasiswa(ListMahasiswa L);

adrMahasiswa allocateMahasiswa(Mahasiswa x);

adrMahasiswa findMahasiswa(ListMahasiswa L, string nim);

bool insertFirstMahasiswa(ListMahasiswa &L, adrBST &root, Mahasiswa x);

int hitungTotalPoinMahasiswa(adrMahasiswa mhs);

bool deleteMahasiswa(ListMahasiswa &L, adrBST &root, string nim);

void showAllMahasiswaWithKomunitas(ListMahasiswa L);

void rekapKeaktifanPerAngkatan(ListMahasiswa L);

void deleteAllMahasiswa(ListMahasiswa &L);

#endif
