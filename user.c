/* ANGGOTA 1 - akun, login, hak akses (disesuaikan dari tubespradaspro.c) */
#include <stdio.h>
#include <string.h>
#include "user.h"
#include "input.h"

#define FILE_USER "data_user.txt"      /* format per baris: username password role */

static int username_ada(const char *username) {
    char u[32], p[32], r[16];
    FILE *f = fopen(FILE_USER, "r");
    if (!f) return 0;
    while (fscanf(f, "%31s %31s %15s", u, p, r) == 3) {
        if (strcmp(u, username) == 0) { fclose(f); return 1; }
    }
    fclose(f);
    return 0;
}

static int valid(const char *s, size_t min, size_t max) {
    size_t len = strlen(s);
    return len >= min && len <= max && !strchr(s, ' ') && !strchr(s, '\t');
}

void user_init(void) {
    FILE *f = fopen(FILE_USER, "r");
    if (f) { fclose(f); return; }
    f = fopen(FILE_USER, "w");              /* file belum ada: buat akun admin bawaan */
    if (!f) { printf("ERROR: Gagal membuat file pengguna.\n"); return; }
    fprintf(f, "admin admin123 admin\n");
    fclose(f);
}

int user_register(void) {
    char username[32], password[32];
    printf("\n== REGISTRASI AKUN MEMBER BARU ==\n");
    read_str("Username (3-20 karakter, tanpa spasi): ", username, sizeof username);
    if (!valid(username, 3, 20)) { printf("Username tidak valid.\n"); return 0; }
    if (username_ada(username))  { printf("Username sudah digunakan.\n"); return 0; }
    read_str("Password (4-20 karakter, tanpa spasi): ", password, sizeof password);
    if (!valid(password, 4, 20)) { printf("Password tidak valid.\n"); return 0; }

    FILE *f = fopen(FILE_USER, "a");
    if (!f) { printf("ERROR: Gagal membuka file.\n"); return 0; }
    fprintf(f, "%s %s member\n", username, password);
    fclose(f);
    return 1;
}

int user_login(User *out) {
    char username[32], password[32], u[32], p[32], r[16];
    int no = 0;
    printf("\n=== LOGIN ===\n");
    read_str("Username: ", username, sizeof username);
    read_str("Password: ", password, sizeof password);

    FILE *f = fopen(FILE_USER, "r");
    if (!f) return 0;
    while (fscanf(f, "%31s %31s %15s", u, p, r) == 3) {
        no++;
        if (strcmp(u, username) == 0 && strcmp(p, password) == 0) {
            memset(out, 0, sizeof *out);
            out->id = no;
            snprintf(out->username, sizeof out->username, "%s", u);
            snprintf(out->password, sizeof out->password, "%s", p);
            snprintf(out->nama, sizeof out->nama, "%s", u);
            out->role = (strcmp(r, "admin") == 0) ? ROLE_ADMIN : ROLE_MEMBER;
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

void user_manage_menu(void) {
    char u[32], p[32], r[16];
    int no = 0;
    FILE *f = fopen(FILE_USER, "r");
    if (!f) { printf("\nBelum ada data pengguna terdaftar.\n"); return; }
    printf("\n--- DAFTAR SELURUH PENGGUNA PERPUSTAKAAN ---\n");
    printf("| No. | Username         | Role       |\n");
    while (fscanf(f, "%31s %31s %15s", u, p, r) == 3)
        printf("| %-3d | %-16s | %-10s |\n", ++no, u, r);
    fclose(f);
}

int user_count(void) {
    char u[32], p[32], r[16];
    int n = 0;
    FILE *f = fopen(FILE_USER, "r");
    if (!f) return 0;
    while (fscanf(f, "%31s %31s %15s", u, p, r) == 3) n++;
    fclose(f);
    return n;
}