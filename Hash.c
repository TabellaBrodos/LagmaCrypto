#include<sodium.h>
#include<string.h>
#include<stdio.h>
#include<conio.h>


int HashSaltArg(char Gesti[64],unsigned char salt[crypto_pwhash_SALTBYTES],unsigned char key[32]){
	
    
    if (crypto_pwhash(key, 32, Gesti, strlen(Gesti), salt,
                      crypto_pwhash_OPSLIMIT_INTERACTIVE,
                      crypto_pwhash_MEMLIMIT_INTERACTIVE,
                      crypto_pwhash_ALG_ARGON2ID13) != 0) return 1;
    

    return 0;
    
}


void ControlloGesti(char Gesti[64]){
	char c;
	int n=0;
	printf("Inserisci il gesto giusto:");
	while(((c=_getch())!='\r') && n<63){
		Gesti[n]=c;
		n++;
	}
	Gesti[n]='\0';
	
}


