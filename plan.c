#include "plan.h"
#include <stdio.h>

/*
 * MODULO: plan.c
 * RESPONSABILIDADE: Plano de limpeza com sensor de sujeira baseado em BFS em aneis.
 *
 * cleanEnviromentSmart -- executa a limpeza usando BFS por distancia Manhattan.
 * FLUXO DE CADA ITERACAO:
 *   1. [SENSOR LIGADO]   senseNearestDirt varre em aneis (1 passo, 2 passos, N passos)
 *      e retorna a sujeira mais proxima. Retorna NULL se o ambiente estiver limpo.
 *   2. [GESTAO DE BATERIA] Calcula custo total: dist(agente->alvo) + 1 + dist(alvo->base).
 *      Se custo >= MAX_BATTERY, encerra (inalcancavel). Se bateria <= custo, recarrega.
 *   3. [SENSOR DESLIGADO]  goTarget desloca o agente ate o alvo sem reativar o sensor.
 *      Sujeiras intermediarias sao ignoradas ate que o alvo atual seja limpo.
 *   4. clean() remove a sujeira no alvo e o ciclo reinicia.
 *   5. Ao final, o agente retorna ao carregador.
 *
 * ORIGEM:
 * - Implementacao inteiramente desenvolvida como solucao da atividade.
 * - O professor forneceu cleanEnviroment() (varredura cega, sem sensor), substituida
 *   aqui por cleanEnviromentSmart() com sensor BFS em aneis de distancia Manhattan.
 */
void cleanEnviromentSmart(cleaner *C, enviroment E)
{
    int ciclo = 1;

    while (1)
    {
        /* Cabecalho do ciclo atual com posicao e nivel de bateria */
        printf("\n========================================\n");
        printf("[ CICLO %d ]\n", ciclo++);
        printf("Posicao: (%d,%d) | Bateria: %d/%d\n",
               C->whereCleaner->row, C->whereCleaner->col,
               C->battery, MAX_BATTERY);

        /* Exibe o estado atual do ambiente */
        printSimulation(*C, E);

        /* SENSOR LIGADO: busca a sujeira mais proxima via BFS em aneis.
         * senseNearestDirt explora o ambiente camada por camada (distancia Manhattan).
         * Retorna ponteiro para o place sujo mais proximo, ou NULL se ambiente limpo.
         */
        place *alvo = senseNearestDirt(C, E);

        /* Nenhuma sujeira encontrada: ambiente limpo, encerra o loop */
        if (alvo == NULL)
        {
            printf("> SENSOR: Ambiente limpo. Encerrando.\n");
            break;
        }

        /*
         * Custo total da missao: dist(agente->alvo) + 1 (limpeza) + dist(alvo->base).
         * Garante que o agente nunca ficara sem bateria no meio do trajeto.
         */
        int distAlvo = abs(C->whereCleaner->row - alvo->row) + abs(C->whereCleaner->col - alvo->col);
        int distBase = abs(alvo->row - C->whereCharger->row) + abs(alvo->col - C->whereCharger->col);
        int custoTotal = distAlvo + 1 + distBase;

        /*
         * Se custoTotal >= MAX_BATTERY, bateria cheia nunca sera suficiente.
         * Encerra para evitar loop infinito (alvo fisicamente inalcancavel).
         */
        if (custoTotal >= MAX_BATTERY)
        {
            printf("> SENSOR: Alvo em (%d,%d) inalcancavel com bateria cheia "
                   "(custo=%d >= %d). Encerrando.\n",
                   alvo->row, alvo->col, custoTotal, MAX_BATTERY);
            break;
        }

        /*
         * Bateria insuficiente para esta missao: vai ao carregador e reinicia o loop.
         * O sensor sera reativado na proxima iteracao apos a recarga.
         */
        if (C->battery <= custoTotal)
        {
            printf("> SENSOR: Alvo travado em (%d,%d) | Distancia: %d passo(s)\n",
                   alvo->row, alvo->col, distAlvo);
            printf("> ACAO: Bateria insuficiente (%d <= custo %d). Indo recarregar...\n",
                   C->battery, custoTotal);
            charge(C, E);
            continue;
        }

        /* Informa alvo e executa deslocamento + limpeza */
        printf("> SENSOR: Alvo travado em (%d,%d) | Distancia: %d passo(s)\n",
               alvo->row, alvo->col, distAlvo);
        printf("> ACAO: Deslocando com sensor desligado e limpando...\n");

        /* SENSOR DESLIGADO: goTarget usa trajeto Manhattan (linhas depois colunas).
         * Outras sujeiras no caminho sao ignoradas ate que o alvo atual seja limpo.
         */
        goTarget(C, E, alvo);

        /* Limpa a sujeira no alvo (consome 1 de bateria) */
        clean(C);
    }

    /* Retorna ao carregador ao encerrar a simulacao */
    goTarget(C, E, C->whereCharger);
}
