#include "rota.h"
#include "teste.h"

#include <math.h>
#include <string.h>

/*
 * Testes da roteirização por vizinho mais próximo.
 * Os mesmos casos existem em Java (TesteRota.java) e devem produzir exatamente
 * a mesma ordem de hospitais e a mesma distância total.
 *
 * Cenário oficial combinado pelo grupo:
 *   Hemocentro (Origem):     (0, 0)
 *   Hospital Restauração:    (10, 20)
 *   Hospital Português:      (15, 5)
 *   Hospital Oswaldo Cruz:   (5, 12)
 */

static Ponto novo_ponto(const char *nome, double x, double y) {
    Ponto p;
    memset(&p, 0, sizeof(p));
    if (nome != NULL) {
        strncpy(p.nome, nome, TAM_NOME_PONTO - 1);
    }
    p.x = x;
    p.y = y;
    return p;
}

static int quase_igual(double a, double b) {
    return fabs(a - b) < 1e-6;
}

/* ---------- Distância Euclidiana ---------- */

static void distancia_euclidiana_basica(void) {
    Ponto origem = novo_ponto("Hemocentro", 0.0, 0.0);
    Ponto p34 = novo_ponto("Ponto 3-4", 3.0, 4.0);
    Ponto oswaldo = novo_ponto("Hospital Oswaldo Cruz", 5.0, 12.0);
    Ponto restauracao = novo_ponto("Hospital Restauracao", 10.0, 20.0);

    VERIFICAR(quase_igual(rota_distancia(origem, origem), 0.0));
    VERIFICAR(quase_igual(rota_distancia(origem, p34), 5.0));
    VERIFICAR(quase_igual(rota_distancia(origem, oswaldo), 13.0));
    VERIFICAR(quase_igual(rota_distancia(origem, restauracao), sqrt(500.0)));
}

/* ---------- Cenário oficial do grupo ---------- */

static void rota_cenario_oficial_tres_hospitais(void) {
    Ponto hemocentro = novo_ponto("Hemocentro", 0.0, 0.0);
    Ponto hospitais[3];
    ResultadoRota rota;
    double esperado;

    hospitais[0] = novo_ponto("Hospital Restauracao", 10.0, 20.0);
    hospitais[1] = novo_ponto("Hospital Portugues", 15.0, 5.0);
    hospitais[2] = novo_ponto("Hospital Oswaldo Cruz", 5.0, 12.0);

    VERIFICAR(rota_vizinho_mais_proximo(hemocentro, hospitais, 3, &rota) == ROTA_OK);
    VERIFICAR(rota.quantidade == 3);

    /* (0,0) -> Oswaldo Cruz (5,12) [13.0]
     *       -> Restauracao (10,20) [sqrt(89) ~ 9.433981]
     *       -> Portugues (15,5)    [sqrt(250) ~ 15.811388] */
    VERIFICAR(strcmp(rota.ordem[0].nome, "Hospital Oswaldo Cruz") == 0);
    VERIFICAR(strcmp(rota.ordem[1].nome, "Hospital Restauracao") == 0);
    VERIFICAR(strcmp(rota.ordem[2].nome, "Hospital Portugues") == 0);

    esperado = 13.0 + sqrt(89.0) + sqrt(250.0);
    VERIFICAR(quase_igual(rota.distanciaTotal, esperado));

    rota_destruir(&rota);
    VERIFICAR(rota.ordem == NULL);
    VERIFICAR(rota.quantidade == 0);
    VERIFICAR(quase_igual(rota.distanciaTotal, 0.0));
}

static void rota_unico_hospital_restauracao(void) {
    Ponto hemocentro = novo_ponto("Hemocentro", 0.0, 0.0);
    Ponto destino = novo_ponto("Hospital Restauracao", 10.0, 20.0);
    ResultadoRota rota;

    VERIFICAR(rota_vizinho_mais_proximo(hemocentro, &destino, 1, &rota) == ROTA_OK);
    VERIFICAR(rota.quantidade == 1);
    VERIFICAR(strcmp(rota.ordem[0].nome, "Hospital Restauracao") == 0);
    VERIFICAR(quase_igual(rota.distanciaTotal, sqrt(500.0)));

    rota_destruir(&rota);
}

/* ---------- Casos de borda ---------- */

static void rota_sem_hospitais(void) {
    Ponto hemocentro = novo_ponto("Hemocentro", 0.0, 0.0);
    ResultadoRota rota;

    VERIFICAR(rota_vizinho_mais_proximo(hemocentro, NULL, 0, &rota) == ROTA_OK);
    VERIFICAR(rota.ordem == NULL);
    VERIFICAR(rota.quantidade == 0);
    VERIFICAR(quase_igual(rota.distanciaTotal, 0.0));
}

static void desempate_por_menor_indice(void) {
    Ponto origem = novo_ponto("Hemocentro", 0.0, 0.0);
    Ponto hospitais[2];
    ResultadoRota rota;

    /* Ambos estão à distância 10 da origem: Hospital A (índice 0) deve vir antes. */
    hospitais[0] = novo_ponto("Hospital A", 10.0, 0.0);
    hospitais[1] = novo_ponto("Hospital B", 0.0, 10.0);

    VERIFICAR(rota_vizinho_mais_proximo(origem, hospitais, 2, &rota) == ROTA_OK);
    VERIFICAR(strcmp(rota.ordem[0].nome, "Hospital A") == 0);
    VERIFICAR(strcmp(rota.ordem[1].nome, "Hospital B") == 0);
    VERIFICAR(quase_igual(rota.distanciaTotal, 10.0 + sqrt(200.0)));

    rota_destruir(&rota);
}

static void parametros_invalidos(void) {
    Ponto hemocentro = novo_ponto("Hemocentro", 0.0, 0.0);
    Ponto semNome = novo_ponto("", 1.0, 1.0);
    Ponto valido = novo_ponto("Hospital X", 2.0, 2.0);
    ResultadoRota rota;

    VERIFICAR(rota_vizinho_mais_proximo(hemocentro, &valido, 1, NULL) == ROTA_PARAMETRO_INVALIDO);
    VERIFICAR(rota_vizinho_mais_proximo(hemocentro, NULL, 1, &rota) == ROTA_PARAMETRO_INVALIDO);
    VERIFICAR(rota_vizinho_mais_proximo(hemocentro, &valido, -1, &rota) == ROTA_PARAMETRO_INVALIDO);
    VERIFICAR(rota_vizinho_mais_proximo(semNome, &valido, 1, &rota) == ROTA_PARAMETRO_INVALIDO);
    VERIFICAR(rota_vizinho_mais_proximo(hemocentro, &semNome, 1, &rota) == ROTA_PARAMETRO_INVALIDO);
}

int main(void) {
    teste_titulo("Testes: Roteirizacao por vizinho mais proximo");

    teste_secao("Distancia Euclidiana");
    RODAR(distancia_euclidiana_basica, "Calcular distancia entre pontos conhecidos");

    teste_secao("Cenario oficial do grupo");
    RODAR(rota_cenario_oficial_tres_hospitais, "Hemocentro -> Oswaldo Cruz -> Restauracao -> Portugues");
    RODAR(rota_unico_hospital_restauracao, "Pedido unico: Hemocentro (0,0) -> Hospital Restauracao (10,20)");

    teste_secao("Casos de borda");
    RODAR(rota_sem_hospitais, "Zero hospitais devolve rota vazia com distancia 0");
    RODAR(desempate_por_menor_indice, "Empate de distancia escolhe o menor indice");
    RODAR(parametros_invalidos, "Parametros invalidos sao rejeitados");

    return teste_resumo();
}
