#include <iostream>
#include <iomanip>
#include <string>
#include "types.h"
#include "mahasiswa.h"
#include "komunitas.h"
#include "relasi.h"
#include "bst.h"

using namespace std;

void initDummyData(ListMahasiswa &LM, ListKomunitas &LK, adrBST &root) {
    Mahasiswa m1 = {"103012400001", "Alya Putri", "Informatika", 2024};
    Mahasiswa m2 = {"103012400002", "Bima Pratama", "Informatika", 2024};
    Mahasiswa m3 = {"103012300015", "Citra Lestari", "Sistem Informasi", 2023};
    Mahasiswa m4 = {"103012300020", "Dimas Nugroho", "Informatika", 2023};

    insertFirstMahasiswa(LM, root, m1);
    insertFirstMahasiswa(LM, root, m2);
    insertFirstMahasiswa(LM, root, m3);
    insertFirstMahasiswa(LM, root, m4);

    Komunitas k1 = {"UKM-01", "Telkom Coding Club", "Teknologi"};
    Komunitas k2 = {"UKM-02", "Cyber Security Lab", "Teknologi"};
    Komunitas k3 = {"UKM-03", "UKM Basket", "Olahraga"};
    Komunitas k4 = {"UKM-04", "Paduan Suara Kampus", "Seni"};

    insertLastKomunitas(LK, k1);
    insertLastKomunitas(LK, k2);
    insertLastKomunitas(LK, k3);
    insertLastKomunitas(LK, k4);

    InfoRelasi r1 = {"Ketua", 85};
    InfoRelasi r2 = {"Anggota", 45};
    InfoRelasi r3 = {"Sekretaris", 60};
    InfoRelasi r4 = {"Bendahara", 70};
    InfoRelasi r5 = {"Anggota", 50};
    InfoRelasi r6 = {"Koordinator", 90};

    joinKomunitas(findMahasiswa(LM, "103012400001"), findKomunitas(LK, "UKM-01"), root, r1);
    joinKomunitas(findMahasiswa(LM, "103012400001"), findKomunitas(LK, "UKM-02"), root, r2);
    joinKomunitas(findMahasiswa(LM, "103012400002"), findKomunitas(LK, "UKM-01"), root, r3);
    joinKomunitas(findMahasiswa(LM, "103012400002"), findKomunitas(LK, "UKM-03"), root, r5);
    joinKomunitas(findMahasiswa(LM, "103012300015"), findKomunitas(LK, "UKM-04"), root, r6);
    joinKomunitas(findMahasiswa(LM, "103012300020"), findKomunitas(LK, "UKM-01"), root, r4);
}

void tampilkanMenu() {
    cout << "\n================================================================" << endl;
    cout << "   SISTEM KEANGGOTAAN KOMUNITAS KAMPUS (MLL-01 & BST) - TOPIK 9 " << endl;
    cout << "==================================================================" << endl;
    cout << "  [MANAJEMEN MLL-01 DASAR]" << endl;
    cout << "   1. Tambah Mahasiswa (Parent - Insert First)" << endl;
    cout << "   2. Tambah Komunitas (Child - Insert Last)" << endl;
    cout << "   3. Tambah Relasi Keanggotaan (Maks. 3 Komunitas/Mahasiswa)" << endl;
    cout << "   4. Hapus Relasi Tertentu (+ Sinkron BST)" << endl;
    cout << "   5. Cari Mahasiswa / Komunitas & Cek Relasi" << endl;
    cout << "   6. Tampilkan Semua Mahasiswa beserta Komunitasnya" << endl;
    cout << "   7. Tampilkan Semua Komunitas beserta Anggotanya" << endl;
    cout << "  [OPERASI BST DASAR]" << endl;
    cout << "   8. Traversal BST (In-Order) & Info Dasar Pohon" << endl;
    cout << "   9. Cari Mahasiswa di BST berdasarkan Total Poin" << endl;
    cout << "   0. Keluar" << endl;
    cout << "================================================================" << endl;
    cout << "Pilih menu (0-9): ";
}

