
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
INCLUDES = -Iinclude

PROGRAMA = programa
TESTES = testes
TESTES_COLORACAO = teste_coloracao
TESTE_FACEBOOK = teste_facebook

.PHONY: all clean testar experimentos

all: $(PROGRAMA) $(TESTES) $(TESTES_COLORACAO) $(TESTE_FACEBOOK)

$(PROGRAMA): src/main.c src/grafo.c include/grafo.h
	$(CC) $(CFLAGS) src/main.c src/grafo.c $(INCLUDES) -o $(PROGRAMA)

$(TESTES): tests/test_grafo.c src/grafo.c include/grafo.h
	$(CC) $(CFLAGS) tests/test_grafo.c src/grafo.c $(INCLUDES) -o $(TESTES)

$(TESTES_COLORACAO): tests/test_coloracao.c src/grafo.c include/grafo.h
	$(CC) $(CFLAGS) tests/test_coloracao.c src/grafo.c $(INCLUDES) -o $(TESTES_COLORACAO)

$(TESTE_FACEBOOK): tests/test_dataset_facebook.c src/grafo.c include/grafo.h
	$(CC) $(CFLAGS) tests/test_dataset_facebook.c src/grafo.c $(INCLUDES) -o $(TESTE_FACEBOOK)

testar: $(TESTES) $(TESTES_COLORACAO)
	./$(TESTES)
	./$(TESTES_COLORACAO)

experimentos: $(TESTE_FACEBOOK)
	./$(TESTE_FACEBOOK)

clean:
	rm -f $(PROGRAMA) $(TESTES) $(TESTES_COLORACAO) $(TESTE_FACEBOOK) *.exe *.o
