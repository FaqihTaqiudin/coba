#include <stdio.h>

int main(){

    int jumlahPelanggan, jumlahMangkuk, biayaPelanggan, totalMangkuk = 0, totalBiaya = 0;

    scanf("%d",&jumlahPelanggan);

    for (int i = 1; i <= jumlahPelanggan; i++)
    {
        scanf("%d",&jumlahMangkuk);

        biayaPelanggan = jumlahMangkuk * 25;

        totalBiaya = totalBiaya + biayaPelanggan;

        totalMangkuk = totalMangkuk + jumlahMangkuk;
    }

    printf("%d \n %d", totalMangkuk, totalBiaya);

    



    // for (int d = 3;  d <= 8; d++){
    //     printf("perulangan Ke- %d\n", d);
    // } 

    // while (i <= 30)
    // {
    //     printf( "Hitungan ke-%d\n", i );
    //     i++;
    // }
    
    return 0;
}