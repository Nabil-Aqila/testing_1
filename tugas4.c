/*#include <stdio.h>

char konversiNilai(float nilai) {
    if (nilai > 4.0 || nilai < 0.0) {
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
            printf("Masukkan nilai angka mahasiswa ke-%d : ", i + 1);
            scanf("%f", &nilaiAngka[i]);

            if (nilaiAngka[i] < 0.0 || nilaiAngka[i] > 4.0) {
                printf("ERROR WAKK!!! Masukkan angka dari 0.0 sampai 4.0.\n");
            }
        } while (nilaiAngka[i] < 0.0 || nilaiAngka[i] > 4.0);
        total += nilaiAngka[i];
    }

    rataRata = total / jumlah;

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
}*/

/*#include <stdio.h>

int main() {
    int jumlah;

    printf("======================================\n");
    printf("   PROGRAM KONVERSI NILAI MAHASISWA   \n");
    printf("======================================\n\n");

    printf("Masukkan jumlah mahasiswa: ");
    scanf("%d", &jumlah);

    // Deklarasi Array untuk menyimpan nilai angka dan nilai huruf mahasiswa
    float nilaiAngka[jumlah];
    char nilaiHuruf[jumlah];
    float total = 0.0;

    printf("\n--- Input Nilai Mahasiswa (0.0 - 4.0) ---\n");
    
    // Perulangan (Looping) untuk proses input dan konversi ke Array
    for (int i = 0; i < jumlah; i++) {
        printf("Masukkan nilai angka mahasiswa ke-%d : ", i + 1);
        scanf("%f", &nilaiAngka[i]);

        // Proses pengisian Array nilaiHuruf berdasarkan syarat konversi
        if (nilaiAngka[i] >= 4.0) {
            nilaiHuruf[i] = 'A';
        } else if (nilaiAngka[i] >= 3.0) {
            nilaiHuruf[i] = 'B';
        } else if (nilaiAngka[i] >= 2.0) {
            nilaiHuruf[i] = 'C';
        } else if (nilaiAngka[i] >= 1.0) {
            nilaiHuruf[i] = 'D';
        } else {
            nilaiHuruf[i] = 'E';
        }

        // Akumulasi total untuk perhitungan rata-rata
        total += nilaiAngka[i];
    }

    // Menhitung rata-rata dari seluruh elemen array
    float rataRata = total / jumlah;

    printf("\n======================================\n");
    printf("         DAFTAR NILAI MAHASISWA       \n");
    printf("======================================\n");
    printf("--------------------------------------\n");
    printf("No        |Nilai Angka      |Nilai Huruf\n");
    printf("--------------------------------------\n");

    // Perulangan (Looping) untuk menampilkan elemen-elemen Array
    for (int i = 0; i < jumlah; i++) {
        printf("%-10d|%-17.2f|%c\n", i + 1, nilaiAngka[i], nilaiHuruf[i]);
    }

    printf("--------------------------------------\n");
    printf("Rata-rata :                 |%.2f\n", rataRata);
    printf("--------------------------------------\n");
    printf("======================================\n");

    return 0;
}
*/

/*#include <stdio.h>

int main() {
    int jumlah;

    printf("======================================\n");
    printf("   PROGRAM KONVERSI NILAI MAHASISWA   \n");
    printf("======================================\n\n");

    printf("Masukkan jumlah mahasiswa: ");
    scanf("%d", &jumlah);

    // Deklarasi Array untuk menyimpan data nilai
    float nilaiAngka[jumlah];
    char nilaiHuruf[jumlah];
    float total = 0.0;

    printf("\n--- Input Nilai Mahasiswa (0.0 - 4.0) ---\n");
    
    // Perulangan do-while untuk input nilai tiap mahasiswa
    int i = 0;
    do {
        float tempNilai;
        int valid = 0;

        // Perulangan do-while internal untuk validasi input (0.0 - 4.0)
        do {
            printf("Masukkan nilai angka mahasiswa ke-%d : ", i + 1);
            scanf("%f", &tempNilai);

            if (tempNilai < 0.0 || tempNilai > 4.0) {
                printf("[Peringatan] Nilai harus berada dalam rentang 0.0 sampai 4.0! Silakan masukan ulang.\n");
            } else {
                valid = 1;
            }
        } while (!valid);

        // Memasukkan nilai yang valid ke dalam array
        nilaiAngka[i] = tempNilai;

        // Penentuan nilai huruf
        if (nilaiAngka[i] >= 4.0) {
            nilaiHuruf[i] = 'A';
        } else if (nilaiAngka[i] >= 3.0) {
            nilaiHuruf[i] = 'B';
        } else if (nilaiAngka[i] >= 2.0) {
            nilaiHuruf[i] = 'C';
        } else if (nilaiAngka[i] >= 1.0) {
            nilaiHuruf[i] = 'D';
        } else {
            nilaiHuruf[i] = 'E';
        }

        total += nilaiAngka[i];
        i++;
    } while (i < jumlah);

    // Menghitung rata-rata nilai
    float rataRata = total / jumlah;

    printf("\n======================================\n");
    printf("         DAFTAR NILAI MAHASISWA       \n");
    printf("======================================\n");
    printf("--------------------------------------\n");
    printf("No        |Nilai Angka      |Nilai Huruf\n");
    printf("--------------------------------------\n");

    // Perulangan do-while untuk mencetak elemen Array ke bentuk tabel
    int j = 0;
    do {
        printf("%-10d|%-17.2f|%c\n", j + 1, nilaiAngka[j], nilaiHuruf[j]);
        j++;
    } while (j < jumlah);

    printf("--------------------------------------\n");
    printf("Rata-rata :                 |%.2f\n", rataRata);
    printf("--------------------------------------\n");
    printf("======================================\n");

    return 0;
}*/