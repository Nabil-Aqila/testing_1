#include <stdio.h>

char konversiNilai(float nilai) {
    if (nilai < 0.0 || nilai > 4.0) {
        return '-';
    } else if (nilai == 4.0) {
        return 'A';
    } else if (nilai >= 3.0) {
        return 'B';
    } else if (nilai >= 2.0) {
        return 'C';
    } else if (nilai >= 1.0) {
        return 'D';
    } else {
        return 'E';
    }
}

int main() {
    int jumlah;
    float total = 0.0, rataRata;

    printf("=========================================\n");
    printf("   PROGRAM KONVERSI NILAI MAHASISWA      \n");
    printf("=========================================\n\n");

    printf("Masukkan jumlah mahasiswa: ");
    scanf("%d", &jumlah);

    float nilaiAngka[jumlah];

    printf("\n--- Input Nilai Mahasiswa (0.0 - 4.0) ---\n");

    for (int i = 0; i < jumlah; i++) { 
        do {
            printf("|Masukkan nilai angka mahasiswa ke-%d : ", i + 1);
            scanf("%f|", &nilaiAngka[i]);

            if (nilaiAngka[i] < 0.0 || nilaiAngka[i] > 4.0) {
                printf("ERROR WAKK!!! Masukkan angka dari 0.0 sampai 4.0.\n");
            }
        } while (nilaiAngka[i] < 0.0 || nilaiAngka[i] > 4.0);
        total += nilaiAngka[i];
    }

    rataRata = total / jumlah;
    printf("-----------------------------------------\n");
    printf("\nnih rekapan daftar nilainya yah cinta\n");

    printf("\n=========================================\n");
    printf("         DAFTAR NILAI MAHASISWA          \n");
    printf("=========================================\n");
    printf("-----------------------------------------\n");
    printf("No\t|Nilai Angka\t|Nilai Huruf\n");
    printf("-----------------------------------------\n");

    for (int i = 0; i < jumlah; i++) {
        char nilaiHuruf = konversiNilai(nilaiAngka[i]);
        printf("%d\t|%.2f\t\t|%c\n", i + 1, nilaiAngka[i], nilaiHuruf);
    }

    printf("-----------------------------------------\n");
    printf("Rata-rata : \t\t|%.2f\n", rataRata);
    printf("-----------------------------------------\n");
    printf("=========================================\n");

    return 0;
}