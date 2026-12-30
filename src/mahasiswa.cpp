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

bool deleteMahasiswa(ListMahasiswa &L, adrBST &root, string nim) {
    bool success = false;
    adrMahasiswa curr = L.first;
    adrMahasiswa prev = NULL;
    bool found = false;

    while (curr != NULL && !found) {
        if (curr->info.nim == nim) {
            found = true;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }

    if (found) {

        int totalPoin = hitungTotalPoinMahasiswa(curr);
        deleteBST(root, totalPoin, curr->info.nim);

        adrRelasi r = curr->firstRelasi;
        while (r != NULL) {
            adrRelasi hapusR = r;
            r = r->next;
            delete hapusR;
        }
        curr->firstRelasi = NULL;

        if (prev == NULL) {
            L.first = curr->next;
        } else {
            prev->next = curr->next;
        }
        delete curr;
        success = true;
    }
    return success;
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

static bool isAngkatanProcessedBefore(ListMahasiswa L, adrMahasiswa target, int angkatan) {
    adrMahasiswa p = L.first;
    bool seen = false;
    while (p != NULL && p != target && !seen) {
        if (p->info.angkatan == angkatan) {
            seen = true;
        } else {
            p = p->next;
        }
    }
    return seen;
}

void rekapKeaktifanPerAngkatan(ListMahasiswa L) {
    if (isEmptyMahasiswa(L)) {
        cout << "  (Belum ada data mahasiswa)" << endl;
    } else {
        cout << "  " << left << setw(12) << "Angkatan"
             << setw(14) << "Jml Mhs"
             << setw(14) << "Total Poin"
             << "Rata-rata Poin" << right << endl;
        cout << "  ------------------------------------------------------" << endl;

        adrMahasiswa m = L.first;
        while (m != NULL) {
            int ang = m->info.angkatan;
            if (!isAngkatanProcessedBefore(L, m, ang)) {
                int jmlMhs = 0;
                int sumPoin = 0;
                adrMahasiswa q = m;
                while (q != NULL) {
                    if (q->info.angkatan == ang) {
                        jmlMhs = jmlMhs + 1;
                        sumPoin = sumPoin + hitungTotalPoinMahasiswa(q);
                    }
                    q = q->next;
                }
                double rata = 0.0;
                if (jmlMhs > 0) {
                    rata = static_cast<double>(sumPoin) / jmlMhs;
                }
                cout << "  " << left << setw(12) << ang
                     << setw(14) << jmlMhs
                     << setw(14) << sumPoin
                     << fixed << setprecision(2) << rata << right << endl;
            }
            m = m->next;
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
