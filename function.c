#include <stdio.h>
/*void menu(){
    int menu;
    printf("---MENU---\n");
    printf("1. ayam\n");
    printf("2. nasi goreng\n");
    printf("3. mie goreng\n");
    printf("4. ga selera\n");

    do{
        printf("input menu : ");
        scanf("%d", &menu);

        switch (menu)
        {
        case 1: printf("ayam di goreng");
            break;
         case 2: printf("nasi di goreng");
            break;
         case 3: printf("mie goreng di goreng");
            break;
         case 4: printf("kamu saya goreng");
            break;
        
        default: printf("kamu saya blokir");
            break;
        }
    } while (menu !=4);
}
    int main(){
        printf("RUMAH MAKAN KOM C\n");
        menu();
    return 0;
    }
    
*/

/*void sapa (char nama[]) {
    printf("halo bro %s, apa kabar\n", nama);
}
int main(){
    sapa("budi");
    return 0;

}*/

/*void sapa (char nama[],int umur) {
    printf("halo bro %s \n", nama);
    printf("umur kamu :%d tahun", umur);
}
int main(){
    char nama[50];
    int main;

    printf("")
    sapa("budi");
    return 0;

}*/
 /*
int ambilAngka(){
    return 10;

}
int main(){
   int angka_function = ambilAngka();
    printf("angka di function = %d", angka_function);
return 0;
}*/
/* #include <stdio.h>

int penjulahan(int x, int y) {
    printf("\nPenjumlahan\n");
    return x + y;
} 

int pengurangan(int x, int y) {
    printf("\nPengurangan\n");
    return x - y;
}

int perkalian(int x, int y) {
    printf("\nPerkalian\n");
    return x * y;
}

*/

int desc(int x){
    if(x == 0){
        return 0;
    }else {
        printf("%d", x);
        desc(x - 1);
    }
}
    int main(){
        desc(5);
        return 0;

}