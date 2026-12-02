/* KONTRAK ANGGOTA 2 - data buku dan stok */
#ifndef BOOK_H
#define BOOK_H
#include "common.h"

void  book_init(void);
void  book_manage_menu(void);              /* tambah / hapus / lihat / ubah stok (Admin) */
void  book_list_all(void);
int   book_count(void);
int   book_total_stock(void);
Book *book_get(int index);                 /* untuk anggota 3: ambil buku ke-index, NULL kalau di luar batas */
Book *book_find_by_id(const char *id);     /* untuk anggota 4: NULL kalau tidak ada */
int   book_change_stock(const char *id, int delta);  /* untuk anggota 4: 1 = berhasil, 0 = gagal / stok < 0 */

#endif
