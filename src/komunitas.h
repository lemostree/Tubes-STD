#ifndef KOMUNITAS_H_INCLUDED
#define KOMUNITAS_H_INCLUDED

#include "types.h"

void createListKomunitas(ListKomunitas &L);

bool isEmptyKomunitas(ListKomunitas L);

adrKomunitas allocateKomunitas(Komunitas x);

adrKomunitas findKomunitas(ListKomunitas L, string kode);

bool insertLastKomunitas(ListKomunitas &L, Komunitas x);

int countAnggotaKomunitas(ListMahasiswa LM, adrKomunitas K);

bool deleteKomunitas(ListKomunitas &LK, ListMahasiswa &LM, adrBST &root, string kode);

void showAllKomunitasWithAnggota(ListKomunitas LK, ListMahasiswa LM);

void showTopKomunitasPerKategori(ListKomunitas LK, ListMahasiswa LM);

void rekomendasiKomunitasSeprodi(ListKomunitas LK, ListMahasiswa LM, string nim);

void penentuanKetuaKomunitas(ListKomunitas LK, ListMahasiswa LM, string kode);

void deleteAllKomunitas(ListKomunitas &LK);

#endif
