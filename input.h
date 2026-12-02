/* ANGGOTA 5 - helper input aman (bisa dipakai modul lain juga) */
#ifndef INPUT_H
#define INPUT_H
#include <stddef.h>

void read_line(char *buf, size_t size);   /* baca satu baris, buang '\n', aman dari overflow */
int  read_int(const char *prompt);
void read_str(const char *prompt, char *buf, size_t size);  /* tampilkan prompt lalu baca teks */        /* return angka >= 0, atau -1 kalau kosong/bukan angka */

#endif