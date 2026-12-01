#include <stdio.h>

int hitungSubtotal(int harga, int jumlah) {
    return harga * jumlah;
}

int hitungDiskon(int subtotal) {
    if (subtotal >= 100000) {
        return subtotal * 10 / 100;
    }
    return 0;
}

int hitungTotal(int subtotal, int diskon) {
    return subtotal - diskon;
}

void cetakStruk(int subtotal, int diskon, int total) {
    printf("===== STRUK =====\n");
    printf("Subtotal : Rp%d\n", subtotal);
    printf("Diskon   : Rp%d\n", diskon);
    printf("Total    : Rp%d\n", total);
}

int main(void) {
    int harga = 25000;
    int jumlah = 4;

    int subtotal = hitungSubtotal(harga, jumlah);
    int diskon   = hitungDiskon(subtotal);
    int total    = hitungTotal(subtotal, diskon);

    cetakStruk(subtotal, diskon, total);

    return 0;
}