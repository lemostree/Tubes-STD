#ifndef TYPES_H_INCLUDED
#define TYPES_H_INCLUDED

#include <string>

using namespace std;

typedef struct ElmMahasiswa *adrMahasiswa;
typedef struct ElmKomunitas *adrKomunitas;
typedef struct ElmRelasi *adrRelasi;
typedef struct NodeBST *adrBST;

struct Mahasiswa {
    string nim;
    string nama;
    string prodi;
    int angkatan;
};

struct Komunitas {
    string kode;
    string nama;
    string kategori;
};

struct InfoRelasi {
    string jabatan;
    int poinKeaktifan;
};

struct ElmRelasi {
    InfoRelasi info;
    adrKomunitas komunitas;
    adrRelasi next;
};

struct ElmMahasiswa {
    Mahasiswa info;
    adrRelasi firstRelasi;
    adrMahasiswa next;
};

struct ListMahasiswa {
    adrMahasiswa first;
};

struct ElmKomunitas {
    Komunitas info;
    adrKomunitas next;
};

struct ListKomunitas {
    adrKomunitas first;
};

struct NodeBST {
    int totalPoin;
    adrMahasiswa mhs;
    adrBST left;
    adrBST right;
};

#endif
