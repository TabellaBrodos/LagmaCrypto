#include "binario.h"
#include<string.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


void Binary(int n, int bit[8]) {
    int Array[] = {128, 64, 32, 16, 8, 4, 2, 1};
    
    for (int i = 0; i < 8; i++) {
        if (n >= Array[i]) {
            bit[i] = 1;
            n = n - Array[i];
        } else {
            bit[i] = 0;
        }
    }
}

void Tabella(char Tab[8][8],char testo[65]){
	
	char Caratteri[] = {'&', '#', '$', '-', '>', '<', '%', '@'};
	int i,j,cont =0;
	int len=strlen(testo);
	for(i=0;i<8;i++){
		for(j=0;j<8;j++){
		if(cont<len){
				Tab[i][j]=testo[cont];
			}
			else if(cont==len){
				Tab[i][j]='\0';
			}
			else{
				int ran=rand()%8;
				Tab[i][j]=Caratteri[ran];
			}
			cont++;
		}
	}
	    
		
	
	

}

void XOR(char Tab[8][8],unsigned char key[32]){
	int i,j;
	int pos=0;
	for(i=0;i<16;i++){
		for(j=0;j<32;j++){
			Tab[i][j] ^= key[(i*8+j)%32];
		}
	}
}


void Transform(int Trans[16][32],char Tab[8][8]){
	int i=0,j=0,cont=0,l = 0;
	for(i=0;i<8;i++){
		for(j=0;j<8;j++){
			int binary[8];
			Binary((unsigned char)Tab[i][j],binary);
			for(l=0;l<8;l++){
			   Trans[cont/32][cont%32]=binary[l];
			   cont++;	
			}
		}
		
	}
}
