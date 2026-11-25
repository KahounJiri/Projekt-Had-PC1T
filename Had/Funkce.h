#pragma once
enum smer {
    NAHORU = 'w',
    DOLU = 's',
    DOLEVA = 'a',
    DOPRAVA = 'd'
};             //mapovani klavesnice
typedef struct {
    int x;
    int y;
} souradnice; //zadefinovani souradnic pro hada i pro jidlo

typedef struct {
    char jmeno[30];
    int skore;
} tabulka; //zadefinovani zaznamu pro tabulku

souradnice noveJidlo(souradnice had[], int delka);
void plocha(souradnice had[], int delka, souradnice jidlo, int skore);
void noveTop10(const char* soubor, tabulka novyHrac);
