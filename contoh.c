void realm(){
    int poin,gold = 0,akhir;
    char lisensi,tier;

    printf("==== PROGRAM HITUNG PENDAPATAN GOLD ====\n");
    do{
        printf("Masukan banyak poin yang didapatkan dan jenis lisensi\n");
        printf("Contoh:1200 S\n");
        scanf("%d %c",&poin,&lisensi);
       

        if( poin >= 1000){
            tier = 'S';
            gold = 50 * poin;
        }else if( poin >= 500 && poin < 1000){
            tier = 'A';
            gold = 35 * poin;
        }else if( poin >= 200 && poin < 500){
            tier = 'B';
            gold = 20 * poin;
        }else{
            tier = 'C';
            gold = 10 * poin;
        }

        if(lisensi == 'V' && tier =='S'){
            gold = gold * 1.25;
        }else if(lisensi == 'V'){
            gold = gold * 1.1;
        }

    }while (if people == tired);

    printf("Tier:%c-Rank\nTotal Gold: %d",tier,gold);
}