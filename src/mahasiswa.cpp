#include <iostream>
#include <iomanip>
#include "mahasiswa.h"
#include "bst.h"

using namespace std;

void createListMahasiswa(ListMahasiswa &L) {
    L.first = NULL;
}

bool isEmptyMahasiswa(ListMahasiswa L) {
    return (L.first == NULL);
}

adrMahasiswa allocateMahasiswa(Mahasiswa x) {
    adrMahasiswa P = new ElmMahasiswa;
    P->info = x;
    P->firstRelasi = NULL;
    P->next = NULL;
    return P;
}

adrMahasiswa findMahasiswa(ListMahasiswa L, string nim) {
    adrMahasiswa curr = L.first;
    bool found = false;
    while (curr != NULL && !found) {
        if (curr->info.nim == nim) {
            found = true;
        } else {
            curr = curr->next;
        }
    }
    return curr;
}

bool insertFirstMahasiswa(ListMahasiswa &L, adrBST &root, Mahasiswa x) {
    bool success = false;
    if (findMahasiswa(L, x.nim) == NULL) {
        adrMahasiswa P = allocateMahasiswa(x);
        P->next = L.first;
        L.first = P;
        insertBST(root, 0, P);
        success = true;
    }
    return success;
}

int hitungTotalPoinMahasiswa(adrMahasiswa mhs) {
    int total = 0;
    if (mhs != NULL) {
        adrRelasi r = mhs->firstRelasi;
        while (r != NULL) {
            total = total + r->info.poinKeaktifan;
            r = r->next;
        }
    }
    return total;
}

void showAllMahasiswaWithKomunitas(ListMahasiswa L) {
    if (isEmptyMahasiswa(L)) {
        cout << "  (Belum ada data mahasiswa)" << endl;
    } else {
        adrMahasiswa m = L.first;
        int no = 1;
        while (m != NULL) {
            int totalPoin = hitungTotalPoinMahasiswa(m);
            cout << "  " << no << ". [" << m->info.nim << "] " << m->info.nama
                 << " | Prodi: " << m->info.prodi
                 << " | Angkatan: " << m->info.angkatan
                 << " | Total Poin: " << totalPoin << endl;

            adrRelasi r = m->firstRelasi;
            if (r == NULL) {
                cout << "     - Belum bergabung dengan komunitas mana pun." << endl;
            } else {
                while (r != NULL) {
                    cout << "     - [" << r->komunitas->info.kode << "] "
                         << r->komunitas->info.nama
                         << " (" << r->komunitas->info.kategori << ")"
                         << " | Jabatan: " << r->info.jabatan
                         << " | Poin: " << r->info.poinKeaktifan << endl;
                    r = r->next;
                }
            }
            m = m->next;
            no = no + 1;
        }
    }
}

void deleteAllMahasiswa(ListMahasiswa &L) {
    adrMahasiswa m = L.first;
    while (m != NULL) {
        adrRelasi r = m->firstRelasi;
        while (r != NULL) {
            adrRelasi hapusR = r;
            r = r->next;
            delete hapusR;
        }
        adrMahasiswa hapusM = m;
        m = m->next;
        delete hapusM;
    }
    L.first = NULL;
}
