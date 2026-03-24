#ifndef VACUUM_H
#define VACUUM_H

#include <stdbool.h>
#include <stdlib.h>

/*
 * MODULO: vacuum.h
 * RESPONSABILIDADE: Definicoes de tipos e declaracoes das funcoes do ambiente e do agente.
 * MAX_BATTERY define a carga maxima da bateria, limitando o alcance sem recarga.
 *
 * ALCANCE MAXIMO DO AGENTE:
 * O agente nunca parte para uma missao se o custo total (ida + limpeza + volta) >= MAX_BATTERY.
 * Custo de uma missao (agente no carregador [0][0], alvo a D passos Manhattan):
 *   custo = D + 1 (limpeza) + D = 2D + 1
 * Para ser alcancavel: 2D + 1 < 45 -> D < 22 -> distancia maxima = 21 celulas Manhattan.
 * Para que toda a grade seja limpa: (h-1) + (w-1) <= 21, ou seja, h + w <= 23.
 * Exemplos de tamanhos completamente alcancaveis: 5x5, 10x10, 11x12, 5x18.
 * Para grades maiores, celulas no canto oposto ao carregador serao descartadas.
 *
 * ORIGEM:
 * - Structs place e enviroment, declaracoes de todas as funcoes: base fornecida pelo professor.
 * - Struct cleaner: base do professor; campo `numRecharges` adicionado.
 * - Bloco de documentacao (ALCANCE MAXIMO, exemplos): elaborado.
 */

#define MAX_BATTERY 45

//Representa uma celula da grade do ambiente.
typedef struct
{
    int row, col; // indices da celula na grade (linha e coluna)
    bool dirt;    // true se contem sujeira, false se limpa
} place;


//Representa o ambiente como uma grade bidimensional de places (grid[h][w]).
typedef struct
{
    int h, w;     // dimensoes da grade (altura e largura)
    place **grid; // matriz de places alocada dinamicamente
} enviroment;

// FUNCOES DO AMBIENTE
enviroment newEnviroment(int h, int w);          // Cria e inicializa ambiente vazio h x w
void delEnviroment(enviroment *E);               // Libera a memoria do ambiente
void initEnviromentDirt(enviroment E, int numDirt); // Distribui sujeira aleatoriamente no ambiente
bool isNeighbor(place p, place q);               // Verifica vizinhanca-4 entre dois places
place *getPlace(enviroment E, int i, int j);     // Retorna ponteiro para place em (i, j)

//Representa o agente aspirador com suas propriedades de estado e navegacao.
typedef struct
{
    place *whereCleaner; // posicao atual do agente na grade
    place *whereCharger; // posicao do carregador (fixo em [0][0])
    int battery;         // nivel atual da bateria (reduz a cada move e clean)
    int numActions;      // total de acoes realizadas (moves + cleans)
    int numRecharges;    // total de vezes que o agente recarregou a bateria
} cleaner;

// FUNCOES DO AGENTE
cleaner newCleaner(enviroment);                          // Cria agente em [0][0] com bateria cheia
bool move(cleaner *C, enviroment E, place *p);           // Move para place vizinho (consome 1 de bateria)
bool goTarget(cleaner *C, enviroment E, place *target);  // Trajeto Manhattan ate o alvo
bool charge(cleaner *C, enviroment E);                   // Vai ao carregador e restaura bateria
void clean(cleaner *C);                                  // Limpa sujeira na posicao atual
void printSimulation(cleaner C, enviroment E);           // Imprime grade: o=agente C=carregador x=sujeira -=limpo

#endif
