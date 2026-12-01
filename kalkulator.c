#include <stdio.h>

int main() {
    double angka1, angka2, hasil;
    char operator;
    int pengulangan = 0;
    char lanjut;

    do {
        pengulangan++; // hitung pengulangan ke berapa

        printf("\n===== Pengulangan ke-%d =====\n", pengulangan);

        printf("Masukkan angka pertama : ");
        scanf("%lf", &angka1);

        printf("Masukkan operator (+, -, *, /) : ");
        scanf(" %c", &operator);

        printf("Masukkan angka kedua : ");
        scanf("%lf", &angka2);

        switch (operator) {
            case '+':
                hasil = angka1 + angka2;
                printf("Hasil: %.2lf + %.2lf = %.2lf\n", angka1, angka2, hasil);
                break;
            case '-':
                hasil = angka1 - angka2;
                printf("Hasil: %.2lf - %.2lf = %.2lf\n", angka1, angka2, hasil);
                break;
            case '*':
                hasil = angka1 * angka2;
                printf("Hasil: %.2lf * %.2lf = %.2lf\n", angka1, angka2, hasil);
                break;
            case '/':
                if (angka2 != 0) {
                    hasil = angka1 / angka2;
                    printf("Hasil: %.2lf / %.2lf = %.2lf\n", angka1, angka2, hasil);
                } else {
                    printf("Error: Tidak bisa membagi dengan nol!\n");
                }
                break;
            default:
                printf("Operator tidak valid!\n");
        }

        printf("\nIngin menghitung lagi? (y/n): ");
        scanf(" %c", &lanjut);

    } while (lanjut == 'y' || lanjut == 'Y');

    printf("\nProgram selesai. Total pengulangan yang dilakukan: %d kali.\n", pengulangan);

    return 0;
}