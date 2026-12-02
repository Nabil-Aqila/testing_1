/* ANGGOTA 3 - pencarian, filter, sorting + detail & ketersediaan */
#include <stdio.h>
#include <string.h>
#include "search.h"
#include "book.h"
#include "input.h"

#define MAX_BUKU 1000

/* Mengubah huruf kapital menjadi huruf kecil (contoh: 'A' -> 'a') */
static char ke_huruf_kecil(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + 32;
    }
    return c;
}

/* Membandingkan dua string tanpa membedakan huruf besar/kecil (untuk sorting A-Z) */
static int bandingkan_teks(char teks1[], char teks2[]) {
    int i = 0;
    while (teks1[i] != '\0' && teks2[i] != '\0') {
        char c1 = ke_huruf_kecil(teks1[i]);
        char c2 = ke_huruf_kecil(teks2[i]);
        if (c1 != c2) {
            return c1 - c2;
        }
        i++;
    }
    return ke_huruf_kecil(teks1[i]) - ke_huruf_kecil(teks2[i]);
}

/* Mengecek apakah 'kata_kunci' ada di dalam 'teks' (return 1 jika ada, 0 jika tidak) */
static int cek_kata_kunci(char teks[], char kata_kunci[]) {
    int panjang_teks = strlen(teks);
    int panjang_kunci = strlen(kata_kunci);

    if (panjang_kunci == 0) return 1;
    if (panjang_kunci > panjang_teks) return 0;

    for (int i = 0; i <= panjang_teks - panjang_kunci; i++) {
        int cocok = 1;
        for (int j = 0; j < panjang_kunci; j++) {
            char c1 = ke_huruf_kecil(teks[i + j]);
            char c2 = ke_huruf_kecil(kata_kunci[j]);
            if (c1 != c2) {
                cocok = 0;
                break;
            }
        }
        if (cocok == 1) {
            return 1;
        }
    }
    return 0;
}

/* Menampilkan daftar buku dalam bentuk tabel + melihat detail ketersediaan */
static void tampilkan_hasil(Book hasil[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[!] Buku tidak ditemukan.\n");
        return;
    }

    printf("\nNo  | ID       | Judul                     | Penulis          | Kategori     | Thn  | Stok\n");
    printf("---------------------------------------------------------------------------------------\n");
    for (int i = 0; i < jumlah; i++) {
        printf("%-3d | %-8.8s | %-25.25s | %-16.16s | %-12.12s | %-4d | %-4d\n",
               i + 1,
               hasil[i].id,
               hasil[i].title,
               hasil[i].author,
               hasil[i].category,
               hasil[i].year,
               hasil[i].stock);
    }

    int nomor = read_int("\nMasukkan nomor urut untuk lihat detail & ketersediaan (0 = kembali): ");
    if (nomor >= 1 && nomor <= jumlah) {
        Book b = hasil[nomor - 1];
        printf("\n=== DETAIL & KETERSEDIAAN BUKU ===\n");
        printf("ID Buku      : %s\n", b.id);
        printf("ISBN         : %s\n", b.isbn);
        printf("Judul        : %s\n", b.title);
        printf("Penulis      : %s\n", b.author);
        printf("Kategori     : %s\n", b.category);
        printf("Tahun Terbit : %d\n", b.year);
        printf("Jumlah Stok  : %d\n", b.stock);

        if (b.stock > 0) {
            printf("Status       : TERSEDIA (Dapat dipinjam)\n");
        } else {
            printf("Status       : HABIS (Sedang kosong)\n");
        }
    }
}

/* Fitur 1: Pencarian Buku (Linear Search) */
static void cari_buku(void) {
    char keyword[80];
    read_str("\nMasukkan kata kunci (Judul / Penulis / ID / ISBN): ", keyword, sizeof(keyword));
    if (keyword[0] == '\0') {
        printf("[!] Kata kunci tidak boleh kosong.\n");
        return;
    }

    Book hasil[MAX_BUKU];
    int jumlah_hasil = 0;
    int total_buku = book_count();

    for (int i = 0; i < total_buku && jumlah_hasil < MAX_BUKU; i++) {
        Book *b = book_get(i);
        if (b != NULL) {
            if (cek_kata_kunci(b->title, keyword) == 1 ||
                cek_kata_kunci(b->author, keyword) == 1 ||
                cek_kata_kunci(b->id, keyword) == 1 ||
                cek_kata_kunci(b->isbn, keyword) == 1) {
                hasil[jumlah_hasil] = *b;
                jumlah_hasil++;
            }
        }
    }

    tampilkan_hasil(hasil, jumlah_hasil);
}

