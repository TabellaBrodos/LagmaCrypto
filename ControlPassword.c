#include<sodium.h>
#include<string.h>
#include<stdio.h>
#include<conio.h>


int HashSaltArg(char pwd[100]){
	unsigned char salt[crypto_pwhash_SALTBYTES];
    randombytes_buf(salt, sizeof salt);
    unsigned char key[32];
    if (crypto_pwhash(key, sizeof key, pwd, strlen(pwd), salt,
                      crypto_pwhash_OPSLIMIT_INTERACTIVE,
                      crypto_pwhash_MEMLIMIT_INTERACTIVE,
                      crypto_pwhash_ALG_ARGON2ID13) != 0) return 1;

    for (int i = 0; i < 32; i++){
    printf("%02x", key[i]);
    
	}
    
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


