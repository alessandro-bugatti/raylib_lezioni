# Input testuale da tastiera

Nelle lezioni precedenti abbiamo letto i tasti premuti uno alla volta, con
`IsKeyDown`, `IsKeyPressed` e `IsKeyReleased`. Questo è utile per i comandi,
ma per scrivere una parola o una frase serve un modo diverso.

Raylib fornisce `GetCharPressed()`, che restituisce il prossimo carattere
digitato dall'utente. Ogni chiamata restituisce un solo carattere e, quando
non ci sono altri caratteri in attesa, restituisce `0`. Per questo motivo va
chiamata in un ciclo:

```c++
int carattere = GetCharPressed();
while (carattere > 0)
{
    // usa il carattere
    carattere = GetCharPressed();
}
```

Il valore restituito è un codice Unicode (non un semplice `char`), quindi
funziona anche con lettere accentate come `à` o `è`. Per aggiungerlo a una
stringa `std::string` si può convertire in UTF-8 con `CodepointToUTF8()`.

## Una lettura simile a getline

In C++ la funzione `std::getline` legge una riga dalla tastiera e il
programma si ferma finché l'utente non preme INVIO. Con Raylib non esiste
una funzione già pronta che faccia la stessa cosa, perché la finestra deve
continuare ad aggiornarsi mentre si scrive.

Per ottenere un comportamento bloccante si crea una funzione che contiene un
proprio ciclo. Il ciclo non termina finché non viene premuto INVIO:

```c++
std::string leggiRiga(const char *domanda, int x, int y)
{
    std::string testo;

    while (!WindowShouldClose())
    {
        // legge i caratteri digitati (GetCharPressed)

        // legge i tasti premuti (GetKeyPressed): INVIO termina la funzione
        int tasto = GetKeyPressed();
        while (tasto > 0)
        {
            if (tasto == KEY_ENTER)
            {
                return testo;
            }
            // gestisce il backspace
            tasto = GetKeyPressed();
        }

        // disegna la domanda e il testo scritto finora
    }

    return testo;
}
```

Nel `main()` la chiamata a `leggiRiga()` si comporta come `std::getline`:
il codice successivo viene eseguito solo dopo che l'utente ha confermato.

```c++
std::string nome = leggiRiga("Come ti chiami?", 40, 60);
```

Durante l'attesa la finestra continua a essere disegnata, quindi il cursore
lampeggia e il programma risponde alla chiusura della finestra. Se l'utente
chiude la finestra prima di premere INVIO, la funzione restituisce il testo
scritto fino a quel momento.

## Cancellare i caratteri

Il tasto BACKSPACE non produce un carattere, quindi va letto tra i tasti premuti.
Anche INVIO viene letto così. Per questi tasti si usa `GetKeyPressed()`,
che restituisce il codice del tasto e lo rimuove dalla coda, invece di
`IsKeyPressed()`. `IsKeyPressed()` resta `true` per tutto il frame: se la
funzione venisse chiamata di nuovo nello stesso frame, leggerebbe ancora
l'INVIO precedente e terminerebbe subito.

Poiché un carattere accentato può occupare più di un byte nella stringa,
la cancellazione rimuove tutti i byte che compongono l'ultimo carattere:

```c++
do
{
    testo.pop_back();
} while (!testo.empty() && (testo.back() & 0xC0) == 0x80);
```

## Disegnare il testo

Il testo digitato viene disegnato con `DrawText()`, mentre `MeasureText()`
restituisce la larghezza in pixel della stringa. Questa misura serve a posizionare
il cursore subito dopo l'ultimo carattere.

Il cursore lampeggia perché il valore di `GetTime()` cambia nel tempo: con
`(int)(GetTime() * 2) % 2` si alterna tra due valori, uno per ogni mezzo secondo.

## Limite di lunghezza

Il testo viene limitato a un numero massimo di byte, definito dalla costante
`LUNGHEZZA_MASSIMA`. Senza questo controllo la stringa potrebbe crescere
oltre lo spazio disponibile nel riquadro.

## Chiamare leggiRiga nel loop principale

`leggiRiga()` contiene un proprio ciclo, quindi quando viene chiamata il
ciclo principale del programma si ferma finché l'utente non preme INVIO.
Se la chiamata è dentro il `while` principale, viene ripetuta a ogni giro:
dopo ogni INVIO il programma chiede di nuovo il testo. Per leggere il valore
una sola volta, la chiamata va fatta fuori dal ciclo o protetta da una variabile
che indica se è già stata eseguita.
