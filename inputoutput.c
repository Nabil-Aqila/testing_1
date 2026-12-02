#include <stdio.h>
int main(){
    char nama[100];
    int umur;
    char kom;

    printf("Nama kamu siapa : ");
    fgets(nama, sizeof(nama),stdin);

    printf("umur kamu berapa: ");
    scanf(" %d ", &umur);
   
    printf("Kom: ");
    scanf(" %c ", &kom);
return 0;    
}
