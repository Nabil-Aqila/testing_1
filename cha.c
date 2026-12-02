#include<stdio.h>

int main() {
    int angka;
    
    printf("input angka : ");
    scanf("%d", &angka);

  if(angka > 0){
    if(angka == 4){
    printf("angka adalah 4");
    }else if(angka == 2){
         printf("angka adalah 2");
    }else if (angka == 1){
        printf("angka adalah 1");
    }
    }else {
        printf("input yang bener dong");
    }
    return 0;
}