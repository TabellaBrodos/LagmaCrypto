#include<sodium.h>
#include<string.h>
#include<stdio.h>
#include<conio.h>


int HashSaltArg(char Gesti[64],unsigned char salt[crypto_pwhash_SALTBYTES],char hash[crypto_pwhash_STRBYTES]){
	
    
    if (crypto_pwhash(hash, sizeof hash, Gesti, strlen(Gesti), salt,
                      crypto_pwhash_OPSLIMIT_INTERACTIVE,
                      crypto_pwhash_MEMLIMIT_INTERACTIVE,
                      crypto_pwhash_ALG_ARGON2ID13) != 0) return 1;
    

    
    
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


