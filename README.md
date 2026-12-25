# LagmaCrypto

Progetto in C, nato per imparare, per proteggere un testo con una **password "con gesto"** e un algoritmo di cifratura fatto da me.

> ⚠️ **In sviluppo.** La cifratura non è ancora completa: non usarlo per proteggere dati veri.

## L'idea

La password non è solo il testo finale, ma **tutto quello che si fa per scriverlo**: lettere, cancellazioni e frecce. Scrivere `giovanni` è diverso da scrivere `giovanniyuta` e poi cancellare `yuta`, anche se il risultato a schermo sarebbe lo stesso.

L'obiettivo è ricavare da quel gesto, con Argon2, la chiave che cifra il file. La chiave e il gesto non vengono mai salvati.

## Cosa fa adesso

1. Chiede una frase (massimo 63 caratteri).
2. La mette in una tabella 8×8 e riempie lo spazio rimasto con simboli casuali (`& # $ - > < % @`).
3. Converte la tabella in bit (matrice 16×32) e la stampa.
4. Legge il gesto, tasto per tasto, e lo mostra a schermo (solo per le prove).

## Stato del progetto

- [x] Tabella 8×8 con riempimento casuale
- [x] Conversione in binario
- [x] Lettura del gesto con `_getch()`
- [ ] Chiave dal gesto con Argon2 (funzione scritta in `ControlPassword.c`, non ancora usata da `main.c`)
- [ ] XOR tra i bit e la chiave (`XOR()` è ancora vuota)
- [ ] Salvataggio su file di hash, salt e dati cifrati (`File.c` è una bozza)
- [ ] Decifratura
- [ ] Messaggio "gesto sbagliato"
- [ ] Gesto d'emergenza

Formato previsto del file cifrato:

```
[ hash del gesto ][ salt della chiave ][ dati cifrati ]
```

## File

| File | Contenuto |
|---|---|
| `main.c` | Programma principale |
| `binario.c`, `binario.h` | Tabella, conversione in binario, XOR |
| `ControlPassword.c`, `hash.h` | Lettura del gesto e Argon2 |
| `File.c` | Bozza della scrittura su file |
| `Datato/` | Vecchie prove |

## Come compilarlo

Serve Windows (il programma usa `conio.h`), con [Dev-C++](https://www.embarcadero.com/free-tools/dev-cpp) 6.3 a 64 bit e [libsodium](https://libsodium.org).

1. Estrai libsodium in `C:\libsodium-win64`.
2. Apri `Criptography.dev` con Dev-C++.
3. Compila ed esegui. `libsodium-26.dll` deve stare nella stessa cartella dell'eseguibile.

## Licenza

[MIT](LICENSE)
