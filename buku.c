#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "book.h"
#include "input.h"

#define BOOK_FILE "books.dat"
#define MAX_BOOKS 1000

static Book books[MAX_BOOKS];
static int jumlah_buku = 0;
static int sudah_init = 0;


/* Membandingkan ISBN tanpa membedakan tanda hubung dan spasi. */
static int book_isbn_sama(const char *a, const char *b) {
    size_t i = 0, j = 0;

    if (a == NULL || b == NULL) return 0;

    for (;;) {
        while (a[i] == '-' || a[i] == ' ' || a[i] == '\t') i++;
        while (b[j] == '-' || b[j] == ' ' || b[j] == '\t') j++;

        if (a[i] == '\0' || b[j] == '\0')
            return a[i] == '\0' && b[j] == '\0';
        if (a[i] != b[j]) return 0;
        i++;
        j++;
    }
}

/* Mengecek apakah ISBN sudah digunakan oleh buku lain. */
static int book_isbn_sudah_ada(const char *isbn) {
    int i;
    if (isbn == NULL || isbn[0] == '\0') return 0;
    for (i = 0; i < jumlah_buku; i++) {
        if (book_isbn_sama(books[i].isbn, isbn)) return 1;
    }
    return 0;
}

/* Menyimpan seluruh data buku ke file biner. */
static int book_save(void) {
    FILE *fp = fopen(BOOK_FILE, "wb");
    if (fp == NULL) {
        printf("Gagal membuka file penyimpanan buku.\n");
        return 0;
    }

    if (fwrite(&jumlah_buku, sizeof(jumlah_buku), 1, fp) != 1 ||
        (jumlah_buku > 0 && fwrite(books, sizeof(Book), (size_t)jumlah_buku, fp) != (size_t)jumlah_buku)) {
        printf("Gagal menyimpan data buku.\n");
        fclose(fp);
        return 0;
    }

    fclose(fp);
    return 1;
}

/* Menghasilkan ID otomatis dengan format BK0001, BK0002, dan seterusnya. */
static void book_generate_id(char *id, size_t size) {
    int nomor = 1;
    char kandidat[16];

    do {
        snprintf(kandidat, sizeof(kandidat), "BK%04d", nomor++);
    } while (book_find_by_id(kandidat) != NULL && nomor <= MAX_BOOKS + 1);

    snprintf(id, size, "%s", kandidat);
}

static void book_tambah(void) {
    Book baru;

    if (jumlah_buku >= MAX_BOOKS) {
        printf("Kapasitas penyimpanan buku sudah penuh.\n");
        return;
    }

    memset(&baru, 0, sizeof(baru));
    book_generate_id(baru.id, sizeof(baru.id));

    printf("\n=== TAMBAH BUKU ===\n");
    printf("ID buku otomatis: %s\n", baru.id);
    read_str("ISBN       : ", baru.isbn, sizeof(baru.isbn));
    read_str("Judul      : ", baru.title, sizeof(baru.title));
    read_str("Penulis    : ", baru.author, sizeof(baru.author));
    read_str("Kategori   : ", baru.category, sizeof(baru.category));
    baru.year = read_int("Tahun terbit: ");
    baru.stock = read_int("Stok awal   : ");

    if (baru.isbn[0] == '\0' || baru.title[0] == '\0' ||
        baru.author[0] == '\0' || baru.category[0] == '\0' ||
        baru.year < 0 || baru.stock < 0) {
        printf("Data tidak valid. Buku tidak ditambahkan.\n");
        return;
    }

    if (book_isbn_sudah_ada(baru.isbn)) {
        printf("ISBN %s sudah terdaftar. Gunakan ISBN yang berbeda.\n", baru.isbn);
        return;
    }

    books[jumlah_buku++] = baru;
    if (book_save())
        printf("Buku berhasil ditambahkan dengan ID %s.\n", baru.id);
    else
        jumlah_buku--;
}

static void book_hapus(void) {
    char id[16];
    int i;

    printf("\n=== HAPUS BUKU ===\n");
    read_str("Masukkan ID buku: ", id, sizeof(id));

    for (i = 0; i < jumlah_buku; i++) {
        if (strcmp(books[i].id, id) == 0) {
            int konfirmasi;
            printf("Buku ditemukan: %s\n", books[i].title);
            konfirmasi = read_int("Ketik 1 untuk menghapus, 0 untuk batal: ");
            if (konfirmasi != 1) {
                printf("Penghapusan dibatalkan.\n");
                return;
            }

            Book cadangan = books[i];
            for (int j = i; j < jumlah_buku - 1; j++)
                books[j] = books[j + 1];
            jumlah_buku--;

            if (book_save())
                printf("Buku berhasil dihapus.\n");
            else {
                for (int j = jumlah_buku; j > i; j--)
                    books[j] = books[j - 1];
                books[i] = cadangan;
                jumlah_buku++;
            }
            return;
        }
    }

    printf("Buku dengan ID %s tidak ditemukan.\n", id);
}

