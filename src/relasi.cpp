#include "relasi.h"
#include "mahasiswa.h"
#include "bst.h"

adrRelasi allocateRelasi(adrKomunitas K, InfoRelasi info) {
    adrRelasi R = new ElmRelasi;
    R->info = info;
    R->komunitas = K;
    R->next = NULL;
    return R;
}

adrRelasi findRelasi(adrMahasiswa mhs, adrKomunitas K) {
    adrRelasi r = NULL;
    if (mhs != NULL && K != NULL) {
        adrRelasi curr = mhs->firstRelasi;
        bool found = false;
        while (curr != NULL && !found) {
            if (curr->komunitas == K) {
                found = true;
                r = curr;
            } else {
                curr = curr->next;
            }
        }
    }
    return r;
}

bool isRelated(adrMahasiswa mhs, adrKomunitas K) {
    return (findRelasi(mhs, K) != NULL);
}

int countKomunitasByMhs(adrMahasiswa mhs) {
    int count = 0;
    if (mhs != NULL) {
        adrRelasi curr = mhs->firstRelasi;
        while (curr != NULL) {
            count = count + 1;
            curr = curr->next;
        }
    }
    return count;
}

int joinKomunitas(adrMahasiswa mhs, adrKomunitas K, adrBST &root, InfoRelasi info) {
    int status = 1;
    if (mhs != NULL && K != NULL) {
        if (isRelated(mhs, K)) {
            status = 2;
        } else if (countKomunitasByMhs(mhs) >= 3) {
            status = 3;
        } else {
            int poinLama = hitungTotalPoinMahasiswa(mhs);
            adrRelasi R = allocateRelasi(K, info);

            if (mhs->firstRelasi == NULL) {
                mhs->firstRelasi = R;
            } else {
                adrRelasi curr = mhs->firstRelasi;
                while (curr->next != NULL) {
                    curr = curr->next;
                }
                curr->next = R;
            }

            int poinBaru = hitungTotalPoinMahasiswa(mhs);
            updateBST(root, poinLama, poinBaru, mhs);
            status = 0;
        }
    }
    return status;
}

bool deleteRelasi(adrMahasiswa mhs, adrKomunitas K, adrBST &root) {
    bool success = false;
    if (mhs != NULL && K != NULL) {
        adrRelasi curr = mhs->firstRelasi;
        adrRelasi prev = NULL;
        bool found = false;

        while (curr != NULL && !found) {
            if (curr->komunitas == K) {
                found = true;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }

        if (found) {
            int poinLama = hitungTotalPoinMahasiswa(mhs);
            if (prev == NULL) {
                mhs->firstRelasi = curr->next;
            } else {
                prev->next = curr->next;
            }
            delete curr;

            int poinBaru = hitungTotalPoinMahasiswa(mhs);
            updateBST(root, poinLama, poinBaru, mhs);
            success = true;
        }
    }
    return success;
}

bool tambahPoinKeaktifan(adrMahasiswa mhs, adrKomunitas K, adrBST &root, int tambahanPoin) {
    bool success = false;
    if (mhs != NULL && K != NULL && tambahanPoin > 0) {
        adrRelasi r = findRelasi(mhs, K);
        if (r != NULL) {
            int poinLama = hitungTotalPoinMahasiswa(mhs);
            r->info.poinKeaktifan = r->info.poinKeaktifan + tambahanPoin;
            int poinBaru = hitungTotalPoinMahasiswa(mhs);
            updateBST(root, poinLama, poinBaru, mhs);
            success = true;
        }
    }
    return success;
}
