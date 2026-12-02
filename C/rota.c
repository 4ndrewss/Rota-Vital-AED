#include "rota.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int ponto_valido(const Ponto *ponto) {
    return ponto != NULL && ponto->nome[0] != '\0';
}

/* O(1): operações aritméticas fixas e uma raiz quadrada. */
double rota_distancia(Ponto a, Ponto b) {
    double dx = b.x - a.x;
    double dy = b.y - a.y;
    return sqrt(dx * dx + dy * dy);
}

/* Tempo: O(n²) (laço externo de n passos x laço interno de n hospitais).
 * Espaço: O(n) (vetor auxiliar `visitado` + vetor `resultado->ordem`). */
ResultadoCodigoRota rota_vizinho_mais_proximo(Ponto origem, const Ponto *hospitais,
                                              int quantidade, ResultadoRota *resultado) {
    int *visitado;
    int passo, i;
    Ponto atual;

    if (resultado == NULL || quantidade < 0 || !ponto_valido(&origem)) {
        return ROTA_PARAMETRO_INVALIDO;
    }
    if (quantidade > 0 && hospitais == NULL) {
        return ROTA_PARAMETRO_INVALIDO;
    }
    for (i = 0; i < quantidade; i++) {
        if (!ponto_valido(&hospitais[i])) {
            return ROTA_PARAMETRO_INVALIDO;
        }
    }

    resultado->origem = origem;
    resultado->ordem = NULL;
    resultado->quantidade = 0;
    resultado->distanciaTotal = 0.0;

    if (quantidade == 0) {
        return ROTA_OK;
    }

    resultado->ordem = (Ponto *) malloc((size_t) quantidade * sizeof(Ponto));
    if (resultado->ordem == NULL) {
        return ROTA_ERRO_MEMORIA;
    }
    visitado = (int *) calloc((size_t) quantidade, sizeof(int));
    if (visitado == NULL) {
        free(resultado->ordem);
        resultado->ordem = NULL;
        return ROTA_ERRO_MEMORIA;
    }

    atual = origem;
    for (passo = 0; passo < quantidade; passo++) {
        int maisProximo = -1;
        double menorDist = 0.0;

        for (i = 0; i < quantidade; i++) {
            double dist;
            if (visitado[i]) {
                continue;
            }
            dist = rota_distancia(atual, hospitais[i]);
            /* < estrito: em caso de empate, permanece o menor índice. */
            if (maisProximo == -1 || dist < menorDist) {
                maisProximo = i;
                menorDist = dist;
            }
        }

        visitado[maisProximo] = 1;
        resultado->ordem[passo] = hospitais[maisProximo];
        resultado->distanciaTotal += menorDist;
        atual = hospitais[maisProximo];
    }

    free(visitado);
    resultado->quantidade = quantidade;
    return ROTA_OK;
}

/* O(1): libera o vetor de ordem e limpa a struct. */
void rota_destruir(ResultadoRota *resultado) {
    if (resultado == NULL) {
        return;
    }
    free(resultado->ordem);
    resultado->ordem = NULL;
    resultado->quantidade = 0;
    resultado->distanciaTotal = 0.0;
}

void rota_imprimir(const ResultadoRota *resultado) {
    int i;
    if (resultado == NULL) {
        printf("(rota nula)\n");
        return;
    }
    printf("Rota a partir de %s (%.1f, %.1f):\n",
           resultado->origem.nome, resultado->origem.x, resultado->origem.y);
    for (i = 0; i < resultado->quantidade; i++) {
        printf("  %d. %s (%.1f, %.1f)\n",
               i + 1, resultado->ordem[i].nome, resultado->ordem[i].x, resultado->ordem[i].y);
    }
    printf("Distancia total: %.2f\n", resultado->distanciaTotal);
}

const char *rota_mensagem(ResultadoCodigoRota codigo) {
    switch (codigo) {
        case ROTA_OK:                 return "OK";
        case ROTA_ERRO_MEMORIA:       return "Erro de memoria";
        case ROTA_PARAMETRO_INVALIDO: return "Parametro invalido";
        default:                      return "Erro desconhecido";
    }
}