static void book_ubah_stok_ui(void) {
    char id[16];
    int pilihan, jumlah, delta;

    printf("\n=== UBAH STOK BUKU ===\n");
    read_str("Masukkan ID buku: ", id, sizeof(id));

    if (book_find_by_id(id) == NULL) {
        printf("Buku tidak ditemukan.\n");
        return;
    }

    pilihan = read_int("1. Tambah stok\n2. Kurangi stok\nPilih: ");
    if (pilihan != 1 && pilihan != 2) {
        printf("Pilihan tidak valid.\n");
        return;
    }

    jumlah = read_int("Jumlah perubahan: ");
    if (jumlah <= 0) {
        printf("Jumlah harus lebih dari 0.\n");
        return;
    }

    delta = (pilihan == 1) ? jumlah : -jumlah;
    if (book_change_stock(id, delta))
        printf("Stok berhasil diperbarui. Stok sekarang: %d\n", book_find_by_id(id)->stock);
    else
        printf("Stok gagal diperbarui. Pastikan stok tidak menjadi negatif.\n");
}

void book_init(void) {
    FILE *fp;
    int banyak;

    if (sudah_init) return;
    sudah_init = 1;
    jumlah_buku = 0;

    fp = fopen(BOOK_FILE, "rb");
    if (fp == NULL) return; /* File belum ada: mulai dengan koleksi kosong. */

    if (fread(&banyak, sizeof(banyak), 1, fp) == 1 && banyak >= 0 && banyak <= MAX_BOOKS) {
        if (banyak == 0 || fread(books, sizeof(Book), (size_t)banyak, fp) == (size_t)banyak)
            jumlah_buku = banyak;
    }

    fclose(fp);
}

void book_manage_menu(void) {
    int pilihan;

    book_init();
    do {
        printf("\n========== KELOLA DATA BUKU ==========\n");
        printf("1. Tambah buku\n");
        printf("2. Hapus buku\n");
        printf("3. Lihat semua buku\n");
        printf("4. Ubah stok buku\n");
        printf("0. Kembali\n");
        pilihan = read_int("Pilih menu: ");

        switch (pilihan) {
            case 1: book_tambah(); break;
            case 2: book_hapus(); break;
            case 3: book_list_all(); break;
            case 4: book_ubah_stok_ui(); break;
            case 0: break;
            default: printf("Pilihan tidak valid.\n");
        }
    } while (pilihan != 0);
}

void book_list_all(void) {
    int i;

    book_init();
    printf("\n========================== DAFTAR BUKU ==========================\n");
    if (jumlah_buku == 0) {
        printf("Belum ada data buku.\n");
        return;
    }

    printf("%-8s %-18s %-30s %-20s %-15s %-6s %-6s\n",
           "ID", "ISBN", "JUDUL", "PENULIS", "KATEGORI", "TAHUN", "STOK");
    printf("-----------------------------------------------------------------"
           "----------------------------------------------\n");
    for (i = 0; i < jumlah_buku; i++) {
        printf("%-8s %-18s %-30.30s %-20.20s %-15.15s %-6d %-6d\n",
               books[i].id, books[i].isbn, books[i].title,
               books[i].author, books[i].category,
               books[i].year, books[i].stock);
    }
}

int book_count(void) {
    book_init();
    return jumlah_buku;
}

int book_total_stock(void) {
    int total = 0;
    int i;

    book_init();
    for (i = 0; i < jumlah_buku; i++)
        total += books[i].stock;
    return total;
}

Book *book_get(int index) {
    book_init();
    if (index < 0 || index >= jumlah_buku) return NULL;
    return &books[index];
}

Book *book_find_by_id(const char *id) {
    int i;

    if (id == NULL) return NULL;
    book_init();
    for (i = 0; i < jumlah_buku; i++) {
        if (strcmp(books[i].id, id) == 0)
            return &books[i];
    }
    return NULL;
}

int book_change_stock(const char *id, int delta) {
    Book *buku;
    int stok_lama;

    if (id == NULL) return 0;
    book_init();
    buku = book_find_by_id(id);
    if (buku == NULL) return 0;
    if (delta == 0) return 0;
    if ((long long)buku->stock + (long long)delta < 0 ||
        (long long)buku->stock + (long long)delta > INT_MAX) return 0;

    stok_lama = buku->stock;
    buku->stock += delta;
    if (!book_save()) {
        buku->stock = stok_lama;
        return 0;
    }
    return 1;
}
