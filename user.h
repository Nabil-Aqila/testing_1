/* KONTRAK ANGGOTA 1 - akun, login, hak akses */
#ifndef USER_H
#define USER_H
#include "common.h"

void user_init(void);            /* load data user dari file, buat admin default kalau kosong */
int  user_register(void);        /* interaktif, return 1 kalau berhasil */
int  user_login(User *out);      /* interaktif, isi *out, return 1 kalau berhasil */
void user_manage_menu(void);     /* submenu kelola anggota (khusus Admin) */
int  user_count(void);           /* jumlah anggota, untuk dashboard */

#endif
