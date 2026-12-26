#include<stdio.h>
#include<sodium.h>
#include<string.h>



int ScriviIntestazione(FILE *f,char Gesti[64],unsigned char salt[crypto_pwhash_SALTBYTES]){
	char hash[crypto_pwhash_STRBYTES] = {0};
	 if (crypto_pwhash_str(hash, Gesti, strlen(Gesti),
                          crypto_pwhash_OPSLIMIT_INTERACTIVE,
                          crypto_pwhash_MEMLIMIT_INTERACTIVE) != 0) return 1;
     randombytes_buf(salt, crypto_pwhash_SALTBYTES);
    if (fwrite(hash, 1, sizeof hash, f) != sizeof hash) return 1;
    if (fwrite(salt, 1, crypto_pwhash_SALTBYTES, f) != crypto_pwhash_SALTBYTES) return 1;
    return 0;
}