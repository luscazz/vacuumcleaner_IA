#include "vacuum.h"
#include "plan.h"
#include <stdio.h>

/*
 * MODULO: main.c
 * RESPONSABILIDADE: Ponto de entrada da simulacao do aspirador inteligente.
 * Le dimensoes do ambiente e quantidade de sujeira, inicializa ambiente e agente,
 * executa a limpeza com sensor BFS em aneis e exibe o total de acoes realizadas.
 *
 * ORIGEM:
 * - Estrutura base fornecida pelo professor: leitura de dimensoes, inicializacao do
 *   ambiente e do agente, chamada da funcao de limpeza, exibicao do total de acoes.
 * - Modificacoes feitas: validacao das entradas (h, w, numDirt), verificacao do
 *   retorno de scanf (rejeita entrada nao numerica), substituicao de cleanEnviroment
 *   por cleanEnviromentSmart, relatorio final com recargas e bateria.
 */
int main()
{

    printf("\nAspirador Robo modelo B45| Bateria: %d | Alcance max: 21 cel | Grade acessivel: h+w <= 23\n", MAX_BATTERY);
    int h, w, numDirt;
    printf("Digite as dimensoes do ambiente (linhas e colunas): ");
    if (scanf("%d %d", &h, &w) != 2)
    {
        printf("Erro: entrada invalida. Informe dois inteiros.\n");
        return 1;
    }
    if (h <= 0 || w <= 0)
    {
        printf("Erro: dimensoes devem ser maiores que zero.\n");
        return 1;
    }
    printf("Digite a quantidade de sujeira (sera distribuida aleatoriamente no ambiente): ");
    if (scanf("%d", &numDirt) != 1)
    {
        printf("Erro: entrada invalida. Informe um inteiro.\n");
        return 1;
    }
    if (numDirt < 0 || numDirt > h * w)
    {
        printf("Erro: quantidade de sujeira deve ser entre 0 e %d (total de celulas).\n", h * w);
        return 1;
    }
    printf("Iniciando simulacao com ambiente %dx%d e %d sujeira(s) em posicoes aleatorias...\n\n", h, w, numDirt);

    // Inicializa o ambiente e distribui a sujeira aleatoriamente
    enviroment E = newEnviroment(h, w);
    initEnviromentDirt(E, numDirt);

    // Inicializa o agente na posicao [0][0] com bateria cheia
    cleaner C = newCleaner(E);

    // Executa a limpeza com sensor inteligente (BFS em aneis de distancia)
    cleanEnviromentSmart(&C, E);

    // Relatorio final da simulacao
    printf("\n========================================\n");
    printf("           RELATORIO FINAL              \n");
    printf("========================================\n");
    printf("Acoes executadas:    %d\n", C.numActions);
    printf("Recargas realizadas: %d\n", C.numRecharges);
    printf("Bateria restante:    %d/%d\n", C.battery, MAX_BATTERY);
    printf("========================================\n");
    delEnviroment(&E);
    return 0;
}
