/* ANGGOTA 5 - menu utama, menu Admin, menu Member */
#ifndef MENU_H
#define MENU_H
#include "common.h"

void menu_utama(void);               /* Login / Registrasi / Keluar, dipanggil dari main() */
void menu_admin(const User *u);
void menu_member(const User *u);

#endif