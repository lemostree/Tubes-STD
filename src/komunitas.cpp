#include <iostream>
#include <iomanip>
#include "komunitas.h"
#include "mahasiswa.h"
#include "relasi.h"
#include "bst.h"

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

bool deleteKomunitas(ListKomunitas &LK, ListMahasiswa &LM, adrBST &root, string kode) {
    bool success = false;
    adrKomunitas curr = LK.first;
    adrKomunitas prev = NULL;
    bool found = false;

    while (curr != NULL && !found) {
        if (curr->info.kode == kode) {
            found = true;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }

    if (found) {

        adrMahasiswa m = LM.first;
        while (m != NULL) {
            if (isRelated(m, curr)) {
                deleteRelasi(m, curr, root);
            }
            m = m->next;
        }

        if (prev == NULL) {
            LK.first = curr->next;
        } else {
            prev->next = curr->next;
        }
        delete curr;
        success = true;
    }
    return success;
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

static bool isKategoriProcessedBefore(ListKomunitas LK, adrKomunitas target, string kategori) {
    adrKomunitas p = LK.first;
    bool seen = false;
    while (p != NULL && p != target && !seen) {
        if (p->info.kategori == kategori) {
            seen = true;
        } else {
            p = p->next;
        }
    }
    return seen;
}

void showTopKomunitasPerKategori(ListKomunitas LK, ListMahasiswa LM) {
    if (isEmptyKomunitas(LK)) {
        cout << "  (Belum ada data komunitas)" << endl;
    } else {
        adrKomunitas k = LK.first;
        while (k != NULL) {
            string kat = k->info.kategori;
            if (!isKategoriProcessedBefore(LK, k, kat)) {
                int maxAnggota = -1;
                adrKomunitas q = k;
                while (q != NULL) {
                    if (q->info.kategori == kat) {
                        int jml = countAnggotaKomunitas(LM, q);
                        if (jml > maxAnggota) {
                            maxAnggota = jml;
                        }
                    }
                    q = q->next;
                }

                cout << "  Kategori [" << kat << "] (Maksimal " << maxAnggota << " anggota):" << endl;
                q = k;
                while (q != NULL) {
                    if (q->info.kategori == kat && countAnggotaKomunitas(LM, q) == maxAnggota) {
                        cout << "    - [" << q->info.kode << "] " << q->info.nama
                             << " (" << maxAnggota << " anggota)" << endl;
                    }
                    q = q->next;
                }
            }
            k = k->next;
        }
    }
}

void rekomendasiKomunitasSeprodi(ListKomunitas LK, ListMahasiswa LM, string nim) {
    adrMahasiswa target = findMahasiswa(LM, nim);
    if (target == NULL) {
        cout << "  Mahasiswa dengan NIM " << nim << " tidak ditemukan." << endl;
    } else if (isEmptyKomunitas(LK)) {
        cout << "  (Belum ada data komunitas)" << endl;
    } else {
        string prodiTarget = target->info.prodi;
        int maxSeprodi = 0;

        adrKomunitas k = LK.first;
        while (k != NULL) {
            if (!isRelated(target, k)) {
                int jmlSeprodi = 0;
                adrMahasiswa m = LM.first;
                while (m != NULL) {
                    if (m->info.prodi == prodiTarget && isRelated(m, k)) {
                        jmlSeprodi = jmlSeprodi + 1;
                    }
                    m = m->next;
                }
                if (jmlSeprodi > maxSeprodi) {
                    maxSeprodi = jmlSeprodi;
                }
            }
            k = k->next;
        }

        cout << "  Rekomendasi komunitas untuk " << target->info.nama
             << " (Prodi " << prodiTarget << "):" << endl;
        if (maxSeprodi == 0) {
            cout << "  - Belum ada rekomendasi komunitas dari mahasiswa seprodi yang belum diikuti." << endl;
        } else {
            k = LK.first;
            while (k != NULL) {
                if (!isRelated(target, k)) {
                    int jmlSeprodi = 0;
                    adrMahasiswa m = LM.first;
                    while (m != NULL) {
                        if (m->info.prodi == prodiTarget && isRelated(m, k)) {
                            jmlSeprodi = jmlSeprodi + 1;
                        }
                        m = m->next;
                    }
                    if (jmlSeprodi == maxSeprodi) {
                        cout << "  - [" << k->info.kode << "] " << k->info.nama
                             << " (" << k->info.kategori << ") | Diikuti oleh "
                             << jmlSeprodi << " mahasiswa seprodi" << endl;
                    }
                }
                k = k->next;
            }
        }
    }
}

void penentuanKetuaKomunitas(ListKomunitas LK, ListMahasiswa LM, string kode) {
    adrKomunitas k = findKomunitas(LK, kode);
    if (k == NULL) {
        cout << "  Komunitas dengan kode " << kode << " tidak ditemukan." << endl;
    } else {
        int maxPoin = -1;
        adrMahasiswa m = LM.first;
        while (m != NULL) {
            adrRelasi r = findRelasi(m, k);
            if (r != NULL && r->info.poinKeaktifan > maxPoin) {
                maxPoin = r->info.poinKeaktifan;
            }
            m = m->next;
        }

        cout << "  Penentuan Ketua Komunitas [" << k->info.kode << "] " << k->info.nama << ":" << endl;
        if (maxPoin == -1) {
            cout << "  - Komunitas ini belum memiliki anggota." << endl;
        } else {
            m = LM.first;
            while (m != NULL) {
                adrRelasi r = findRelasi(m, k);
                if (r != NULL && r->info.poinKeaktifan == maxPoin) {
                    cout << "  - Kandidat Terkuat: [" << m->info.nim << "] " << m->info.nama
                         << " (" << m->info.prodi << " " << m->info.angkatan << ")"
                         << " | Jabatan saat ini: " << r->info.jabatan
                         << " | Poin di komunitas: " << r->info.poinKeaktifan << endl;
                }
                m = m->next;
            }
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
