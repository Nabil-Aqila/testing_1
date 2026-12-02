#include <stdio.h>
#include <string.h>
#include "user.h"

typedef struct {
    char user[50];
    char pass[10];
    char role[20];
} Akun;


static int isUsernameExist(char *username){
    Akun a;
    FILE *f = fopen("data_user.txt", "r");
    if (f == NULL) return 0;

    while (fscanf(f, "%s %s %s", a.user, a.pass, a.role) == 3){
        if (strcmp(a.user, username) == 0){
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

void registrasi() {
    Akun a;
    FILE *f = fopen("data_user.txt", "a");
    if (f == NULL){
        printf("ERROR: Gagal membuka file\n");
        return;
    }

    printf("\n== REGISTRASI AKUN MEMBER BARU ==\n");
    printf("Masukkan Username : ");
    scanf("%s", a.user);

    if (isUsernameExist(a.user)) {
        printf("Error: Username sudah digunakan! Silakan gunakan username lain.\n");
        fclose(f);
        return;
    }

    printf("Masukkan Password : ");
    scanf("%s", a.pass);

    strcpy(a.role, "member");

    fprintf(f, "%s %s %s\n", a.user, a.pass, a.role);
    fclose(f);

    printf("Berhasil! Akun member anda sudah dibuat.\n");


}

int login(char *currentRole, char *currentUsername) {
    char u[30], p[30];
    Akun a;

    printf("\n=== LOGIN ===\n");
    printf("Username: ");
    scanf("%s", u);
    printf("Password: ");
    scanf("%s", p);

// Akun bawaan admin pertama kali
if (strcmp(u, "admin") == 0 && strcmp(p, "admin123") == 0){
    strcpy(currentRole, "admin");
    strcpy(currentUsername, "admin");
    return 1;
}
// Cek di file teks
FILE *f = fopen("data_user.txt", "r");
if (f == NULL) return 0;

while (fscanf(f, "%s %s %s", a.user, a.pass, a.role) == 3){
   if (strcmp(a.user, u) == 0 && strcmp(a.pass, p) == 0) {
    strcpy(currentRole, a.role);
    strcpy(currentUsername, a.user);
    fclose(f);
    return 1;
   }
}
fclose(f);
return 0;
}

void kelolaDataAnggota() {
    FILE *f = fopen("data_user.txt", "r");
    if (f == NULL) {
        printf("\nBelum ada data pengguna terdaftar.\n");
        return;
    }

    int count = 1;
    Akun a;
    printf("\n--- DAFTAR SELURUH PENGGUNA PERPUSTAKAAN ---\n");
    printf("| No. |     Username     | Role       |\n");
    printf("----------------------------------------\n");
    while (fscanf(f, "%s %s %s", a.user, a.pass, a.role) == 3) {
        printf("%-4d  | %-16s | %-10s\n", count++, a.user, a.role);
    }
    printf("----------------------------------------\n");
    fclose(f);
}

// Menu khusus Admin
void menuAdmin(char *username){
    int pilih;
    do {
        printf("\n=== MENU ADMIN (%s) ===\n", username);
        printf("1. Lihat Daftar Anggota\n");
        printf("2. Log Out\n");
        printf("Pilih : ");
        scanf("%d", &pilih);

        switch (pilih)
        {
        case 1:
            kelolaDataAnggota();
            break;
        case 2:
             printf("\nLogout Berhasil\n");
        break;
    
        
        default:
        printf("\nPilihan tidak valid.\n");
          
        }


    } while (pilih != 2);
}


// Menu khusus Member
void menuMember(char *username) {
    int pilih;
    do {
        printf("\n=== MENU MEMBER (%s) ===\n", username);
        printf("1. Lihat Profil / Info Akun\n");
        printf("2. Logout\n");
        printf("Pilih: ");
        scanf("%d", &pilih);

        switch (pilih) {
            case 1:
                printf("\n--- PROFIL SAYA ---\n");
                printf("Username: %s\n", username);
                printf("Role    : Member\n");
                break;
                case 2:
                printf("\nLogout berhasil.\n");
                break;
            default:
                printf("\nPilihan tidak valid.\n");
        }
    } while (pilih != 2);
}
int main() {
    int pilih;
    char role[20];
    char username[30];
    
    do {
        printf("\n=========================\n");
        printf("\n   SISTEM PERPUSTAKAAN   \n");
        printf("\n=========================\n");
        printf("\n1. Login\n");
        printf("2. Register\n");
        printf("3. Keluar\n");
        printf("Pilih: ");
        scanf("%d", &pilih);

        if(pilih == 1){
            if (login(role, username)) {
                printf("\n LOGIN SUKSES! Status anda: %s\n", role);
                // Di sini nanti bisa nymbung ke menu admin atau member
                if(strcmp(role, "admin") == 0){
                    menuAdmin(username);
                } else {
                    menuMember(username);
                }
            } else {
                printf("\nGAGAL! Username atau Password Salah.\n");
            }
        } else if (pilih == 2){
            registrasi();
        } else if (pilih == 3){
            printf("\nTerimakasih telah menggunakan program ini.\n");

        } else {
            printf("\nPilihan tidak valid.\n");
        }
    } while (pilih != 3);
    return 0;
}