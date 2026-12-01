#include "validade.h"
#include "teste.h"

#include <string.h>

/*
 * Testes da prioridade por validade (vence primeiro sai primeiro).
 * Os mesmos casos existem em Java (TesteValidade.java) e devem dar o mesmo resultado.
 *
 * DADOS PROVISÓRIOS: o grupo ainda não publicou no repositório o conjunto de
 * exemplo combinado (hospitais e estoque). Os lotes abaixo são um conjunto
 * pequeno, só para os testes; troque pelos dados oficiais quando existirem.
 */

static ItemEstoque novo_item(const char *codigo, const char *tipo, TipoHemocomponente componente,
                             int quantidade, const char *validade) {
    ItemEstoque item;
    memset(&item, 0, sizeof(item));
    strncpy(item.codigo, codigo, TAM_CODIGO - 1);
    strncpy(item.tipoSanguineo, tipo, TAM_TIPO_SANGUINEO - 1);
    item.componente = componente;
    item.quantidade = quantidade;
    strncpy(item.validade, validade, TAM_DATA - 1);
    return item;
}

static void inserir(Estoque *estoque, const char *codigo, const char *tipo,
                    TipoHemocomponente componente, const char *validade) {
    ItemEstoque item = novo_item(codigo, tipo, componente, 1, validade);
    estoque_inserir_por_validade(estoque, &item);
}

/* 1 se os códigos da lista, do início ao fim, são exatamente `codigos`. */
static int ordem_e(const Estoque *estoque, const char *codigos[], int n) {
    NoEstoque *no = estoque->inicio;
    int i;
    for (i = 0; i < n; i++) {
        if (no == NULL || strcmp(no->item.codigo, codigos[i]) != 0) {
            return 0;
        }
        no = no->proximo;
    }
    return no == NULL && estoque->tamanho == n;
}

/* Inseridos fora de ordem de propósito. Ordem esperada: L4, L2, L3, L1. */
static Estoque *estoque_fora_de_ordem(void) {
    Estoque *estoque = estoque_criar();
    inserir(estoque, "L1", "O+", HEMACIAS, "2027-03-10");
    inserir(estoque, "L2", "A+", HEMACIAS, "2026-12-05");
    inserir(estoque, "L3", "B-", HEMACIAS, "2027-01-20");
    inserir(estoque, "L4", "O-", HEMACIAS, "2026-12-01");
    return estoque;
}

/* Conjunto PROVISÓRIO para o filtro por tipo compatível. */
static Estoque *estoque_para_compatibilidade(void) {
    Estoque *estoque = estoque_criar();
    inserir(estoque, "E5", "A-", HEMACIAS, "2026-12-10");
    inserir(estoque, "E1", "A+", HEMACIAS, "2026-12-03");
    inserir(estoque, "E4", "O-", HEMACIAS, "2026-12-08");
    inserir(estoque, "E2", "O-", PLASMA,   "2026-12-04");
    inserir(estoque, "E3", "B+", HEMACIAS, "2026-12-06");
    return estoque;
}

/* ---------- Comparar datas ---------- */

static void data_vira_inteiro_aaaammdd(void) {
    VERIFICAR(validade_para_int("2026-12-01") == 20261201);
    VERIFICAR(validade_para_int("2027-01-09") == 20270109);
    VERIFICAR(validade_para_int("2026-12-31") < validade_para_int("2027-01-01")); /* virada de ano */
    VERIFICAR(validade_para_int("2026-09-30") < validade_para_int("2026-10-01")); /* virada de mês */
    VERIFICAR(validade_para_int("01/12/2026") == -1);
    VERIFICAR(validade_para_int("2026-13-01") == -1);
    VERIFICAR(validade_para_int(NULL) == -1);
}

/* ---------- Inserir ordenado ---------- */

static void inserir_fora_de_ordem_fica_ordenado(void) {
    Estoque *estoque = estoque_fora_de_ordem();
    const char *esperado[] = {"L4", "L2", "L3", "L1"};
    VERIFICAR(ordem_e(estoque, esperado, 4));
    estoque_destruir(&estoque);
}

