#include <stdio.h>

int nomor = 3;

void tes(){
    switch (nomor){
        case 3:
            printf("nice");
            break;
        case 4:
            printf("work");
            break;
        default:
        printf("good");
    }
}
int main(){
    
    tes();
    return 0;

}