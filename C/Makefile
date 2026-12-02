CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic -g
BIN = bin

all: $(BIN)/rotavital $(BIN)/teste_estoque $(BIN)/teste_fila $(BIN)/teste_pilha \
     $(BIN)/teste_compatibilidade $(BIN)/teste_validade \
     $(BIN)/teste_hash_estoque $(BIN)/teste_rota

$(BIN):
	mkdir -p $(BIN)

$(BIN)/rotavital: main.c estoque.c fila.c pilha.c comum.c estoque.h fila.h pilha.h comum.h | $(BIN)
	$(CC) $(CFLAGS) -o $@ main.c estoque.c fila.c pilha.c comum.c

$(BIN)/teste_estoque: teste_estoque.c estoque.c comum.c estoque.h comum.h teste.h | $(BIN)
	$(CC) $(CFLAGS) -o $@ teste_estoque.c estoque.c comum.c

$(BIN)/teste_fila: teste_fila.c fila.c comum.c fila.h comum.h teste.h | $(BIN)
	$(CC) $(CFLAGS) -o $@ teste_fila.c fila.c comum.c

$(BIN)/teste_pilha: teste_pilha.c pilha.c comum.c pilha.h comum.h teste.h | $(BIN)
	$(CC) $(CFLAGS) -o $@ teste_pilha.c pilha.c comum.c

$(BIN)/teste_compatibilidade: teste_compatibilidade.c compatibilidade.c compatibilidade.h teste.h | $(BIN)
	$(CC) $(CFLAGS) -o $@ teste_compatibilidade.c compatibilidade.c

$(BIN)/teste_validade: teste_validade.c validade.c compatibilidade.c estoque.c comum.c validade.h compatibilidade.h estoque.h comum.h teste.h | $(BIN)
	$(CC) $(CFLAGS) -o $@ teste_validade.c validade.c compatibilidade.c estoque.c comum.c

$(BIN)/teste_hash_estoque: teste_hash_estoque.c hash_estoque.c validade.c compatibilidade.c estoque.c comum.c hash_estoque.h validade.h compatibilidade.h estoque.h comum.h teste.h | $(BIN)
	$(CC) $(CFLAGS) -o $@ teste_hash_estoque.c hash_estoque.c validade.c compatibilidade.c estoque.c comum.c

$(BIN)/teste_rota: teste_rota.c rota.c rota.h teste.h | $(BIN)
	$(CC) $(CFLAGS) -o $@ teste_rota.c rota.c -lm

teste: $(BIN)/teste_estoque $(BIN)/teste_fila $(BIN)/teste_pilha $(BIN)/teste_compatibilidade $(BIN)/teste_validade $(BIN)/teste_hash_estoque $(BIN)/teste_rota
	./$(BIN)/teste_estoque
	./$(BIN)/teste_fila
	./$(BIN)/teste_pilha
	./$(BIN)/teste_compatibilidade
	./$(BIN)/teste_validade
	./$(BIN)/teste_hash_estoque
	./$(BIN)/teste_rota

clean:
	rm -rf $(BIN)

.PHONY: all teste clean
