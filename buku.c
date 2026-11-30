#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "buku.h"

/* ======================================================================
 * FUNGSI BANTU INPUT
 * ====================================================================== */

static int bacaBaris(const char *pesan, char *buf, int ukuran)
{
    int i, awal, akhir;

    printf("%s", pesan);
    if (fgets(buf, ukuran, stdin) == NULL) {
        return 0;
    }
    
    if (strchr(buf, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
    buf[strcspn(buf, "\n")] = '\0';

    awal = 0;
    while (buf[awal] == ' ' || buf[awal] == '\t') awal++;
    if (awal > 0) memmove(buf, buf + awal, strlen(buf + awal) + 1);

    akhir = (int)strlen(buf) - 1;
    while (akhir >= 0 && (buf[akhir] == ' ' || buf[akhir] == '\t')) {
        buf[akhir] = '\0';
        akhir--;
    }

    for (i = 0; buf[i] != '\0'; i++) {
        if (buf[i] == '|') buf[i] = '-';
    }
    return 1;
}

static void bacaTeks(const char *pesan, char *buf, int ukuran)
{
    while (1) {
        if (!bacaBaris(pesan, buf, ukuran)) {
            printf("\n[!] Input berakhir. Program ditutup.\n");
            exit(0);
        }
        if (buf[0] != '\0') return;
        printf("[!] Input tidak boleh kosong.\n");
    }
}

static int bacaAngka(const char *pesan, int minimum)
{
    char tmp[30], *akhir;
    long nilai;

    while (1) {
        bacaTeks(pesan, tmp, sizeof(tmp));
        nilai = strtol(tmp, &akhir, 10);
        if (*akhir == '\0' && nilai >= minimum && nilai <= 1000000) {
            return (int)nilai;
        }
        printf("[!] Masukkan angka bulat >= %d.\n", minimum);
    }
}

static int samaTanpaCase(const char *a, const char *b)
{
    while (*a && *b) {
        if (toupper((unsigned char)*a) != toupper((unsigned char)*b)) return 0;
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

static void keHurufBesar(char *s)
{
    for (; *s; s++) *s = (char)toupper((unsigned char)*s);
}

/* ======================================================================
 * PENYIMPANAN DATA
 * ====================================================================== */

int muatBuku(Buku daftar[])
{
    FILE *f = fopen(FILE_BUKU, "r");
    char baris[400];
    int jumlah = 0;

    if (f == NULL) {
        return 0;   /* file belum ada = belum ada buku */
    }

    while (jumlah < MAKS_BUKU && fgets(baris, sizeof(baris), f) != NULL) {
        Buku b;
        int terbaca = sscanf(baris,
            "%9[^|]|%19[^|]|%99[^|]|%59[^|]|%29[^|]|%d|%d",
            b.id, b.isbn, b.judul, b.penulis, b.kategori, &b.tahun, &b.stok);
        if (terbaca == 7) {
            daftar[jumlah++] = b;
        }
    }
    fclose(f);
    return jumlah;
}

int simpanBuku(Buku daftar[], int jumlah)
{
    int i;
    FILE *f = fopen(FILE_BUKU, "w");

    if (f == NULL) {
        printf("[!] Gagal menyimpan data buku.\n");
        return 0;
    }
    for (i = 0; i < jumlah; i++) {
        fprintf(f, "%s|%s|%s|%s|%s|%d|%d\n",
                daftar[i].id, daftar[i].isbn, daftar[i].judul,
                daftar[i].penulis, daftar[i].kategori,
                daftar[i].tahun, daftar[i].stok);
    }
    fclose(f);
    return 1;
}

/* ======================================================================
 * PENCARIAN & VALIDASI
 * ====================================================================== */

int cariIndexById(Buku daftar[], int jumlah, const char *id)
{
    int i;
    for (i = 0; i < jumlah; i++) {
        if (samaTanpaCase(daftar[i].id, id)) return i;
    }
    return -1;
}

int idSudahAda(Buku daftar[], int jumlah, const char *id)
{
    return cariIndexById(daftar, jumlah, id) != -1;
}

int isbnSudahAda(Buku daftar[], int jumlah, const char *isbn, int abaikanIndex)
{
    int i;
    for (i = 0; i < jumlah; i++) {
        if (i != abaikanIndex && strcmp(daftar[i].isbn, isbn) == 0) return 1;
    }
    return 0;
}

static void bersihkanIsbn(char *isbn)
{
    int baca, tulis = 0;
    for (baca = 0; isbn[baca] != '\0'; baca++) {
        if (isbn[baca] != '-' && isbn[baca] != ' ') {
            isbn[tulis++] = isbn[baca];
        }
    }
    isbn[tulis] = '\0';
}

int isbnValid(const char *isbn)
{
    int i, panjang = (int)strlen(isbn);
    if (panjang != 10 && panjang != 13) return 0;
    for (i = 0; i < panjang; i++) {
        if (!isdigit((unsigned char)isbn[i])) return 0;
    }
    return 1;
}

/* ======================================================================
 * FITUR UTAMA
 * ====================================================================== */

void tambahBuku(void)
{
    static Buku daftar[MAKS_BUKU];
    int jumlah = muatBuku(daftar);
    Buku baru;

    printf("\n=== TAMBAH BUKU BARU ===\n");

    if (jumlah >= MAKS_BUKU) {
        printf("[!] Kapasitas koleksi penuh (%d buku).\n", MAKS_BUKU);
        return;
    }

    while (1) {
        bacaTeks("ID Buku        : ", baru.id, sizeof(baru.id));
        keHurufBesar(baru.id);
        if (idSudahAda(daftar, jumlah, baru.id)) {
            printf("[!] ID sudah dipakai. Gunakan ID lain.\n");
        } else {
            break;
        }
    }

    while (1) {
        bacaTeks("ISBN (10/13 digit): ", baru.isbn, sizeof(baru.isbn));
        bersihkanIsbn(baru.isbn);
        if (!isbnValid(baru.isbn)) {
            printf("[!] ISBN harus 10 atau 13 digit angka.\n");
        } else if (isbnSudahAda(daftar, jumlah, baru.isbn, -1)) {
            printf("[!] ISBN sudah terdaftar pada buku lain.\n");
        } else {
            break;
        }
    }

    bacaTeks("Judul          : ", baru.judul, sizeof(baru.judul));
    bacaTeks("Penulis        : ", baru.penulis, sizeof(baru.penulis));
    bacaTeks("Kategori       : ", baru.kategori, sizeof(baru.kategori));
    baru.tahun = bacaAngka("Tahun Terbit   : ", 1000);
    baru.stok  = bacaAngka("Stok           : ", 0);

    daftar[jumlah++] = baru;
    if (simpanBuku(daftar, jumlah)) {
        printf("[OK] Buku '%s' berhasil ditambahkan.\n", baru.judul);
    }
}

void editBuku(void)
{
    static Buku daftar[MAKS_BUKU];
    int jumlah = muatBuku(daftar);
    char id[10], masukan[100], pesan[160];
    int idx;

    printf("\n=== EDIT BUKU ===\n");
    bacaTeks("Masukkan ID buku yang diedit: ", id, sizeof(id));
    idx = cariIndexById(daftar, jumlah, id);

    if (idx == -1) {
        printf("[!] Buku tidak ditemukan.\n");
        return;
    }

    printf("(Kosongkan input jika tidak ingin mengubah)\n");

    while (1) {
        sprintf(pesan, "ISBN [%s]: ", daftar[idx].isbn);
        bacaBaris(pesan, masukan, sizeof(masukan));
        if (masukan[0] == '\0') break;
        bersihkanIsbn(masukan);
        if (!isbnValid(masukan)) {
            printf("[!] ISBN harus 10 atau 13 digit angka.\n");
        } else if (isbnSudahAda(daftar, jumlah, masukan, idx)) {
            printf("[!] ISBN sudah terdaftar pada buku lain.\n");
        } else {
            strcpy(daftar[idx].isbn, masukan);
            break;
        }
    }

    sprintf(pesan, "Judul [%s]: ", daftar[idx].judul);
    bacaBaris(pesan, masukan, sizeof(masukan));
    if (masukan[0] != '\0') {
        strncpy(daftar[idx].judul, masukan, sizeof(daftar[idx].judul) - 1);
        daftar[idx].judul[sizeof(daftar[idx].judul) - 1] = '\0';
    }

    sprintf(pesan, "Penulis [%s]: ", daftar[idx].penulis);
    bacaBaris(pesan, masukan, sizeof(masukan));
    if (masukan[0] != '\0') {
        strncpy(daftar[idx].penulis, masukan, sizeof(daftar[idx].penulis) - 1);
        daftar[idx].penulis[sizeof(daftar[idx].penulis) - 1] = '\0';
    }

    sprintf(pesan, "Kategori [%s]: ", daftar[idx].kategori);
    bacaBaris(pesan, masukan, sizeof(masukan));
    if (masukan[0] != '\0') {
        strncpy(daftar[idx].kategori, masukan, sizeof(daftar[idx].kategori) - 1);
        daftar[idx].kategori[sizeof(daftar[idx].kategori) - 1] = '\0';
    }

    while (1) {
        char *akhir;
        long nilai;
        sprintf(pesan, "Tahun [%d]: ", daftar[idx].tahun);
        bacaBaris(pesan, masukan, sizeof(masukan));
        if (masukan[0] == '\0') break;
        nilai = strtol(masukan, &akhir, 10);
        if (*akhir == '\0' && nilai >= 1000 && nilai <= 9999) {
            daftar[idx].tahun = (int)nilai;
            break;
        }
        printf("[!] Tahun tidak valid.\n");
    }

    if (simpanBuku(daftar, jumlah)) {
        printf("[OK] Data buku berhasil diperbarui.\n");
    }
}

void hapusBuku(void)
{
    static Buku daftar[MAKS_BUKU];
    int jumlah = muatBuku(daftar);
    char id[10], jawab[10];
    int idx, i;

    printf("\n=== HAPUS BUKU ===\n");
    bacaTeks("Masukkan ID buku yang dihapus: ", id, sizeof(id));
    idx = cariIndexById(daftar, jumlah, id);

    if (idx == -1) {
        printf("[!] Buku tidak ditemukan.\n");
        return;
    }

    printf("Yakin hapus '%s'? (y/n): ", daftar[idx].judul);
    if (fgets(jawab, sizeof(jawab), stdin) != NULL &&
        (jawab[0] == 'y' || jawab[0] == 'Y')) {
        /* geser semua data setelah idx ke kiri */
        for (i = idx; i < jumlah - 1; i++) {
            daftar[i] = daftar[i + 1];
        }
        jumlah--;
        if (simpanBuku(daftar, jumlah)) {
            printf("[OK] Buku berhasil dihapus.\n");
        }
    } else {
        printf("Penghapusan dibatalkan.\n");
    }
}

void tampilkanDaftarBuku(Buku daftar[], int jumlah)
{
    int i;

    if (jumlah == 0) {
        printf("Tidak ada buku untuk ditampilkan.\n");
        return;
    }

    printf("--------------------------------------------------------------------------------------\n");
    printf("%-7s %-14s %-26s %-16s %-11s %-6s %-4s\n",
           "ID", "ISBN", "Judul", "Penulis", "Kategori", "Tahun", "Stok");
    printf("--------------------------------------------------------------------------------------\n");
    for (i = 0; i < jumlah; i++) {
        printf("%-7s %-14s %-26.25s %-16.15s %-11.10s %-6d %-4d\n",
               daftar[i].id, daftar[i].isbn, daftar[i].judul,
               daftar[i].penulis, daftar[i].kategori,
               daftar[i].tahun, daftar[i].stok);
    }
    printf("--------------------------------------------------------------------------------------\n");
    printf("Total judul buku: %d\n", jumlah);
}

void tampilkanSemuaBuku(void)
{
    static Buku daftar[MAKS_BUKU];
    int jumlah = muatBuku(daftar);

    printf("\n=== DAFTAR KOLEKSI BUKU ===\n");
    if (jumlah == 0) {
        printf("Belum ada buku dalam koleksi.\n");
        return;
    }
    tampilkanDaftarBuku(daftar, jumlah);
}

/* ======================================================================
 * PENGELOLAAN STOK
 * ====================================================================== */

 int tambahStokBuku(const char *id, int jumlahTambah)
{
    static Buku daftar[MAKS_BUKU];
    int jumlah = muatBuku(daftar);
    int idx = cariIndexById(daftar, jumlah, id);

    if (idx == -1 || jumlahTambah <= 0) return 0;
    daftar[idx].stok += jumlahTambah;
    return simpanBuku(daftar, jumlah);
}

int kurangiStokBuku(const char *id, int jumlahKurang)
{
    static Buku daftar[MAKS_BUKU];
    int jumlah = muatBuku(daftar);
    int idx = cariIndexById(daftar, jumlah, id);

    if (idx == -1 || jumlahKurang <= 0 || daftar[idx].stok < jumlahKurang) return 0;
    daftar[idx].stok -= jumlahKurang;
    return simpanBuku(daftar, jumlah);
}

void kelolaStok(void)
{
    static Buku daftar[MAKS_BUKU];
    int jumlah = muatBuku(daftar);
    char id[10], pilihan[10];
    int idx, nilai;

    printf("\n=== KELOLA STOK BUKU ===\n");
    bacaTeks("Masukkan ID buku: ", id, sizeof(id));
    idx = cariIndexById(daftar, jumlah, id);

    if (idx == -1) {
        printf("[!] Buku tidak ditemukan.\n");
        return;
    }

    printf("Buku : %s\n", daftar[idx].judul);
    printf("Stok saat ini: %d\n", daftar[idx].stok);
    printf("1. Tambah stok\n");
    printf("2. Kurangi stok\n");
    printf("3. Set stok langsung\n");
    bacaTeks("Pilih (1/2/3): ", pilihan, sizeof(pilihan));

    if (strcmp(pilihan, "1") == 0) {
        nilai = bacaAngka("Jumlah ditambah: ", 1);
        daftar[idx].stok += nilai;
        printf("[OK] Stok berhasil ditambah. Stok sekarang: %d\n", daftar[idx].stok);
    } else if (strcmp(pilihan, "2") == 0) {
        nilai = bacaAngka("Jumlah dikurangi: ", 1);
        if (nilai > daftar[idx].stok) {
            printf("[!] Stok tidak cukup.\n");
            return;
        }
        daftar[idx].stok -= nilai;
        printf("[OK] Stok berhasil dikurangi. Stok sekarang: %d\n", daftar[idx].stok);
    } else if (strcmp(pilihan, "3") == 0) {
        daftar[idx].stok = bacaAngka("Stok baru: ", 0);
        printf("[OK] Stok berhasil diubah.\n");
    } else {
        printf("[!] Pilihan tidak valid.\n");
        return;
    }
    simpanBuku(daftar, jumlah);
}

/* ======================================================================
 * MENU MODUL
 * ====================================================================== */

void menuKelolaBuku(void)
{
    char pilihan[10];

    while (1) {
        printf("\n===== MANAJEMEN BUKU =====\n");
        printf("1. Tambah Buku\n");
        printf("2. Edit Buku\n");
        printf("3. Hapus Buku\n");
        printf("4. Tampilkan Semua Buku\n");
        printf("5. Kelola Stok\n");
        printf("0. Kembali\n");
        bacaTeks("Pilih menu: ", pilihan, sizeof(pilihan));

        if      (strcmp(pilihan, "1") == 0) tambahBuku();
        else if (strcmp(pilihan, "2") == 0) editBuku();
        else if (strcmp(pilihan, "3") == 0) hapusBuku();
        else if (strcmp(pilihan, "4") == 0) tampilkanSemuaBuku();
        else if (strcmp(pilihan, "5") == 0) kelolaStok();
        else if (strcmp(pilihan, "0") == 0) break;
        else printf("[!] Pilihan tidak valid.\n");
    }
}