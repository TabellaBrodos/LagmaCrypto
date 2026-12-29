# LagmaCrypto

LagmaCrypto è un progetto sperimentale scritto in **C**: esplora l'idea di usare una password basata non soltanto sui caratteri digitati, ma anche sulla sequenza di tasti e cancellazioni compiute durante l'inserimento.

Il progetto utilizza [libsodium](https://libsodium.org) per le primitive crittografiche e [Argon2id](https://www.rfc-editor.org/rfc/rfc9106) per derivare una chiave dal gesto scelto.

> [!WARNING]
> **LagmaCrypto è ancora in sviluppo e non è adatto a proteggere dati reali.** La procedura di decifratura non è implementata e il formato e la gestione crittografica dei dati non sono ancora stati sottoposti a revisione o test di sicurezza indipendenti. Le stampe di debug mostrano inoltre informazioni intermedie a schermo.

## Idea del progetto

Una password tradizionale considera soltanto il testo finale. LagmaCrypto vuole considerare anche il modo in cui quel testo viene scritto: per esempio, digitare una parola direttamente oppure scrivere caratteri aggiuntivi e poi cancellarli produce gesti differenti.

Il gesto viene acquisito durante l'esecuzione e non viene salvato in chiaro nel file. Il programma salva una rappresentazione hash del gesto per poterlo verificare in un'esecuzione successiva e usa Argon2id per derivare il materiale crittografico.

## Stato attuale

Nel codice presente nel branch `main` sono implementati questi passaggi:

- [x] Lettura di una frase da tastiera (fino a 63 caratteri).
- [x] Inserimento della frase in una matrice di 8×8 caratteri.
- [x] Riempimento delle celle rimanenti con caratteri casuali.
- [x] Acquisizione del gesto tramite `_getch()` (`conio.h`).
- [x] Calcolo e salvataggio dell'hash del gesto con `crypto_pwhash_str()`.
- [x] Generazione e salvataggio di un salt per la derivazione della chiave.
- [x] Verifica del gesto inserito con `crypto_pwhash_str_verify()`.
- [x] Derivazione di 96 byte tramite Argon2id (`crypto_pwhash()`).
- [x] XOR della matrice con i primi 64 byte della chiave derivata.
- [x] Calcolo di un tag di autenticazione con `crypto_auth()`, usando gli ultimi 32 byte come chiave.
- [x] Scrittura della matrice trasformata e del tag in `dati.bin`.
- [ ] Lettura e verifica del tag durante una procedura di decifratura.
- [ ] Decifratura e ricostruzione del testo originale.
- [ ] Gestione completa degli errori e dei casi limite.
- [ ] Test automatici e revisione del protocollo.

Questa lista descrive ciò che il sorgente esegue: non equivale a una certificazione della correttezza o della sicurezza della cifratura.

## Flusso del programma

1. Inizializza libsodium.
2. Chiede una frase e la dispone nella matrice 8×8; le celle non occupate vengono riempite con simboli casuali.
3. Acquisisce il gesto tramite tastiera.
4. Crea `dati.bin` e scrive l'hash del gesto e il salt.
5. Riapre il file, richiede il gesto e ne verifica l'hash.
6. Se la verifica riesce, deriva una chiave di 96 byte con Argon2id.
7. Applica XOR ai 64 byte della matrice, calcola il tag di autenticazione e aggiunge entrambi al file.
8. Stampa alcune rappresentazioni intermedie a scopo di debug.

## Formato attuale di `dati.bin`

Il programma scrive i dati in quest'ordine:

| Campo | Dimensione | Descrizione |
|---|---:|---|
| Hash del gesto | `crypto_pwhash_STRBYTES` | Stringa prodotta da libsodium per verificare il gesto |
| Salt | `crypto_pwhash_SALTBYTES` | Salt casuale usato per derivare la chiave |
| Matrice trasformata | 64 byte | Contenuto della matrice dopo l'operazione XOR |
| Tag | `crypto_auth_BYTES` | Tag calcolato sul contenuto trasformato |

Le dimensioni indicate dalle costanti dipendono dalla versione di libsodium utilizzata. Il formato è provvisorio: non è ancora presente una funzione che legga il contenuto cifrato, verifichi il tag e ripristini il testo.

## Struttura dei file

| File | Ruolo |
|---|---|
| `main.c` | Flusso principale, inizializzazione, lettura/scrittura e stampe di debug |
| `binario.c`, `binario.h` | Matrice 8×8, conversione in bit, operazione XOR |
| `Hash.c`, `hash.h` | Acquisizione del gesto e derivazione della chiave con Argon2id |
| `File.c`, `File.h` | Scrittura dell'hash del gesto e del salt |
| `f.c` | Piccolo programma separato per visualizzare il contenuto di `dati.bin` in esadecimale; non fa parte del target principale |
| `Datato/` | Codice e prove precedenti |
| `Criptography.dev`, `Criptography.layout` | File del progetto Dev-C++ |
| `Makefile.win` | Regole di compilazione per l'ambiente Windows configurato |

## Requisiti

La configurazione del progetto presente nel repository è orientata a **Windows** e utilizza:

- Embarcadero Dev-C++ 6.3 a 64 bit / toolchain MinGW GCC;
- [libsodium](https://libsodium.org), con header e librerie disponibili al compilatore;
- `conio.h`, usato per leggere il gesto con `_getch()`.

## Compilazione

Il progetto include `Criptography.dev` e `Makefile.win`, configurati per l'ambiente Windows usato durante lo sviluppo.

Il Makefile fa riferimento ai percorsi:

- Dev-C++: `C:/Program Files (x86)/Embarcadero/Dev-Cpp/`
- libsodium: `C:/libsodium-win64/`

Se installi le dipendenze in percorsi differenti, aggiorna le variabili `INCS` e `LIBS` in `Makefile.win`.

Con la toolchain configurata, apri `Criptography.dev` in Dev-C++ e compila il progetto. La libreria dinamica di libsodium deve inoltre essere raggiungibile dall'eseguibile a runtime; nel repository è presente `libsodium-26.dll`.

## Limitazioni note

- Il programma è legato a Windows a causa di `conio.h` e `_getch()`.
- L'acquisizione del gesto è una lettura di caratteri da console: non è ancora un sistema multipiattaforma di tracciamento degli eventi di tastiera.
- La matrice e il gesto vengono gestiti in memoria e alcune informazioni vengono stampate per debug.
- Il programma non implementa ancora la decifratura né la verifica del tag in lettura.
- L'uso di XOR con una chiave derivata non costituisce, da solo, uno schema di cifratura completo.
- Il protocollo, la gestione dei salt, i controlli degli input e la gestione degli errori richiedono ulteriori verifiche.

## Prossimi obiettivi

1. Implementare la lettura del file e la verifica del tag prima di qualsiasi decifratura.
2. Implementare la decifratura e il recupero del testo originale.
3. Definire e documentare un formato del file stabile e versionato.
4. Rivedere il progetto crittografico usando primitive di cifratura autenticate standard, evitando di considerare XOR e autenticazione separata come uno schema definitivo.
5. Separare le funzioni di debug dal normale funzionamento.
6. Aggiungere test per input vuoti, input lunghi, gesti errati, file incompleti e dati alterati.

## Licenza

Il progetto è distribuito con licenza [MIT](LICENSE).
