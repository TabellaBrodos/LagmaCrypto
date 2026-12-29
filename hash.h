#ifndef HASH_H
#define HASH_H

#include <sodium.h>

int HashSaltArg(char Gesti[64],unsigned char salt[crypto_pwhash_SALTBYTES],unsigned char key[32]);
void ControlloGesti(char Gesti[64]);
#endif