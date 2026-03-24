#include "dirt_sensor.h"
#include <stdlib.h>
#include <string.h>

/*
 * MODULO: dirt_sensor.c
 * RESPONSABILIDADE: Implementacao do sensor de sujeira usando BFS em aneis de distancia.
 * Explora o ambiente em camadas (aneis de distancia Manhattan):
 *   - Anel 1: os 4 vizinhos diretos (dist == 1)
 *   - Anel 2: lugares a 2 movimentos de distancia
 *   - Anel N: lugares a N movimentos de distancia
 * A busca para ao encontrar a primeira sujeira, garantindo que seja a mais proxima.
 * O sensor fica desligado durante o deslocamento (goTarget) e so reativa apos limpar o alvo.
 *
 * ORIGEM: Modulo inteiramente desenvolvido. Nao havia implementacao
 * equivalente no codigo base do professor.
 */

// Posicao usada internamente na fila de BFS
typedef struct
{
    int row, col;
} Pos;

/*
 * Localiza a sujeira mais proxima do agente usando BFS em aneis de distancia Manhattan.
 * Explora o ambiente camada por camada: vizinhos diretos primeiro, depois os mais distantes.
 * RETORNO: Ponteiro para o place sujo mais proximo, ou NULL se o ambiente estiver limpo.
 */
place *senseNearestDirt(cleaner *C, enviroment E)
{
    /* Matriz de visitados como VLA C99 (alocada na stack, liberada ao sair da funcao) */
    bool visited[E.h][E.w];
    memset(visited, false, E.h * E.w * sizeof(bool));

    /* Fila para BFS -- capacidade maxima = total de celulas */
    Pos *fila = malloc(E.h * E.w * sizeof(Pos));
    if (!fila)
        return NULL;

    int frente = 0, tras = 0;

    /* Inicia a busca na posicao atual do agente */
    int linhaInicial = C->whereCleaner->row;
    int colInicial = C->whereCleaner->col;
    visited[linhaInicial][colInicial] = true;
    fila[tras++] = (Pos){linhaInicial, colInicial};

    /* Deslocamentos para os 4 vizinhos (cima, baixo, esquerda, direita) */
    int dLinha[] = {-1, 1, 0, 0};
    int dCol[] = {0, 0, -1, 1};

    place *alvo = NULL;

    while (frente < tras)
    {
        Pos cur = fila[frente++];

        /* Se este lugar tem sujeira, encontramos o alvo mais proximo */
        if (E.grid[cur.row][cur.col].dirt)
        {
            alvo = &E.grid[cur.row][cur.col];
            break;
        }

        /* Expande para os vizinhos nao visitados */
        for (int d = 0; d < 4; d++)
        {
            int nr = cur.row + dLinha[d];
            int nc = cur.col + dCol[d];
            if (nr >= 0 && nr < E.h && nc >= 0 && nc < E.w && !visited[nr][nc])
            {
                visited[nr][nc] = true;
                fila[tras++] = (Pos){nr, nc};
            }
        }
    }

    free(fila);
    return alvo;
}