/* Fitur 2: Filter Buku */
static void filter_buku(void) {
    printf("\n--- FILTER BUKU ---\n");
    printf("1. Berdasarkan Kategori\n");
    printf("2. Berdasarkan Tahun Terbit\n");
    printf("3. Buku yang Tersedia (Stok > 0)\n");
    printf("0. Kembali\n");

    int pilihan = read_int("Pilih filter: ");
    if (pilihan < 1 || pilihan > 3) return;

    char kategori[30];
    int tahun = 0;

    if (pilihan == 1) {
        read_str("Masukkan nama kategori: ", kategori, sizeof(kategori));
    } else if (pilihan == 2) {
        tahun = read_int("Masukkan tahun terbit: ");
    }

    Book hasil[MAX_BUKU];
    int jumlah_hasil = 0;
    int total_buku = book_count();

    for (int i = 0; i < total_buku && jumlah_hasil < MAX_BUKU; i++) {
        Book *b = book_get(i);
        if (b != NULL) {
            int sesuai = 0;
            if (pilihan == 1 && cek_kata_kunci(b->category, kategori) == 1) {
                sesuai = 1;
            } else if (pilihan == 2 && b->year == tahun) {
                sesuai = 1;
            } else if (pilihan == 3 && b->stock > 0) {
                sesuai = 1;
            }

            if (sesuai == 1) {
                hasil[jumlah_hasil] = *b;
                jumlah_hasil++;
            }
        }
    }

    tampilkan_hasil(hasil, jumlah_hasil);
}

/* Fitur 3: Urutkan Buku (Bubble Sort) */
static void urutkan_buku(void) {
    printf("\n--- URUTKAN BUKU ---\n");
    printf("1. Judul (A - Z)\n");
    printf("2. Tahun Terbit (Terbaru)\n");
    printf("3. Stok (Terbanyak)\n");
    printf("0. Kembali\n");

    int pilihan = read_int("Pilih urutan: ");
    if (pilihan < 1 || pilihan > 3) return;

    /* Salin semua data buku ke array lokal agar data asli tidak berubah */
    Book daftar[MAX_BUKU];
    int jumlah = 0;
    int total_buku = book_count();

    for (int i = 0; i < total_buku && jumlah < MAX_BUKU; i++) {
        Book *b = book_get(i);
        if (b != NULL) {
            daftar[jumlah] = *b;
            jumlah++;
        }
    }

    /* Algoritma Bubble Sort */
    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - i - 1; j++) {
            int perlu_tukar = 0;

            if (pilihan == 1 && bandingkan_teks(daftar[j].title, daftar[j + 1].title) > 0) {
                perlu_tukar = 1;
            } else if (pilihan == 2 && daftar[j].year < daftar[j + 1].year) {
                perlu_tukar = 1;
            } else if (pilihan == 3 && daftar[j].stock < daftar[j + 1].stock) {
                perlu_tukar = 1;
            }

            if (perlu_tukar == 1) {
                Book temp = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = temp;
            }
        }
    }

    tampilkan_hasil(daftar, jumlah);
}

/* Fungsi utama modul Anggota 3 sesuai kontrak search.h */
void search_menu(void) {
    int pilihan;
    do {
        printf("\n=== MENU PENCARIAN, FILTER & SORTING ===\n");
        printf("1. Cari Buku\n");
        printf("2. Filter Buku\n");
        printf("3. Urutkan Buku\n");
        printf("0. Kembali\n");

        pilihan = read_int("Pilih menu: ");

        if (pilihan == 1) {
            cari_buku();
        } else if (pilihan == 2) {
            filter_buku();
        } else if (pilihan == 3) {
            urutkan_buku();
        } else if (pilihan != 0) {
            printf("[!] Pilihan tidak valid.\n");
        }
    } while (pilihan != 0);
}
