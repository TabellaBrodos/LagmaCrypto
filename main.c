#include "binario.h"
#include"hash.h"

#include<string.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include<sodium.h>
#include<conio.h>
#include"File.h"



/* stampe di controllo */
void StampaTabella(char Tab[8][8]){
	int i,j;
	for(i=0;i<8;i++){
		printf("  ");
		for(j=0;j<8;j++){
			printf("%c ", Tab[i][j]==0 ? '.' : Tab[i][j]);
		}
		printf("\n");
	}
}

/* dopo lo XOR molti byte non sono stampabili: li mostro in esadecimale */
void StampaEsadecimale(char Tab[8][8]){
	int i,j;
	for(i=0;i<8;i++){
		printf("  ");
		for(j=0;j<8;j++){
			printf("%02X ", (unsigned char)Tab[i][j]);
		}
		printf("\n");
	}
}

int main() {
	if (sodium_init() < 0) return 1;
	unsigned char salt[crypto_pwhash_SALTBYTES];
	FILE *f=fopen("dati.bin","wb");
	if(f==NULL){
		printf("Errore: apertura del file\n");
		return 1;
	}
	
	char Gesti[64];
	srand((unsigned int)time(NULL));
	char testo[65]={0};
	int trans[16][32]={0};
	printf("Scrivi una frase: ");
	fgets(testo,64,stdin);
	testo[strcspn(testo,"\n")]=0;
	
	
	printf("Hai scritto: %s\n",testo);
	
	
	char Tab[8][8];
	
	Tabella(Tab,testo);
	int i;
	printf("\n--- Tabella ---\n");
	StampaTabella(Tab);
	
	
		
    ControlloGesti(Gesti);
    printf("\n");
    
    ScriviIntestazione(f,Gesti,salt);
    fclose(f);
    f=fopen("dati.bin","rb");
    if(f==NULL) return 1;
	char hashFile[crypto_pwhash_STRBYTES] = {0};
	
    if(fread(hashFile,1,sizeof(hashFile),f)!=sizeof(hashFile)){
    	printf("\nErrore: lettura dell'hash dal file\n");
    	return 1;
	}
	unsigned char SaltFile[crypto_pwhash_SALTBYTES];
	if(fread(SaltFile,1,sizeof(SaltFile),f)!=sizeof(SaltFile)){
		printf("\nErrore: lettura del salt dal file\n");
		return 1;
	}
	memset(Gesti,0,sizeof(Gesti));
	ControlloGesti(Gesti);
    printf("\nGesto letto: ");
	for(i=0;i<strlen(Gesti);i++){
		printf("%c",Gesti[i]);
	}
	printf("\n");
	unsigned char key[96];
	if(crypto_pwhash_str_verify(hashFile,Gesti,strlen(Gesti))==0){
		if(HashSaltArg(Gesti,SaltFile,key)!=0) return 1;
		XOR(Tab,key);
		printf("\n--- Tabella cifrata (hex) ---\n");
		StampaEsadecimale(Tab);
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
		printf("\nPassword sbagliata\n");
	}
	
		Transform(trans,Tab);
	
	
    printf("\n--- Bit ---\n");
    for (int i = 0; i < 16; i++) {
        printf("  ");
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
