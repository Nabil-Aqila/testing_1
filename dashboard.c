#include <stdio.h>
#include "dashboard.h"
#include "user.h"
#include "book.h"
#include "transaction.h"

void tampil_dashboard(void) {
    int total_trx = transaction_count();
    int aktif     = transaction_active_count();

    printf("\n========== DASHBOARD STATISTIK ==========\n");
    printf("Total judul buku     : %d\n", book_count());
    printf("Total stok buku      : %d\n", book_total_stock());
    printf("Total anggota        : %d\n", user_count());
    printf("Total transaksi      : %d\n", total_trx);
    printf("  - Sedang dipinjam  : %d\n", aktif);
    printf("  - Sudah kembali    : %d\n", total_trx - aktif);
    printf("=========================================\n");
}