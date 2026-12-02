#include <stdio.h>
#include <string.h>
#include "menu.h"
#include "input.h"
#include "dashboard.h"
#include "user.h"
#include "book.h"
#include "search.h"
#include "transaction.h"

void menu_admin(const User *u) {
    int pilih;
    do {
        printf("\n===== MENU ADMIN (%s) =====\n", u->nama);
        printf("1. Kelola Anggota\n");
        printf("2. Kelola Buku\n");
        printf("3. Cari Buku\n");
        printf("4. Lihat Semua Transaksi\n");
        printf("5. Dashboard Statistik\n");
        printf("0. Logout\n");
        pilih = read_int("Pilih: ");

        switch (pilih) {
            case 1: user_manage_menu();           break;
            case 2: book_manage_menu();           break;
            case 3: search_menu();                break;
            case 4: history_ui(u, 1);             break;
            case 5: tampil_dashboard();           break;
            case 0: printf("Logout berhasil.\n"); break;
            default: printf("Pilihan tidak valid, coba lagi.\n");
        }
    } while (pilih != 0);
}

void menu_member(const User *u) {
    int pilih;
    do {
        printf("\n===== MENU MEMBER (%s) =====\n", u->nama);
        printf("1. Lihat Koleksi Buku\n");
        printf("2. Cari Buku\n");
        printf("3. Pinjam Buku\n");
        printf("4. Kembalikan Buku\n");
        printf("5. Riwayat Peminjaman Saya\n");
        printf("0. Logout\n");
        pilih = read_int("Pilih: ");

        switch (pilih) {
            case 1: book_list_all();              break;
            case 2: search_menu();                break;
            case 3: borrow_book_ui(u);            break;
            case 4: return_book_ui(u);            break;
            case 5: history_ui(u, 0);             break;
            case 0: printf("Logout berhasil.\n"); break;
            default: printf("Pilihan tidak valid, coba lagi.\n");
        }
    } while (pilih != 0);
}

void menu_utama(void) {
    int pilih;
    do {
        printf("\n===== SISTEM PERPUSTAKAAN OPAC =====\n");
        printf("1. Login\n");
        printf("2. Registrasi Anggota\n");
        printf("0. Keluar\n");
        pilih = read_int("Pilih: ");

        switch (pilih) {
            case 1: {
                User u;
                memset(&u, 0, sizeof(u));
                if (!user_login(&u)) {
                    printf("Login gagal.\n");
                } else if (u.role == ROLE_ADMIN) {
                    menu_admin(&u);
                } else if (u.role == ROLE_MEMBER) {
                    menu_member(&u);
                } else {
                    printf("Error: role pengguna tidak dikenal.\n");
                }
                break;
            }
            case 2:
                if (user_register()) printf("Registrasi berhasil, silakan login.\n");
                else                 printf("Registrasi dibatalkan/gagal.\n");
                break;
            case 0:
                printf("Terima kasih. Program selesai.\n");
                break;
            default:
                printf("Pilihan tidak valid, coba lagi.\n");
        }
    } while (pilih != 0);
}