Topik 9 — Keanggotaan Komunitas Kampus (MLL-01)
Deskripsi. Mahasiswa dapat bergabung dengan banyak komunitas/UKM, dan satu
komunitas memiliki banyak anggota.
Struktur data. Parent: Mahasiswa (NIM, nama, prodi, angkatan). Child: Komunitas (kode,
nama, kategori). Relasi: list relasi di dalam parent (menyimpan jabatan dan poin keaktifan).
BST: Peringkat mahasiswa dengan key total poin keaktifan.
Fungsionalitas khusus.
1. Menambah poin keaktifan mahasiswa di komunitas tertentu dan memperbarui BST.
2. Menampilkan 5 mahasiswa paling aktif.
3. Menampilkan komunitas dengan anggota terbanyak per kategori.
4. Membatasi satu mahasiswa maksimal bergabung dengan 3 komunitas.

Fungsionalitas saran (opsional).
-Rekomendasi komunitas yang banyak diikuti mahasiswa seprodi.
-Penentuan ketua komunitas dari anggota dengan poin tertinggi.
-Rekap keaktifan per angkatan.
