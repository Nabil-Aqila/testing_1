#include <stdio.h>
int main() {
    const float PI = 3.14159;
    float rad, luas, keliling;
    
    printf("Masukkan jari-jari lingkaran (rad): ");
    scanf("%f", &rad);
    
    luas = PI * rad * rad;
    keliling = 2 * PI * rad;

    printf("\n-->>> Hasil Perhitungan <<<--\n");
    printf("Luas Lingkaran     = %.2f\n", luas);
    printf("Keliling Lingkaran = %.2f\n", keliling);
    
    return 0;
}