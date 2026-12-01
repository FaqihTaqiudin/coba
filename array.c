#include <stdio.h>

int main(){
     int i,botol[50],hari,total,total_akhir,cache;

     printf("=== CATATAN KOMSUMSI AIR BOTOL UNTUK LATIHAN ===\n");
     printf("Masukan Jumlah Hari Latihan");
     scanf("%d",&hari);

     for ( i = 0; i < hari; i++)
     {

        printf("Masukan jumlah Komsumsi air perbotol hari ke-%d\n",i);
        scanf("%d",&botol[i]);

     }

          for ( i = 0; i < hari; i++)
     {

        total = botol[i] * 3000;
        cache = i + 1;
        printf("Biaya Komsumsi air hari ke-%d: %d\n",cache,total);
        total_akhir = total_akhir + total;

     }
     
     printf("Total biaya keseluruhan: %d",total_akhir);
     

     return 0;
}