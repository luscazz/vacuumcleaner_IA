#define _POSIX_C_SOURCE 200112L
#include "vacuum.h"
#include <time.h>
#include <stdio.h>
#include <unistd.h>

/*
 * MODULO: vacuum.c
 * RESPONSABILIDADE: Implementacao das funcoes do ambiente e do agente aspirador.
 * O ambiente e uma grade 2D de places, cada um com posicao (row, col) e estado de sujeira.
 * O agente usa vizinhanca-4, consumindo 1 de bateria por movimento e por limpeza.
 * Quando a bateria esta baixa, retorna a posicao [0][0] para recarregar.
 *
 * ORIGEM:
 * - Todas as funcoes (newEnviroment, delEnviroment, initEnviromentDirt, isNeighbor,
 *   getPlace, newCleaner, move, goTarget, charge, clean, printSimulation): base do professor.
 * - Modificacoes feitas: inicializacao de numRecharges=0 em newCleaner(),
 *   incremento numRecharges++ em charge(), define _POSIX_C_SOURCE para portabilidade.
 */

// FUNCOES DO AMBIENTE (enviroment)
/*
 * Aloca e inicializa um ambiente vazio de dimensoes h x w.
 * Todas as celulas comecam sem sujeira (dirt = false) com coordenadas (row, col) preenchidas.
 * RETORNO: Ambiente criado com grid alocado dinamicamente.
 */
enviroment newEnviroment(int h, int w)
{
    enviroment E;
    E.h = h;
    E.w = w;
    E.grid = malloc(E.h * sizeof(place *));
    if (E.grid != NULL)
    {
        for (int i = 0; i < h; i++)
        {
            E.grid[i] = malloc(E.w * sizeof(place));
            if (E.grid[i] != NULL)
                for (int j = 0; j < w; j++)
                {
                    E.grid[i][j].dirt = false;
                    E.grid[i][j].row = i;
                    E.grid[i][j].col = j;
                }
        }
    }
    return E;
}

/*
 * Libera toda a memoria alocada pelo ambiente (grid e suas linhas).
 * Deve ser chamada ao final da simulacao para evitar vazamento de memoria.
 */
void delEnviroment(enviroment *E)
{
    if (E != NULL)
    {
        for (int i = 0; i < E->h; i++)
        {
            free(E->grid[i]);
        }
        free(E->grid);
    }
}

/*
 * Distribui aleatoriamente numDirt marcas de sujeira pelo ambiente.
 * Nenhuma celula recebe mais de uma marca (garante unicidade por tentativa).
 * A semente do gerador e o instante atual (srand + time).
 */
void initEnviromentDirt(enviroment E, int numDirt)
{
    srand(time(NULL));
    while (numDirt > 0)
    {
        int i, j;
        i = rand() % E.h;
        j = rand() % E.w;
        if (!E.grid[i][j].dirt)
        {
            E.grid[i][j].dirt = true;
            numDirt--;
        }
    }
}

/*
 * Verifica se dois places sao vizinhos na vizinhanca-4 (cima, baixo, esq, dir).
 * RETORNO: true se diferem em exatamente 1 linha OU 1 coluna, false caso contrario.
 */
bool isNeighbor(place p, place q)
{
    /*
     * Vizinhanca-4: apenas movimentos horizontais e verticais sao validos.
     * Diagonais nao sao consideradas vizinhanca neste modelo.
     */
    if (p.row == q.row || p.col == q.col)
    {
        if (p.row == q.row + 1 || p.row == q.row - 1)
            return true;
        if (p.col == q.col + 1 || p.col == q.col - 1)
            return true;
    }
    return false;
}

/*
 * Retorna ponteiro para o place na posicao (i, j) do ambiente.
 */
place *getPlace(enviroment E, int i, int j)
{
    return &E.grid[i][j];
}

// FUNCOES DO AGENTE (cleaner)

/*
 * Cria e inicializa um novo agente posicionado em [0][0] com bateria cheia.
 * Carregador e posicao inicial ambos em grid[0][0]. numActions comeca em zero.
 */
