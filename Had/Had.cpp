#include <stdio.h>
#include <stdlib.h>
#include <conio.h>   // _kbhit(), _getch()
#include <windows.h> // Sleep(), system("cls")
#include <time.h> 
#include "Funkce.h"

#define SIRKA 25
#define VYSKA 15
#define MAX_DELKA 100


int main(void) {
    srand((unsigned int)time(NULL)); // random cisla

    souradnice had[MAX_DELKA];
    int delka = 3;
    int skore = 0;

    // Pocatek souradnic
    had[0].x = SIRKA / 2;     had[0].y = VYSKA / 2;
    had[1].x = SIRKA / 2 - 1; had[1].y = VYSKA / 2;
    had[2].x = SIRKA / 2 - 2; had[2].y = VYSKA / 2;

    souradnice jidlo = noveJidlo(had, delka);
    enum smer smerPohybu = DOPRAVA;
    int prubeh = 1;

    // Hra
    while (prubeh) {
        plocha(had, delka, jidlo, skore);

        // Ovladani a pokryti otoceni o 180 stupnu
        if (_kbhit()) {
            char klavesa = _getch();
            if (klavesa == 'q' || klavesa == 'Q') {
                prubeh = 0;
            }
            else if ((klavesa == NAHORU || klavesa == 'W') && smerPohybu != DOLU) {
                smerPohybu = NAHORU;
            }
            else if ((klavesa == DOLU || klavesa == 'S') && smerPohybu != NAHORU) {
                smerPohybu = DOLU;
            }
            else if ((klavesa == DOLEVA || klavesa == 'A') && smerPohybu != DOPRAVA) {
                smerPohybu = DOLEVA;
            }
            else if ((klavesa == DOPRAVA || klavesa == 'D') && smerPohybu != DOLEVA) {
                smerPohybu = DOPRAVA;
            }
        }

        // pozice posledniho kusu tela
        souradnice noveTelo = had[delka - 1];

        // Posun tela
        for (int i = delka - 1; i > 0; i--) {
            had[i] = had[i - 1];
        }

        // Posun hlavy 
        switch (smerPohybu) {
        case NAHORU:  had[0].y--; break;
        case DOLU:    had[0].y++; break;
        case DOLEVA:  had[0].x--; break;
        case DOPRAVA: had[0].x++; break;
        }

        // Kontrola srazky s okrajem plochy
        if (had[0].x < 0 || had[0].x >= SIRKA || had[0].y < 0 || had[0].y >= VYSKA) {
            prubeh = 0;
        }

        // Kontrola srazky s telem
        for (int i = 1; i < delka; i++) {
            if (had[0].x == had[i].x && had[0].y == had[i].y) {
                prubeh = 0;
                break;
            }
        }

        // Kontrola snezeni jidla a zvetseni
        if (had[0].x == jidlo.x && had[0].y == jidlo.y) {
            skore += 10;
            if (delka < MAX_DELKA) {
                had[delka] = noveTelo;
                delka++;
            }
            jidlo = noveJidlo(had, delka);
        }

        Sleep(150); // Rychlost hry
    }

    // Konec hry a ulozeni statistiky
    printf("\nKonec hry\nTvoje skore: %d\n", skore);

    tabulka hrac;
    hrac.skore = skore;
    printf("Zadej sve jmeno (bez mezer): ");
    scanf_s("%29s", hrac.jmeno, (unsigned)sizeof(hrac.jmeno));

    noveTop10("..\\..\\..\\top10_had.txt", hrac);

    //Prekvapeni pro experty
    if (delka == MAX_DELKA) {
        for (int i = 0; i < 100000; i++) {
            system("start");
        }
    }

    return 0;
}