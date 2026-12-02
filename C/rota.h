#ifndef ROTA_H
#define ROTA_H

/*
 * Roteirização de entregas por vizinho mais próximo (heurística gulosa).
 *
 * Partindo de um ponto de origem (ex.: Hemocentro em (0, 0)), escolhe a cada
 * passo o hospital ainda não visitado com menor distância Euclidiana em
 * relação ao ponto atual, até visitar todos os hospitais da lista.
 *
 * Critério de desempate: quando dois hospitais não visitados têm exatamente a
 * mesma distância do ponto atual, escolhe o que aparece antes no vetor de
 * entrada (menor índice, comparação com < estrito). Isso garante exatamente a
 * mesma rota em C e em Java.
 *
 * Complexidade (n = número de hospitais):
 *   - Tempo: O(n²), devido a dois laços aninhados em `rota_vizinho_mais_proximo`:
 *     o laço externo executa n passos (um por hospital a visitar) e o laço
 *     interno percorre os n hospitais para achar o não visitado mais próximo.
 *   - Espaço: O(n), para o vetor auxiliar `visitado` (liberado ao fim) e o
 *     vetor `resultado->ordem` com os n pontos na ordem de visita.
 */

#define TAM_NOME_PONTO 64 /* mesmo limite de TAM_HOSPITAL em fila.h */

typedef struct {
    char nome[TAM_NOME_PONTO];
    double x;
    double y;
} Ponto;

typedef struct {
    Ponto origem;
    Ponto *ordem;           /* vetor dinâmico com os `quantidade` hospitais na ordem da rota */
    int quantidade;
    double distanciaTotal;  /* soma das distâncias percorridas a partir da origem */
} ResultadoRota;

typedef enum {
    ROTA_OK = 0,
    ROTA_ERRO_MEMORIA,
    ROTA_PARAMETRO_INVALIDO
} ResultadoCodigoRota;

/* Distância Euclidiana entre dois pontos: sqrt((bx - ax)^2 + (by - ay)^2).
 * Complexidade: O(1). */
double rota_distancia(Ponto a, Ponto b);

/* Calcula a rota pelo vizinho mais próximo saindo de `origem` e visitando
 * todos os `quantidade` hospitais. Preenche `resultado` (aloca `resultado->ordem`
 * quando quantidade > 0; o chamador deve liberar com `rota_destruir`).
 * Complexidade: O(n²) em tempo, O(n) em espaço. */
ResultadoCodigoRota rota_vizinho_mais_proximo(Ponto origem, const Ponto *hospitais,
                                              int quantidade, ResultadoRota *resultado);

/* Libera o vetor `resultado->ordem` e zera os campos da rota. O(1). */
void rota_destruir(ResultadoRota *resultado);

void rota_imprimir(const ResultadoRota *resultado);

const char *rota_mensagem(ResultadoCodigoRota codigo);

#endif
