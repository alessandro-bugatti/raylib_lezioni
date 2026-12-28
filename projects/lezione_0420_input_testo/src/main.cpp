#include "raylib.h"
#include <string>

const int DIMENSIONE_TESTO = 20;
const int LUNGHEZZA_MASSIMA = 32;

// Mostra una domanda e attende che l'utente scriva una riga e prema INVIO,
// come getline. La funzione non ritorna finché INVIO non viene premuto.
// Se la finestra viene chiusa, restituisce la stringa letta fino a quel momento.
std::string leggiRiga(const char *domanda, int x, int y)
{
    std::string testo;

    while (!WindowShouldClose())
    {
        // Preleva tutti i caratteri ricevuti in questo frame (codifica Unicode)
        int carattere = GetCharPressed();
        while (carattere > 0)
        {
            if (testo.size() < LUNGHEZZA_MASSIMA)
            {
                int dimensione = 0;
                testo += CodepointToUTF8(carattere, &dimensione);
            }
            carattere = GetCharPressed();
        }

        // GetKeyPressed consuma la coda dei tasti premuti. IsKeyPressed, invece,
        // resta vero per tutto il frame e farebbe terminare subito anche la
        // chiamata successiva a leggiRiga
        int tasto = GetKeyPressed();
        while (tasto > 0)
        {
            if (tasto == KEY_ENTER || tasto == KEY_KP_ENTER)
            {
                return testo;
            }

            // Il carattere UTF-8 può occupare più byte: si cancellano tutti insieme
            if (tasto == KEY_BACKSPACE && !testo.empty())
            {
                do
                {
                    testo.pop_back();
                } while (!testo.empty() && (testo.back() & 0xC0) == 0x80);
            }

            tasto = GetKeyPressed();
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText(domanda, x, y, DIMENSIONE_TESTO, DARKGRAY);
        DrawRectangle(x, y + 40, 500, 40, LIGHTGRAY);
        DrawText(testo.c_str(), x + 10, y + 48, DIMENSIONE_TESTO, BLACK);

        // Cursore lampeggiante dopo l'ultimo carattere
        if ((int)(GetTime() * 2) % 2 == 0)
        {
            int larghezza = MeasureText(testo.c_str(), DIMENSIONE_TESTO);
            DrawText("_", x + 10 + larghezza, y + 48, DIMENSIONE_TESTO, BLACK);
        }

        DrawText("Scrivi e premi INVIO per confermare", x, y + 100, DIMENSIONE_TESTO, GRAY);

        EndDrawing();
    }

    return testo;
}

int main()
{
    const int larghezzaSchermo = 768;
    const int altezzaSchermo = 420;

    InitWindow(larghezzaSchermo, altezzaSchermo, "Input testuale da tastiera");
    SetTargetFPS(60);

    // Ogni chiamata blocca il programma fino alla conferma con INVIO
    std::string nome = leggiRiga("Come ti chiami?", 40, 60);
    std::string citta = leggiRiga("In quale città vivi?", 40, 200);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText(("Ciao " + nome + "!").c_str(), 40, 80, DIMENSIONE_TESTO * 2, DARKGREEN);
        DrawText(("Vivi a " + citta + ".").c_str(), 40, 200, DIMENSIONE_TESTO * 2, MAROON);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
