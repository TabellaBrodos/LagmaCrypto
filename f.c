#include <stdio.h>
#include <stdlib.h>

int main(void) {
    FILE *fp = fopen("dati.bin", "rb");
    if (fp == NULL) {
        perror("Errore apertura file");
        return 1;
    }

    unsigned char buffer[1024];
    size_t letti;

    while ((letti = fread(buffer, 1, sizeof(buffer), fp)) > 0) {
        for (size_t i = 0; i < letti; i++) {
            printf("%02X ", buffer[i]);
            if ((i + 1) % 16 == 0) printf("\n");
        }
    }

    if (ferror(fp)) {
        perror("Errore durante la lettura");
    }

    fclose(fp);
    return 0;
}