static void validades_iguais_mantem_ordem_de_chegada(void) {
    Estoque *estoque = estoque_criar();
    const char *esperado[] = {"V3", "V1", "V2", "V4"};
    inserir(estoque, "V1", "O+", HEMACIAS, "2026-12-10");
    inserir(estoque, "V2", "A+", HEMACIAS, "2026-12-10");
    inserir(estoque, "V3", "B+", HEMACIAS, "2026-12-05");
    inserir(estoque, "V4", "AB+", HEMACIAS, "2026-12-10");
    VERIFICAR(ordem_e(estoque, esperado, 4));
    estoque_destruir(&estoque);
}

static void inserir_invalido_ou_duplicado_e_rejeitado(void) {
    Estoque *estoque = estoque_fora_de_ordem();
    ItemEstoque duplicado = novo_item("L2", "O+", HEMACIAS, 1, "2026-11-01");
    ItemEstoque dataRuim = novo_item("L9", "O+", HEMACIAS, 1, "01/12/2026");
    ItemEstoque tipoRuim = novo_item("L9", "C+", HEMACIAS, 1, "2026-12-01");
    const char *esperado[] = {"L4", "L2", "L3", "L1"};

    VERIFICAR(estoque_inserir_por_validade(estoque, &duplicado) == ESTOQUE_CODIGO_DUPLICADO);
    VERIFICAR(estoque_inserir_por_validade(estoque, &dataRuim) == ESTOQUE_PARAMETRO_INVALIDO);
    VERIFICAR(estoque_inserir_por_validade(estoque, &tipoRuim) == ESTOQUE_PARAMETRO_INVALIDO);
    VERIFICAR(estoque_inserir_por_validade(estoque, NULL) == ESTOQUE_PARAMETRO_INVALIDO);
    VERIFICAR(estoque_inserir_por_validade(NULL, &duplicado) == ESTOQUE_PARAMETRO_INVALIDO);
    VERIFICAR(ordem_e(estoque, esperado, 4));
    estoque_destruir(&estoque);
}

/* ---------- Vence primeiro / dar baixa ---------- */

static void pegar_o_que_vence_antes(void) {
    Estoque *estoque = estoque_fora_de_ordem();
    NoEstoque *no = estoque_vence_primeiro(estoque);
    VERIFICAR(no != NULL);
    VERIFICAR(strcmp(no->item.codigo, "L4") == 0);
    VERIFICAR(strcmp(no->item.validade, "2026-12-01") == 0);
    VERIFICAR(estoque->tamanho == 4); /* consultar não remove */
    estoque_destruir(&estoque);
}

static void dar_baixa_retira_na_ordem_de_validade(void) {
    Estoque *estoque = estoque_fora_de_ordem();
    ItemEstoque removido;
    const char *esperado[] = {"L2", "L3", "L1"};

    VERIFICAR(estoque_dar_baixa_vence_primeiro(estoque, &removido) == ESTOQUE_OK);
    VERIFICAR(strcmp(removido.codigo, "L4") == 0); /* cópia feita antes do free */
    VERIFICAR(ordem_e(estoque, esperado, 3));

    VERIFICAR(estoque_dar_baixa_vence_primeiro(estoque, &removido) == ESTOQUE_OK);
    VERIFICAR(strcmp(removido.codigo, "L2") == 0);
    VERIFICAR(estoque_dar_baixa_vence_primeiro(estoque, NULL) == ESTOQUE_OK); /* L3, sem cópia */
    VERIFICAR(estoque_dar_baixa_vence_primeiro(estoque, &removido) == ESTOQUE_OK);
    VERIFICAR(strcmp(removido.codigo, "L1") == 0);
    VERIFICAR(estoque->inicio == NULL);
    VERIFICAR(estoque->tamanho == 0);
    estoque_destruir(&estoque);
}

static void lista_vazia(void) {
    Estoque *estoque = estoque_criar();
    ItemEstoque removido;
    VERIFICAR(estoque_vence_primeiro(estoque) == NULL);
    VERIFICAR(estoque_dar_baixa_vence_primeiro(estoque, &removido) == ESTOQUE_NAO_ENCONTRADO);
    VERIFICAR(estoque_vence_primeiro_compativel(estoque, "O-", HEMACIAS) == NULL);
    VERIFICAR(estoque->tamanho == 0);
    VERIFICAR(estoque_vence_primeiro(NULL) == NULL);
    VERIFICAR(estoque_dar_baixa_vence_primeiro(NULL, &removido) == ESTOQUE_PARAMETRO_INVALIDO);
    estoque_destruir(&estoque);
}

