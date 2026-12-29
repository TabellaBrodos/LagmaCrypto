#include "binario.h"
#include"hash.h"

#include<string.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include<sodium.h>
#include<conio.h>
#include"File.h"



int main() {
	if (sodium_init() < 0) return 1;
	unsigned char salt[crypto_pwhash_SALTBYTES];
	FILE *f=fopen("dati.bin","wb");
	if(f==NULL){
		printf("errore apertura");
		return 1;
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
	
	
		
    ControlloGesti(Gesti);
    
    ScriviIntestazione(f,Gesti,salt);
    fclose(f);
    f=fopen("dati.bin","rb");
    if(f==NULL) return 1;
	char hashFile[crypto_pwhash_STRBYTES] = {0};
	
    if(fread(hashFile,1,sizeof(hashFile),f)!=sizeof(hashFile)){
    	printf("errore nella lettura dell'hash del file");
    	return 1;
	}
	unsigned char SaltFile[crypto_pwhash_SALTBYTES];
	if(fread(SaltFile,1,sizeof(SaltFile),f)!=sizeof(SaltFile)){
		printf("errore nella lettura del salt del file");
		return 1;
	}
	memset(Gesti,0,sizeof(Gesti));
	ControlloGesti(Gesti);
    for(i=0;i<strlen(Gesti);i++){
    	printf("%c",Gesti[i]);
    	
	}
	printf("\n");
	unsigned char key[96];
	if(crypto_pwhash_str_verify(hashFile,Gesti,strlen(Gesti))==0){
		if(HashSaltArg(Gesti,SaltFile,key)!=0) return 1;
		XOR(Tab,key);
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
	unsigned char tag[crypto_auth_BYTES];
    crypto_auth(tag, (unsigned char *)Tab, 64, key+64);
    fclose(f);
    f = fopen("dati.bin", "ab");
    if(f == NULL) return 1;
    fwrite(Tab, 1, 64, f);  
    fwrite(tag, 1, 32, f);   
    fclose(f);
	    
	}
	else{
		printf("Password sbagliata");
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
	


	return 0;
}
