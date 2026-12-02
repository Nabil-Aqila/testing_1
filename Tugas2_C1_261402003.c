#include <stdio.h>

int main() {
    int jumlah;
    float harga_satuan = 100000;
    float diskon = 0;

    printf("==================================\n");
    printf("---SELAMAT DATANG DI JAM BILBIL---\n");
    printf("==================================\n");
    printf("Weeee!!!\n");
    printf("Khusus grand opening ni ku kasi kelen harga spesial Rp.100.000/jam\n");
    printf("Eitsss... bukan cuma itu!!!\n");
    printf("juga ada diskon menarik nihhhh\n");
    printf("===========LIST DISKON=============\n");
    printf("|- Beli 1 jam no no yaa diskon    |\n");
    printf("|- Beli 2-4 jam diskon 20%%        |\n");
    printf("|- Beli 5-6 jam diskon 30%%        |\n");
    printf("|- lebih dari 6 jam diskon 50%%    |\n");
    printf("===================================\n");
    printf("============KATALOG================\n");
    printf("|1. Jam Tangan  Rilex             |\n");
    printf("|2. Jam Tangan  Fosil             |\n");
    printf("|3. Jam Tangan  Oh-Maga           |\n");
    printf("|4. Jam Tangan  Sengko            |\n");
    printf("|5. Jam Tangan  Kasian            |\n");
    printf("===================================\n");
    printf("Yukss diangkutt!!!\n");
    printf("-----------------------------------\n");


    printf("Berapa Jumlah Jam yang Dibeli :");
    scanf("%d", &jumlah);

    switch (jumlah){
    case 1 :
        diskon = 0;
        break;
     case 2 :
     case 3 :
     case 4 :
        diskon = 20;
        break;
     case 5 :
     case 6 :
        diskon = 30;
        break;
    default :
    if(jumlah > 6){
        diskon = 50;
    } else{
        printf("jumlah pembelian tidak valid\n");
        return 0;
    }
    break;
    
    }
    float total_awal =jumlah * harga_satuan;
    float nominal_diskon = total_awal * (diskon/100);
    float total_akhir = total_awal-nominal_diskon;

    printf("\n---------STRUK PEMBAYARAN----------\n");
    printf("Total harga awal : Rp %.0f\n", total_awal);
    printf("Diskon yang didapat : %.0f%% (Rp %.0f)\n", diskon, nominal_diskon);
    printf("Harga setelah diskon : Rp %.0f\n", total_akhir);
return 0;
}