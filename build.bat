
@echo off
setlocal

echo [1/4] Compilando programa principal...
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src\main.c src\grafo.c -Iinclude -o programa.exe
if errorlevel 1 goto :erro

echo [2/4] Compilando testes gerais...
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 tests\test_grafo.c src\grafo.c -Iinclude -o testes.exe
if errorlevel 1 goto :erro

echo [3/4] Compilando testes de coloracao...
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 tests\test_coloracao.c src\grafo.c -Iinclude -o teste_coloracao.exe
if errorlevel 1 goto :erro

echo [4/4] Compilando experimentos Facebook...
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 tests\test_dataset_facebook.c src\grafo.c -Iinclude -o teste_facebook.exe
if errorlevel 1 goto :erro

echo.
echo ========================================
echo Todos os programas foram compilados!
echo ========================================
echo.
echo Para executar:
echo   programa.exe
echo   testes.exe
echo   teste_coloracao.exe
echo   teste_facebook.exe
goto :fim

:erro
echo.
echo ERRO: falha na compilacao. Confira as mensagens acima.
exit /b 1

:fim
endlocal