static void retirar_da_unidade_1_mantem_ordem(void) {
    Estoque *estoque = estoque_fora_de_ordem();
    const char *esperado[] = {"L4", "L3", "L1"};
    VERIFICAR(estoque_retirar(estoque, "L2", 1) == ESTOQUE_OK); /* zera e remove do meio */
    VERIFICAR(ordem_e(estoque, esperado, 3));
    estoque_destruir(&estoque);
}

/* ---------- Filtro por tipo compatível ---------- */

static void vence_primeiro_entre_compativeis(void) {
    Estoque *estoque = estoque_para_compatibilidade();
    NoEstoque *no;

    no = estoque_vence_primeiro_compativel(estoque, "A+", HEMACIAS);
    VERIFICAR(no != NULL && strcmp(no->item.codigo, "E1") == 0); /* o próprio A+ vence antes */

    no = estoque_vence_primeiro_compativel(estoque, "A-", HEMACIAS);
    VERIFICAR(no != NULL && strcmp(no->item.codigo, "E4") == 0); /* pula A+ e B+; O- serve */

    no = estoque_vence_primeiro_compativel(estoque, "B-", HEMACIAS);
    VERIFICAR(no != NULL && strcmp(no->item.codigo, "E4") == 0);

    no = estoque_vence_primeiro_compativel(estoque, "AB+", HEMACIAS);
    VERIFICAR(no != NULL && strcmp(no->item.codigo, "E1") == 0); /* AB+ recebe de todos */

    no = estoque_vence_primeiro_compativel(estoque, "O-", PLASMA);
    VERIFICAR(no != NULL && strcmp(no->item.codigo, "E2") == 0); /* filtra o componente */

    VERIFICAR(estoque_vence_primeiro_compativel(estoque, "AB+", PLAQUETAS) == NULL);
    VERIFICAR(estoque->tamanho == 5); /* consultar não remove */
    estoque_destruir(&estoque);
}

static void filtro_sem_compativel_ou_tipo_invalido(void) {
    Estoque *estoque = estoque_criar();
    inserir(estoque, "X1", "A+", HEMACIAS, "2026-12-01");
    inserir(estoque, "X2", "AB-", HEMACIAS, "2026-12-02");
    VERIFICAR(estoque_vence_primeiro_compativel(estoque, "O-", HEMACIAS) == NULL);
    VERIFICAR(estoque_vence_primeiro_compativel(estoque, "C+", HEMACIAS) == NULL);
    VERIFICAR(estoque_vence_primeiro_compativel(estoque, NULL, HEMACIAS) == NULL);
    estoque_destruir(&estoque);
}

int main(void) {
    teste_titulo("Testes: Prioridade por validade (vence primeiro sai primeiro)");

    teste_secao("Comparar datas");
    RODAR(data_vira_inteiro_aaaammdd, "Data AAAA-MM-DD vira inteiro AAAAMMDD comparavel");

    teste_secao("Inserir ordenado");
    RODAR(inserir_fora_de_ordem_fica_ordenado, "Inserir fora de ordem fica ordenado por validade");
    RODAR(validades_iguais_mantem_ordem_de_chegada, "Validades iguais mantem a ordem de chegada");
    RODAR(inserir_invalido_ou_duplicado_e_rejeitado, "Inserir invalido ou duplicado e rejeitado");

    teste_secao("Vence primeiro / dar baixa");
    RODAR(pegar_o_que_vence_antes, "Pegar o lote que vence antes");
    RODAR(dar_baixa_retira_na_ordem_de_validade, "Dar baixa retira na ordem de validade");
    RODAR(lista_vazia, "Lista vazia");
    RODAR(retirar_da_unidade_1_mantem_ordem, "Retirar (Unidade 1) do meio mantem a ordem");

    teste_secao("Filtro por tipo compativel");
    RODAR(vence_primeiro_entre_compativeis, "Vence primeiro entre os tipos compativeis");
    RODAR(filtro_sem_compativel_ou_tipo_invalido, "Sem lote compativel ou tipo invalido retorna NULL");

    return teste_resumo();
}
