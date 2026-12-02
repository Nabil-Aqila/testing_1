#include <stdio.h>
#include "hitung.h"

int main() {
    int angka1, angka2;

    printf("masukkan angka 1 : ");
    scanf("%d", &angka1);

    printf("masukkan angka 2 : ");
    scanf("%d", &angka2);

    printf("\n HASIL PERHITUNGAN \n");
    
    int tambah = (penjumlahan(angka1, angka2));
    printf("hasil = %d", tambah);
    int kurang = pengurangan(angka1, angka2);
    printf("hasil = %d",kurang);
    int kali = (perkalian(angka1, angka2));
    printf("hasil = %d", kali);

    return 0;
}