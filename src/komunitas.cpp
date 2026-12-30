#include <iostream>
#include <iomanip>
#include "komunitas.h"
#include "mahasiswa.h"
#include "relasi.h"

using namespace std;

void createListKomunitas(ListKomunitas &L) {
    L.first = NULL;
}

bool isEmptyKomunitas(ListKomunitas L) {
    return (L.first == NULL);
}

adrKomunitas allocateKomunitas(Komunitas x) {
    adrKomunitas P = new ElmKomunitas;
    P->info = x;
    P->next = NULL;
    return P;
}

adrKomunitas findKomunitas(ListKomunitas L, string kode) {
    adrKomunitas curr = L.first;
    bool found = false;
    while (curr != NULL && !found) {
        if (curr->info.kode == kode) {
            found = true;
        } else {
            curr = curr->next;
        }
    }
    return curr;
}

bool insertLastKomunitas(ListKomunitas &L, Komunitas x) {
    bool success = false;
    if (findKomunitas(L, x.kode) == NULL) {
        adrKomunitas P = allocateKomunitas(x);
        if (L.first == NULL) {
            L.first = P;
        } else {
            adrKomunitas curr = L.first;
            while (curr->next != NULL) {
                curr = curr->next;
            }
            curr->next = P;
        }
        success = true;
    }
    return success;
}

int countAnggotaKomunitas(ListMahasiswa LM, adrKomunitas K) {
    int count = 0;
    if (K != NULL) {
        adrMahasiswa m = LM.first;
        while (m != NULL) {
            if (isRelated(m, K)) {
                count = count + 1;
            }
            m = m->next;
        }
    }
    return count;
}

void showAllKomunitasWithAnggota(ListKomunitas LK, ListMahasiswa LM) {
    if (isEmptyKomunitas(LK)) {
        cout << "  (Belum ada data komunitas)" << endl;
    } else {
        adrKomunitas k = LK.first;
        int no = 1;
        while (k != NULL) {
            int jmlAnggota = countAnggotaKomunitas(LM, k);
            cout << "  " << no << ". [" << k->info.kode << "] " << k->info.nama
                 << " | Kategori: " << k->info.kategori
                 << " | Jumlah Anggota: " << jmlAnggota << endl;

            if (jmlAnggota == 0) {
                cout << "     - Belum memiliki anggota." << endl;
            } else {
                adrMahasiswa m = LM.first;
                while (m != NULL) {
                    adrRelasi r = findRelasi(m, k);
                    if (r != NULL) {
                        cout << "     - [" << m->info.nim << "] " << m->info.nama
                             << " (" << m->info.prodi << " " << m->info.angkatan << ")"
                             << " | Jabatan: " << r->info.jabatan
                             << " | Poin: " << r->info.poinKeaktifan << endl;
                    }
                    m = m->next;
                }
            }
            k = k->next;
            no = no + 1;
        }
    }
}

void deleteAllKomunitas(ListKomunitas &LK) {
    adrKomunitas k = LK.first;
    while (k != NULL) {
        adrKomunitas hapus = k;
        k = k->next;
        delete hapus;
    }
    LK.first = NULL;
}