cleaner newCleaner(enviroment E)
{
    cleaner C;
    C.battery = MAX_BATTERY;
    C.whereCharger = &E.grid[0][0];
    C.whereCleaner = &E.grid[0][0];
    C.numActions = 0;
    C.numRecharges = 0;    // campo adicionado ao struct cleaner
    return C;
}

/*
 * Desloca o agente para um place vizinho (vizinhanca-4).
 * Consome 1 de bateria e incrementa numActions a cada movimento realizado.
 * RETORNO: true se moveu com sucesso, false se target nao e vizinho ou bateria = 0.
 */
bool move(cleaner *C, enviroment E, place *target)
{
    (void)E; // parametro mantido na assinatura por compatibilidade com o modelo
    if (isNeighbor(*C->whereCleaner, *target) && C->battery > 0)
    {
        C->whereCleaner = target;
        C->battery--;
        C->numActions++;
        return true;
    }
    return false;
}

/*
 * Move o agente ate o place alvo usando trajeto Manhattan.
 * ESTRATEGIA: alinha linhas primeiro (vertical), depois colunas (horizontal).
 * Verifica bateria antes de iniciar: exige dist < battery (estritamente menor).
 * RETORNO: true se chegou ao alvo, false se bateria insuficiente para o trajeto.
 */
bool goTarget(cleaner *C, enviroment E, place *target)
{
    if (C->whereCleaner != target)
    {
        int dist_i = abs(C->whereCleaner->row - target->row);
        int dist_j = abs(C->whereCleaner->col - target->col);
        if (dist_i + dist_j < C->battery)
        {
            while (C->whereCleaner->row != target->row)
            {
                if (C->whereCleaner->row > target->row)
                    move(C, E, &E.grid[C->whereCleaner->row - 1][C->whereCleaner->col]);
                else
                    move(C, E, &E.grid[C->whereCleaner->row + 1][C->whereCleaner->col]);
            }
            while (C->whereCleaner->col != target->col)
            {
                if (C->whereCleaner->col > target->col)
                    move(C, E, &E.grid[C->whereCleaner->row][C->whereCleaner->col - 1]);
                else
                    move(C, E, &E.grid[C->whereCleaner->row][C->whereCleaner->col + 1]);
            }
        }
        else
        {
            printf("Bateria insuficiente! \n");
            return false;
        }
    }
    return true;
}

/*
 * Leva o agente ate o carregador [0][0] e restaura bateria para MAX_BATTERY.
 * Aguarda 1 segundo (sleep) simulando o tempo fisico de recarga.
 * RETORNO: true se recarregou com sucesso, false se nao alcancou o carregador.
 */
bool charge(cleaner *C, enviroment E)
{
    if (goTarget(C, E, C->whereCharger))
    {
        printf("Recarregando bateria... \n");
        sleep(1);
        C->battery = MAX_BATTERY;
        C->numRecharges++; // contabiliza a recarga
        return true;
    }
    return false;
}

/*
 * Limpa a sujeira na posicao atual do agente (dirt = false).
 * Consome 1 de bateria e incrementa numActions. Nao executa nada se local ja estiver limpo.
 */
void clean(cleaner *C)
{
    if (C->whereCleaner->dirt)
    {
        C->whereCleaner->dirt = false;
        C->battery--;
        C->numActions++;
    }
}

/*
 * Imprime o estado atual do ambiente no terminal e aguarda 1 segundo.
 * LEGENDA: 'o' = agente | 'C' = carregador | 'x' = sujeira | '-' = limpo
 */
void printSimulation(cleaner C, enviroment E)
{
    for (int i = 0; i < E.h; i++)
    {
        for (int j = 0; j < E.w; j++)
        {
            if (C.whereCleaner->row == i && C.whereCleaner->col == j)
            {
                printf("o");
            }
            else
            {
                if (C.whereCharger->row == i && C.whereCharger->col == j)
                {
                    printf("C");
                }
                else
                {
                    if (E.grid[i][j].dirt)
                        printf("x");
                    else
                        printf("-");
                }
            }
        }
        printf("\n");
    }
    printf("\n");
    sleep(1);
}
