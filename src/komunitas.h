#ifndef KOMUNITAS_H_INCLUDED
#define KOMUNITAS_H_INCLUDED

#include "types.h"

void createListKomunitas(ListKomunitas &L);
bool isEmptyKomunitas(ListKomunitas L);
adrKomunitas allocateKomunitas(Komunitas x);
adrKomunitas findKomunitas(ListKomunitas L, string kode);
bool insertLastKomunitas(ListKomunitas &L, Komunitas x);
int countAnggotaKomunitas(ListMahasiswa LM, adrKomunitas K);
void showAllKomunitasWithAnggota(ListKomunitas LK, ListMahasiswa LM);
void deleteAllKomunitas(ListKomunitas &LK);

#endif
