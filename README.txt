================================================================================
  SISTEMA AUTONOMO DE LIMPEZA COM INTELIGENCIA ARTIFICIAL
  SIMULACAO DO ASPIRADOR ROBO MODELO B45
  NOME: Lucas Ienne Gnaccarini Thomazeski

================================================================================

#O QUE O PROGRAMA FAZ
    Simulacao de um aspirador robo autonomo em uma grade bidimensional:
    -O agente e posicionado em [0][0] (onde fica o carregador)
    -Sujeira e distribuida aleatoriamente pelo ambiente
    -Sensor de sujeira baseado em BFS por aneis de distancia Manhattan
    -O sensor localiza a sujeira mais proxima camada por camada
    -Gestao automatica de bateria: recarrega em [0][0] quando necessario
    -Celulas inalcancaveis (custo >= MAX_BATTERY) sao descartadas sem travar
    -Relatorio final com acoes executadas, recargas e bateria restante

    BATERIA E ALCANCE:
    -Bateria maxima: 45 unidades (MAX_BATTERY)
    -Custo de uma missao: dist(agente->alvo) + 1 (limpeza) + dist(alvo->base)
    -Distancia maxima alcancavel: 21 celulas Manhattan
    -Para que toda a grade seja acessivel: h + w <= 23
    -Exemplos completamente acessiveis: 5x5, 10x10, 11x12, 5x18

#COMO COMPILAR
    -OPCAO 1: Compilar listando todos os arquivos (recomendado):
    gcc -o aspirador main.c vacuum.c plan.c dirt_sensor.c -Wall -std=c99 -Wextra

    -OPCAO 2: Usar o coringa (compila todos .c):
    gcc -o aspirador *.c -Wall -std=c99

    ARQUIVOS:
    -main.c                         (ponto de entrada: le dimensoes, inicializa ambiente e agente, exibe relatorio)
    -vacuum.c / vacuum.h            (ambiente grade 2D e funcoes do agente: move, charge, clean, goTarget)
    -plan.c / plan.h                (algoritmo de limpeza inteligente: cleanEnviromentSmart)
    -dirt_sensor.c / dirt_sensor.h  (sensor BFS por aneis Manhattan: senseNearestDirt)

    Se der erro:
    -Instale o GCC (MinGW no Windows, build-essential no Linux)
    -Verifique se TODOS os arquivos .c e .h estao na mesma pasta
    -Confirme que esta no diretorio correto do projeto
    -Use GCC versao 6.0 ou superior com suporte a C99
    -No Windows, adicione MinGW ao PATH do sistema

#COMO EXECUTAR
    Depois de compilar:
    -Windows: .\aspirador.exe
    -Linux/Mac: ./aspirador

    Como usar:
    -Informe as dimensoes da grade (linhas e colunas)
    -Informe a quantidade de sujeira a distribuir aleatoriamente
    -A simulacao roda automaticamente e exibe cada ciclo de limpeza
    -Ao final e exibido o relatorio com acoes, recargas e bateria restante

#SCRIPT AUTOMATICO (WINDOWS)
    Arquivo disponivel:
    -executar.bat

    O script:
    -Verifica se o GCC existe
    -Compila com: gcc -o aspirador main.c vacuum.c plan.c dirt_sensor.c -Wall -std=c99 -Wextra
    -Exibe erros de compilacao, se houver
    -Executa aspirador.exe ao final

#ORGANIZACAO DO PROJETO
    -main.c                         Ponto de entrada
    -vacuum.c / vacuum.h            Ambiente e agente (grade 2D, move, charge, clean)
    -plan.c / plan.h                Plano de limpeza (cleanEnviromentSmart)
    -dirt_sensor.c / dirt_sensor.h  Sensor de sujeira (senseNearestDirt)
    -executar.bat                   Script de compilacao e execucao (Windows)
    -README.txt                     Este arquivo

#FUNCIONALIDADES
    Fluxo de cada ciclo de limpeza:

    1. Sensor BFS ligado:
    -senseNearestDirt varre o ambiente em aneis de distancia Manhattan
    -Retorna o place sujo mais proximo, ou NULL se o ambiente estiver limpo

    2. Gestao de bateria:
    -Calcula custo total da missao (ida + limpeza + volta ao carregador)
    -Se custo >= MAX_BATTERY: alvo inalcancavel, simulacao encerrada
    -Se bateria <= custo: vai ao carregador e recarrega antes de continuar

    3. Sensor desligado - deslocamento ao alvo:
    -goTarget usa trajeto Manhattan (primeiro linhas, depois colunas)
    -Sujeiras intermediarias sao ignoradas ate limpar o alvo atual

    4. Limpeza:
    -clean() remove a sujeira no alvo (consome 1 de bateria)
    -Ciclo reinicia do passo 1

    5. Encerramento:
    -Agente retorna ao carregador em [0][0]
    -Relatorio final exibido: acoes, recargas e bateria restante
