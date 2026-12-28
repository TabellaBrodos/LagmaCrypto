#ifndef FILE_H
#define FILE_H

int ScriviIntestazione(FILE *f,char Gesti[64],unsigned char salt[crypto_pwhash_SALTBYTES]);
#endif