#include<stdio.h>

int main() {
    int input;
    
    printf("input angka : ");
    scanf("%d", &input);

  if(input <0){
    printf("input yang bener dong");
    return 0;
  }
   if(input< 0){ 
    if(input >= 80 && input <= 100){
        printf("nilai A");
    }else if(input >= 75 && input < 80){
         printf("nilai B");
    }else if (input >=60 && input < 75){
        printf("nilai C");
    }else if (input < 60){
        printf("Kamu Hebat");
    }else {
        printf("WOW");
    }
   }else {
    printf("Apa Ni");

}
}
