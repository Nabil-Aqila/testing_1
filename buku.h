#ifndef BUKU_H
#define BUKU_H

#define MAKS_BUKU 1000
#define FILE_BUKU "data_buku.txt"

typedef struct {
    char id[10];
    char isbn[20];
    char judul[100];
    char penulis[60];
    char kategori[30];
    int  tahun;
    int  stok;
} Buku;

/* ---------- Penyimpanan data ---------- */
int muatBuku(Buku daftar[]);                 /* return jumlah buku yang terbaca */
int simpanBuku(Buku daftar[], int jumlah);   /* return 1 jika berhasil          */

/* ---------- Pencarian & validasi ---------- */
int cariIndexById(Buku daftar[], int jumlah, const char *id);   /* -1 jika tidak ada */
int idSudahAda(Buku daftar[], int jumlah, const char *id);
int isbnSudahAda(Buku daftar[], int jumlah, const char *isbn, int abaikanIndex);
int isbnValid(const char *isbn);

/* ---------- Fitur utama ---------- */
void tambahBuku(void);
void editBuku(void);
void hapusBuku(void);
void tampilkanSemuaBuku(void);
void tampilkanDaftarBuku(Buku daftar[], int jumlah);   /* tabel untuk daftar apa pun */
void kelolaStok(void);

int tambahStokBuku(const char *id, int jumlah);    /* 1 berhasil, 0 gagal */
int kurangiStokBuku(const char *id, int jumlah);   /* 0 jika stok kurang  */

void menuKelolaBuku(void);

#endif