@echo off
setlocal enabledelayedexpansion
cls

title Sistema Autonomo de Limpeza com IA

echo.
echo ===================================================================
echo  Compilando Sistema de Limpeza com Inteligencia Artificial...
echo ===================================================================
echo.

REM Verifica se GCC esta disponivel
gcc --version >nul 2>&1
if errorlevel 1 (
    echo [ERRO] GCC nao encontrado!
    echo Instale MinGW com GCC para compilar o projeto.
    echo.
    pause
    exit /b 1
)

REM Remove arquivo antigo se existir
if exist aspirador.exe (
    echo [INFO] Removendo versao anterior...
    del aspirador.exe
)

REM Compila com tratamento de erro robusto
echo [1] Compilando arquivos fonte...
gcc -o aspirador main.c vacuum.c plan.c dirt_sensor.c -Wall -std=c99 -Wextra 2>compile_error.log

if errorlevel 1 (
    echo.
    echo [ERRO] Falha na compilacao!
    echo Veja os erros abaixo:
    echo.
    type compile_error.log
    echo.
    del compile_error.log
    pause
    exit /b 1
)

if not exist aspirador.exe (
    echo [ERRO] Executavel nao foi criado!
    pause
    exit /b 1
)

del compile_error.log 2>nul
echo [2] Compilacao concluida com sucesso!
echo.

REM Executa o programa
echo [3] Iniciando simulacao...
echo ===================================================================
echo.
aspirador.exe

echo.
echo ===================================================================
echo  Simulacao finalizada
echo ===================================================================
pause
endlocal

