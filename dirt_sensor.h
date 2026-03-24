#ifndef DIRT_SENSOR_H
#define DIRT_SENSOR_H

#include "vacuum.h"

/*
 * MODULO: dirt_sensor.h
 * RESPONSABILIDADE: Sensor de sujeira baseado em BFS por aneis de distancia Manhattan.
 * Varre o ambiente a partir da posicao atual: primeiro vizinhos a 1 passo,
 * depois a 2 passos, depois a 3, e assim por diante.
 * O sensor desliga durante o deslocamento ate o alvo e reativa somente apos a limpeza.
 * ORIGEM: Modulo criado para implementar o sensor da atividade.
 */

/*
 * Localiza a sujeira mais proxima usando BFS em aneis de distancia Manhattan.
 * RETORNO: Ponteiro para o place sujo mais proximo, ou NULL se o ambiente estiver limpo.
 */
place *senseNearestDirt(cleaner *C, enviroment E);

#endif
