#include<stdio.h>

int main() {
    int angka;
    
    printf("input angka :");
    scanf("%d", &angka);

    switch (angka){
    case 1 :
        printf("angka adalah 1");
        break;
    case 2 :
        printf("angka adalah 2");
        break;
    default : printf("bukan 1 bukan 2");
    }
return 0;
}