int main() {
    ListMahasiswa LM;
    ListKomunitas LK;
    adrBST root;

    createListMahasiswa(LM);
    createListKomunitas(LK);
    createBST(root);

    initDummyData(LM, LK, root);

    int pilihan = -1;
    while (pilihan != 0) {
        tampilkanMenu();
        if (!(cin >> pilihan)) {
            cin.clear();
            string dummy;
            getline(cin, dummy);
            pilihan = -1;
            cout << "  Input tidak valid. Masukkan angka 0-9." << endl;
        } else {
            cin.ignore();
            cout << endl;

            if (pilihan == 1) {
                Mahasiswa m;
                cout << "  NIM      : ";
                getline(cin, m.nim);
                cout << "  Nama     : ";
                getline(cin, m.nama);
                cout << "  Prodi    : ";
                getline(cin, m.prodi);
                cout << "  Angkatan : ";
                cin >> m.angkatan;
                if (insertFirstMahasiswa(LM, root, m)) {
                    cout << "  [OK] Mahasiswa berhasil ditambahkan dan terdaftar di BST (0 poin)." << endl;
                } else {
                    cout << "  [GAGAL] NIM sudah terdaftar." << endl;
                }
            } else if (pilihan == 2) {
                Komunitas k;
                cout << "  Kode Komunitas : ";
                getline(cin, k.kode);
                cout << "  Nama Komunitas : ";
                getline(cin, k.nama);
                cout << "  Kategori       : ";
                getline(cin, k.kategori);
                if (insertLastKomunitas(LK, k)) {
                    cout << "  [OK] Komunitas berhasil ditambahkan." << endl;
                } else {
                    cout << "  [GAGAL] Kode komunitas sudah terdaftar." << endl;
                }
            } else if (pilihan == 3) {
                string nim, kode;
                InfoRelasi info;
                cout << "  NIM Mahasiswa  : ";
                getline(cin, nim);
                cout << "  Kode Komunitas : ";
                getline(cin, kode);
                cout << "  Jabatan        : ";
                getline(cin, info.jabatan);
                cout << "  Poin Awal      : ";
                cin >> info.poinKeaktifan;
                if (info.poinKeaktifan < 0) {
                    info.poinKeaktifan = 0;
                }

                adrMahasiswa m = findMahasiswa(LM, nim);
                adrKomunitas k = findKomunitas(LK, kode);
                int status = joinKomunitas(m, k, root, info);
                if (status == 0) {
                    cout << "  [OK] Relasi keanggotaan berhasil ditambahkan dan BST diperbarui." << endl;
                } else if (status == 1) {
                    cout << "  [GAGAL] Mahasiswa atau komunitas tidak ditemukan." << endl;
                } else if (status == 2) {
                    cout << "  [GAGAL] Mahasiswa sudah tergabung di komunitas tersebut." << endl;
                } else if (status == 3) {
                    cout << "  [DITOLAK] Mahasiswa sudah mencapai batas maksimal 3 komunitas." << endl;
                }
            } else if (pilihan == 4) {
                string nim, kode;
                cout << "  NIM Mahasiswa  : ";
                getline(cin, nim);
                cout << "  Kode Komunitas : ";
                getline(cin, kode);
                if (deleteRelasi(findMahasiswa(LM, nim), findKomunitas(LK, kode), root)) {
                    cout << "  [OK] Relasi berhasil dihapus dan BST diperbarui." << endl;
                } else {
                    cout << "  [GAGAL] Relasi tidak ditemukan." << endl;
                }
            } else if (pilihan == 5) {
                string nim, kode;
                cout << "  Masukkan NIM Mahasiswa  : ";
                getline(cin, nim);
                cout << "  Masukkan Kode Komunitas : ";
                getline(cin, kode);
                adrMahasiswa m = findMahasiswa(LM, nim);
                adrKomunitas k = findKomunitas(LK, kode);

                if (m != NULL) {
                    cout << "  Mahasiswa ditemukan: " << m->info.nama << " (" << m->info.prodi << ")" << endl;
                } else {
                    cout << "  Mahasiswa tidak ditemukan." << endl;
                }
                if (k != NULL) {
                    cout << "  Komunitas ditemukan: " << k->info.nama << " (" << k->info.kategori << ")" << endl;
                } else {
                    cout << "  Komunitas tidak ditemukan." << endl;
                }
                if (m != NULL && k != NULL) {
                    adrRelasi r = findRelasi(m, k);
                    if (r != NULL) {
                        cout << "  Status Relasi: BERELASI (Jabatan: " << r->info.jabatan
                             << ", Poin: " << r->info.poinKeaktifan << ")" << endl;
                    } else {
                        cout << "  Status Relasi: TIDAK BERELASI." << endl;
                    }
                }
            } else if (pilihan == 6) {
                cout << "--- DAFTAR MAHASISWA & KOMUNITAS YANG DIIKUTI ---" << endl;
                showAllMahasiswaWithKomunitas(LM);
            } else if (pilihan == 7) {
                cout << "--- DAFTAR KOMUNITAS & ANGGOTANYA ---" << endl;
                showAllKomunitasWithAnggota(LK, LM);
            } else if (pilihan == 8) {
                cout << "--- TRAVERSAL BST (IN-ORDER) & INFO DASAR ---" << endl;
                if (root == NULL) {
                    cout << "  (BST kosong)" << endl;
                } else {
                    adrBST minNode = findMinBST(root);
                    adrBST maxNode = findMaxBST(root);
                    cout << "  Jumlah Node : " << countNodesBST(root) << endl;
                    cout << "  Poin Min    : " << minNode->totalPoin
                         << " (" << minNode->mhs->info.nama << ")" << endl;
                    cout << "  Poin Max    : " << maxNode->totalPoin
                         << " (" << maxNode->mhs->info.nama << ")" << endl;

                    cout << "\n  [In-Order (Poin Terendah -> Tertinggi)]" << endl;
                    printInOrder(root);
                }
            } else if (pilihan == 9) {
                int cariPoin = 0;
                cout << "  Masukkan Total Poin yang dicari: ";
                cin >> cariPoin;
                bool found = false;
                searchBSTByPoin(root, cariPoin, found);
                if (!found) {
                    cout << "  Tidak ada mahasiswa dengan total poin " << cariPoin << "." << endl;
                }
            } else if (pilihan == 0) {
                cout << "  Terima kasih! Membersihkan memori dan keluar..." << endl;
            } else {
                cout << "  Pilihan tidak valid. Silakan pilih 0-9." << endl;
            }
        }
    }

    deleteAllBST(root);
    deleteAllMahasiswa(LM);
    deleteAllKomunitas(LK);

    return 0;
}
