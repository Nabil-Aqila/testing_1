/* KONTRAK ANGGOTA 4 - peminjaman dan pengembalian */
#ifndef TRANSACTION_H
#define TRANSACTION_H
#include "common.h"

void transaction_init(void);                 /* load riwayat dari file */
void borrow_book_ui(const User *u);          /* interaktif: pinjam buku */
void return_book_ui(const User *u);          /* interaktif: kembalikan buku */
void history_ui(const User *u, int semua);   /* semua=1 -> semua transaksi (Admin), 0 -> milik u saja */
int  transaction_count(void);                /* total transaksi */
int  transaction_active_count(void);         /* transaksi yang belum dikembalikan */

#endif
