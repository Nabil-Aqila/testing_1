/* ANGGOTA 4 - peminjaman dan pengembalian buku */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "transaction.h"
#include "book.h"
#include "input.h"

#define FILE_TRX   "transactions.txt"
#define DURASI_HARI 7
#define HARI_DETIK  86400

static Transaction *trx = NULL;
static int n = 0, cap = 0;

/* ---------- fungsi bantu ---------- */

static void simpan_file(void) {
    FILE *f = fopen(FILE_TRX, "w");
    if (!f) { printf("Peringatan: gagal menyimpan %s\n", FILE_TRX); return; }
    for (int i = 0; i < n; i++)
        fprintf(f, "%d|%s|%s|%lld|%lld|%d\n", trx[i].id, trx[i].user, trx[i].book_id,
                (long long)trx[i].borrow, (long long)trx[i].due, trx[i].returned);
    fclose(f);
}

static int tambah(Transaction t) {          /* tambah ke memori, 1 = berhasil */
    if (n == cap) {
        Transaction *p = realloc(trx, (size_t)(cap ? cap * 2 : 16) * sizeof(Transaction));
        if (!p) return 0;
        trx = p;
        cap = cap ? cap * 2 : 16;
    }
    trx[n++] = t;
    return 1;
}

static void tanggal(time_t t, char *out) {  /* out minimal 16 byte */
    strftime(out, 16, "%d-%m-%Y", localtime(&t));
}

static const char *judul(const char *id) {
    Book *b = book_find_by_id(id);
    return b ? b->title : "(buku dihapus)";
}

static void cetak(const Transaction *t, int tampil_user) {
    char p[16], d[16];
    tanggal(t->borrow, p);
    tanggal(t->due, d);
    printf("%-4d ", t->id);
    if (tampil_user) printf("%-12s ", t->user);
    printf("%-8s %-30.30s %-11s %-11s %s\n", t->book_id, judul(t->book_id), p, d,
           t->returned ? "Dikembalikan" : (time(NULL) > t->due ? "TERLAMBAT" : "Dipinjam"));
}

static void header(int tampil_user) {
    printf("%-4s ", "ID");
    if (tampil_user) printf("%-12s ", "Peminjam");
    printf("%-8s %-30s %-11s %-11s %s\n", "ID Buku", "Judul", "Pinjam", "Tenggat", "Status");
}

/* ---------- fungsi di transaction.h ---------- */

void transaction_init(void) {
    char baris[256];
    FILE *f;

    free(trx);
    trx = NULL;
    n = cap = 0;
    if (!(f = fopen(FILE_TRX, "r"))) return;

    while (fgets(baris, sizeof(baris), f)) {
        Transaction t = {0};
        long long b, d;
        if (sscanf(baris, "%d|%31[^|]|%15[^|]|%lld|%lld|%d",
                   &t.id, t.user, t.book_id, &b, &d, &t.returned) != 6) continue;
        t.borrow = (time_t)b;
        t.due = (time_t)d;
        if (!tambah(t)) break;
    }
    fclose(f);
}

void borrow_book_ui(const User *u) {
    char id[16];
    Book *b;
    Transaction t = {0};

    if (!u) return;
    printf("\n=== PINJAM BUKU ===\n");
    if (book_count() == 0) { printf("Belum ada buku.\n"); return; }
    book_list_all();

    read_str("\nID buku yang ingin dipinjam (kosong = batal): ", id, sizeof(id));
    if (id[0] == '\0') { printf("Dibatalkan.\n"); return; }

    if (!(b = book_find_by_id(id))) { printf("Gagal: Buku ID %s tidak ditemukan.\n", id); return; }
    if (b->stock <= 0) { printf("Gagal: Stok \"%s\" habis.\n", b->title); return; }

    for (int i = 0; i < n; i++)
        if (!trx[i].returned && !strcmp(trx[i].user, u->username) && !strcmp(trx[i].book_id, b->id)) {
            printf("Gagal: Anda masih meminjam \"%s\".\n", b->title);
            return;
        }

    for (int i = 0; i < n; i++) if (trx[i].id >= t.id) t.id = trx[i].id + 1;
    if (t.id == 0) t.id = 1;
    snprintf(t.user, sizeof(t.user), "%s", u->username);
    snprintf(t.book_id, sizeof(t.book_id), "%s", b->id);
    t.borrow = time(NULL);
    t.due = t.borrow + (time_t)DURASI_HARI * HARI_DETIK;

    if (!book_change_stock(b->id, -1)) { printf("Gagal memperbarui stok.\n"); return; }
    if (!tambah(t)) {
        book_change_stock(b->id, 1);
        printf("Gagal: memori tidak cukup.\n");
        return;
    }
    simpan_file();

    char d[16];
    tanggal(t.due, d);
    printf("[BERHASIL] Meminjam \"%s\" (ID Transaksi: %d). Kembalikan sebelum %s.\n",
           b->title, t.id, d);
}

void return_book_ui(const User *u) {
    int ada = 0, id, i;

    if (!u) return;
    printf("\n=== KEMBALIKAN BUKU ===\n");
    for (i = 0; i < n; i++)
        if (!trx[i].returned && !strcmp(trx[i].user, u->username)) {
            if (!ada++) header(0);
            cetak(&trx[i], 0);
        }
    if (!ada) { printf("Anda tidak sedang meminjam buku.\n"); return; }

    if ((id = read_int("\nID transaksi yang dikembalikan (kosong = batal): ")) < 0) {
        printf("Dibatalkan / input tidak valid.\n");
        return;
    }
    for (i = 0; i < n; i++)
        if (trx[i].id == id && !trx[i].returned && !strcmp(trx[i].user, u->username)) break;
    if (i == n) { printf("Gagal: ID transaksi tidak valid atau bukan pinjaman aktif Anda.\n"); return; }

    trx[i].returned = 1;
    simpan_file();
    if (book_find_by_id(trx[i].book_id)) book_change_stock(trx[i].book_id, 1);

    printf("[BERHASIL] \"%s\" dikembalikan.", judul(trx[i].book_id));
    if (time(NULL) > trx[i].due) {
        long h = (long)((time(NULL) - trx[i].due) / HARI_DETIK);
        printf(" Terlambat %ld hari.", h < 1 ? 1 : h);
    }
    printf("\n");
}

void history_ui(const User *u, int semua) {
    int tampil = 0;

    if (!u) return;
    printf("\n=== RIWAYAT TRANSAKSI%s ===\n", semua ? " (SEMUA)" : "");
    for (int i = 0; i < n; i++) {
        if (!semua && strcmp(trx[i].user, u->username)) continue;
        if (!tampil++) header(semua);
        cetak(&trx[i], semua);
    }
    if (!tampil) printf("Belum ada transaksi.\n");
}

int transaction_count(void) { return n; }

int transaction_active_count(void) {
    int c = 0;
    for (int i = 0; i < n; i++) c += !trx[i].returned;
    return c;
}
