#include <stdio.h>

int tambah(){
asdafasasdsdsadasdsadasdasd;
}

int main() {
    int i, harga, total, jumlah;
    
    total = 0;

    printf("Masukkan jumlah item yang dibeli: ");
    scanf("%d", &jumlah);
    printf("\n");

    for (i = 1; i <= jumlah; i++) {
        do {
            printf("Masukkan harga item ke-%d: ", i);
            scanf("%d", &harga);
            
            if (harga < 0) {
                printf("Harga tidak valid, masukkan ulang.\n");
            }
        } while (harga < 0);

        total = total + harga;
    }

    printf("Total harga belanja: %d\n", total);
    return 0;
}