# LagmaCrypto

Progetto in C, nato per imparare, per proteggere un testo con una **password "con gesto"** e un algoritmo di cifratura fatto da me.

> ⚠️ **In sviluppo.** La cifratura non è ancora completa: non usarlo per proteggere dati veri.

## L'idea

La password non è solo il testo finale, ma **tutto quello che si fa per scriverlo**: lettere, cancellazioni e frecce. Scrivere `giovanni` è diverso da scrivere `giovanniyuta` e poi cancellare `yuta`, anche se il risultato sarebbe lo stesso.

L'obiettivo è controllare il gesto con un hash e ricavare da quel gesto, con Argon2, la chiave che cifra i dati. Il gesto e la chiave non vengono salvati.

## Cosa fa il codice

1. Chiede una frase.
2. La mette in una tabella 8×8, riempie lo spazio rimasto con simboli casuali (`& # $ - > < % @`) e la converte in bit (matrice 16×32).
3. Chiede il gesto e scrive in `dati.bin` l'hash del gesto e un salt.
4. Rilegge il file, chiede di nuovo il gesto e lo controlla.

Per le prove, frase, tabella, bit e gesto vengono mostrati a schermo.

## Stato del progetto

- [x] Tabella 8×8 con riempimento casuale
- [x] Conversione in binario
- [x] Lettura del gesto con `_getch()`
- [x] Scrittura di hash e salt nell'intestazione del file
- [x] Lettura dell'intestazione e controllo del gesto (da compilare e provare)
- [ ] Chiave dal gesto con Argon2 (`HashSaltArg` in `Hash.c` è una bozza)
- [ ] XOR tra i bit e la chiave (`XOR()` è ancora vuota)
- [ ] Salvataggio dei dati cifrati
- [ ] Decifratura
- [ ] Gesto d'emergenza

## Formato del file

```
[ hash del gesto: 128 byte ][ salt della chiave: 16 byte ][ dati cifrati (da fare) ]
```

## File

| File | Contenuto |
|---|---|
| `main.c` | Programma principale |
| `binario.c`, `binario.h` | Tabella, conversione in binario, XOR |
| `Hash.c`, `hash.h` | Lettura del gesto e Argon2 |
| `File.c`, `File.h` | Scrittura dell'intestazione |
| `Datato/` | Vecchie prove |

## Come compilarlo

Serve Windows (il programma usa `conio.h`), con [Dev-C++](https://www.embarcadero.com/free-tools/dev-cpp) 6.3 a 64 bit e [libsodium](https://libsodium.org).

1. Estrai libsodium in `C:\libsodium-win64`.
2. Apri `Criptography.dev` con Dev-C++.
3. Compila ed esegui. `libsodium-26.dll` deve stare nella stessa cartella dell'eseguibile.

## Licenza

[MIT](LICENSE)