#include <stdio.h>

char genre (char jenisGenre []) {
   
    char jenisGenre [] ;
    int n ;
    scanf ("%d", &n);
    for ( int i = 0; i < n; i++ ){
        printf ("Nama Genre ke-%d = ", i);
        scanf ("%d\n", &n[i]);
    }
}

// char 

int main (){

    char D [] = {'C','D','H','J','J','K','G'};
    int J[] ={1,2,3,44,2};
    int N = sizeof(D)/sizeof(D[0]); //panjang array

    genre(D);

}