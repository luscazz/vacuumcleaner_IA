#ifndef PLAN_H
#define PLAN_H

#include "vacuum.h"
#include "dirt_sensor.h"

/*
 * ORIGEM: Declaracao criada; o professor declarava cleanEnviroment() (sem sensor).
 *
 * Executa a limpeza do ambiente com sensor de sujeira baseado em BFS em aneis.
 * FLUXO: sensor localiza sujeira mais proxima -> verifica bateria -> desloca ao alvo -> limpa.
 * O sensor fica desligado durante o trajeto e reativa somente apos limpar o alvo atual.
 * Gerencia bateria automaticamente: recarrega se insuficiente antes de cada missao.
 */
void cleanEnviromentSmart(cleaner *C, enviroment E);

#endif
