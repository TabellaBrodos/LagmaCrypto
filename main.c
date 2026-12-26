#include "binario.h"
#include"hash.h"
#include<string.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include<sodium.h>
#include<conio.h>



int main() {
	if (sodium_init() < 0) return 1;
	unsigned char salt[crypto_pwhash_SALTBYTES];
	FILE *f=fopen("dati.bin","wb");
	if(f==NULL){
		printf("errore apertura");
		return;
	}
	
	char Gesti[64];
	srand((unsigned int)time(NULL));
	char testo[65]={0};
	int trans[16][32]={0};
	printf("Scrivi una frase:");
	fgets(testo,64,stdin);
	testo[strcspn(testo,"\n")]=0;
	
	
	printf("Hai scritto %s\n",testo);
	
	
	char Tab[8][8];
	
	Tabella(Tab,testo);
	int i,j;
	for(i=0;i<8;i++){
		for(j=0;j<8;j++){
			
			if(Tab[i][j]==0){
			printf(".");	
			}
			else{
			printf("%c",Tab[i][j]);	
			}
		
		}
			printf("\n");
	}
			Transform(trans,Tab);
	
	
    for (int i = 0; i < 16; i++) {
        for (int j = 0; j < 32; j++) {
            printf("%d", trans[i][j]);
            
            
            if ((j + 1) % 8 == 0) {
                printf(" ");
            }
        }
        printf("\n");
    }
    ControlloGesti(Gesti);
    for(i=0;i<strlen(Gesti);i++){
    	printf("%c",Gesti[i]);
    	
	}
	printf("\n");
    ScriviIntestazione(f,Gesti,salt);


	return 0;
}
