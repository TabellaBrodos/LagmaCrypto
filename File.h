#ifndef FILE.H
#define FILE.H

int ScriviIntestazione(FILE *f,char Gesti[64],unsigned char salt[crypto_pwhash_SALTBYTES]);
#endif