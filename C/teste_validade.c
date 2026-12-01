#include "validade.h"
#include "teste.h"

#include <string.h>

/*
 * Testes da prioridade por validade (vence primeiro sai primeiro).
 * Os mesmos casos existem em Java (TesteValidade.java) e devem dar o mesmo resultado.
 *
 * Cenário oficial combinado pelo grupo (estoque_cenario_oficial e o teste de
 * ponta a ponta). Datas no formato do grupo, DD/MM/AAAA:
 *   Bolsa 01  O+   10/12/2026
 *   Bolsa 02  O+   05/12/2026
 *   Bolsa 03  A-   08/12/2026
 *   Bolsa 04  AB+  15/12/2026
 *   Pedido: Hospital Restauração, tipo A+, 2 bolsas -> sai Bolsa 02 (O+) e depois Bolsa 03 (A-).
 * Hemocentro (0,0), Hospital Restauração (10,20), Hospital Português (15,5) e
 * Hospital Oswaldo Cruz (5,12) são usados pela rota, de outro membro; não entram aqui.
 *
 * Os lotes L*, V* e X* são casos de borda sintéticos (ordem, empates, vazio).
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

/* Insere uma bolsa (1 unidade de hemácias) com a data no formato do grupo, DD/MM/AAAA. */
static ResultadoEstoque inserir_bolsa(Estoque *estoque, const char *codigo, const char *tipo,
                                      const char *dataDdMmAaaa) {
    ItemEstoque item = novo_item(codigo, tipo, HEMACIAS, 1, "");
    if (!validade_converter_ddmmaaaa(dataDdMmAaaa, item.validade)) {
        return ESTOQUE_PARAMETRO_INVALIDO;
    }
    return estoque_inserir_por_validade(estoque, &item);
}

/* Cenário oficial, inserido na ordem de cadastro (fora da ordem de validade). */
static Estoque *estoque_cenario_oficial(void) {
    Estoque *estoque = estoque_criar();
    inserir_bolsa(estoque, "Bolsa 01", "O+", "10/12/2026");
    inserir_bolsa(estoque, "Bolsa 02", "O+", "05/12/2026");
    inserir_bolsa(estoque, "Bolsa 03", "A-", "08/12/2026");
    inserir_bolsa(estoque, "Bolsa 04", "AB+", "15/12/2026");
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

static void converter_ddmmaaaa(void) {
    char saida[TAM_DATA];
    VERIFICAR(validade_converter_ddmmaaaa("10/12/2026", saida) == 1);
    VERIFICAR(strcmp(saida, "2026-12-10") == 0);
    VERIFICAR(validade_para_int(saida) == 20261210);
    VERIFICAR(validade_converter_ddmmaaaa("05/12/2026", saida) == 1);
    VERIFICAR(validade_para_int(saida) == 20261205);
    VERIFICAR(validade_converter_ddmmaaaa("2026-12-10", saida) == 0);
    VERIFICAR(saida[0] == '\0');
    VERIFICAR(validade_converter_ddmmaaaa("10/13/2026", saida) == 0); /* mês 13 */
    VERIFICAR(validade_converter_ddmmaaaa("1/12/2026", saida) == 0);
    VERIFICAR(validade_converter_ddmmaaaa("aa/12/2026", saida) == 0);
    VERIFICAR(validade_converter_ddmmaaaa(NULL, saida) == 0);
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

static void inserir_no_inicio_meio_e_fim(void) {
    Estoque *estoque = estoque_criar();
    const char *aposInicio[] = {"M2", "M1"};
    const char *aposFim[] = {"M2", "M1", "M3"};
    const char *aposMeio[] = {"M2", "M4", "M1", "M3"};
    inserir(estoque, "M1", "O+", HEMACIAS, "2026-12-10");
    inserir(estoque, "M2", "O+", HEMACIAS, "2026-12-01"); /* início */
    VERIFICAR(ordem_e(estoque, aposInicio, 2));
    inserir(estoque, "M3", "O+", HEMACIAS, "2026-12-20"); /* fim */
    VERIFICAR(ordem_e(estoque, aposFim, 3));
    inserir(estoque, "M4", "O+", HEMACIAS, "2026-12-05"); /* meio */
    VERIFICAR(ordem_e(estoque, aposMeio, 4));
    VERIFICAR(estoque_ordenado_por_validade(estoque));
    estoque_destruir(&estoque);
}

static void um_so_elemento(void) {
    Estoque *estoque = estoque_criar();
    ItemEstoque removido;
    inserir(estoque, "U1", "B+", HEMACIAS, "2026-12-07");
    VERIFICAR(strcmp(estoque_vence_primeiro(estoque)->item.codigo, "U1") == 0);
    VERIFICAR(estoque_dar_baixa_vence_primeiro(estoque, &removido) == ESTOQUE_OK);
    VERIFICAR(strcmp(removido.codigo, "U1") == 0);
    VERIFICAR(estoque->inicio == NULL && estoque->tamanho == 0);
    VERIFICAR(estoque_dar_baixa_vence_primeiro(estoque, &removido) == ESTOQUE_NAO_ENCONTRADO);
    inserir(estoque, "U2", "B+", HEMACIAS, "2026-12-08"); /* lista reutilizável após esvaziar */
    VERIFICAR(estoque->tamanho == 1);
    estoque_destruir(&estoque);
}

static void mistura_com_inserir_da_unidade_1_e_detectada(void) {
    Estoque *estoque = estoque_fora_de_ordem();
    ItemEstoque antigo = novo_item("L0", "O+", HEMACIAS, 1, "2026-11-01");
    VERIFICAR(estoque_ordenado_por_validade(estoque));
    estoque_inserir(estoque, &antigo);                   /* Unidade 1: vai para o fim, por engano */
    VERIFICAR(!estoque_ordenado_por_validade(estoque));  /* a verificação acusa */
    VERIFICAR(estoque_ordenado_por_validade(NULL));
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

/* Código do lote compatível que vence antes, ou "" se não houver. */
static const char *compativel(const Estoque *estoque, const char *receptor, TipoHemocomponente componente) {
    NoEstoque *no = estoque_vence_primeiro_compativel(estoque, receptor, componente);
    return no == NULL ? "" : no->item.codigo;
}

static void vence_primeiro_entre_compativeis(void) {
    Estoque *estoque = estoque_cenario_oficial(); /* 02 O+, 03 A-, 01 O+, 04 AB+ */

    VERIFICAR(strcmp(compativel(estoque, "A+", HEMACIAS), "Bolsa 02") == 0);  /* O+ serve */
    VERIFICAR(strcmp(compativel(estoque, "A-", HEMACIAS), "Bolsa 03") == 0);  /* pula O+ (Rh+) */
    VERIFICAR(strcmp(compativel(estoque, "AB-", HEMACIAS), "Bolsa 03") == 0);
    VERIFICAR(strcmp(compativel(estoque, "AB+", HEMACIAS), "Bolsa 02") == 0); /* recebe de todos */
    VERIFICAR(strcmp(compativel(estoque, "B+", HEMACIAS), "Bolsa 02") == 0);
    VERIFICAR(strcmp(compativel(estoque, "O-", HEMACIAS), "") == 0);          /* nenhum O- */
    VERIFICAR(strcmp(compativel(estoque, "B-", HEMACIAS), "") == 0);
    VERIFICAR(strcmp(compativel(estoque, "A+", PLASMA), "") == 0);            /* filtra o componente */
    VERIFICAR(estoque->tamanho == 4); /* consultar não remove */
    estoque_destruir(&estoque);
}

/* ---------- Ponta a ponta (cenário oficial) ---------- */

static void ponta_a_ponta_cenario_oficial(void) {
    Estoque *estoque = estoque_criar();
    const char *ordemValidade[] = {"Bolsa 02", "Bolsa 03", "Bolsa 01", "Bolsa 04"};
    const char *sobram[] = {"Bolsa 01", "Bolsa 04"};
    const char *esperadoSaida[] = {"Bolsa 02", "Bolsa 03"};
    const char *tipoSaida[] = {"O+", "A-"};
    int bolsasPedidas = 2; /* Pedido: Hospital Restauração, A+, 2 bolsas */
    int i;
    NoEstoque *no;
    char codigo[TAM_CODIGO];

    /* 1. Inserir as 4 bolsas na ordem de cadastro (fora da ordem de validade). */
    VERIFICAR(inserir_bolsa(estoque, "Bolsa 01", "O+", "10/12/2026") == ESTOQUE_OK);
    VERIFICAR(inserir_bolsa(estoque, "Bolsa 02", "O+", "05/12/2026") == ESTOQUE_OK);
    VERIFICAR(inserir_bolsa(estoque, "Bolsa 03", "A-", "08/12/2026") == ESTOQUE_OK);
    VERIFICAR(inserir_bolsa(estoque, "Bolsa 04", "AB+", "15/12/2026") == ESTOQUE_OK);
    VERIFICAR(inserir_bolsa(estoque, "Bolsa 02", "O+", "05/12/2026") == ESTOQUE_CODIGO_DUPLICADO);

    /* 2. Ordem por validade: 02, 03, 01, 04. */
    VERIFICAR(ordem_e(estoque, ordemValidade, 4));
    VERIFICAR(validade_para_int(estoque->inicio->item.validade) == 20261205);

    /* 3. Atender o pedido: filtro de compatíveis para A+ e baixa, duas vezes. */
    for (i = 0; i < bolsasPedidas; i++) {
        no = estoque_vence_primeiro_compativel(estoque, "A+", HEMACIAS);
        VERIFICAR(no != NULL);
        VERIFICAR(strcmp(no->item.codigo, esperadoSaida[i]) == 0);
        VERIFICAR(strcmp(no->item.tipoSanguineo, tipoSaida[i]) == 0);
        strcpy(codigo, no->item.codigo); /* copia: o nó é liberado na baixa */
        VERIFICAR(estoque_retirar(estoque, codigo, 1) == ESTOQUE_OK);
        VERIFICAR(estoque_buscar(estoque, codigo) == NULL);
    }

    /* 4. Sobram a 01 e a 04, ainda em ordem. AB+ não serve para A+. */
    VERIFICAR(ordem_e(estoque, sobram, 2));
    VERIFICAR(estoque_ordenado_por_validade(estoque));
    VERIFICAR(estoque_vence_primeiro_compativel(estoque, "A+", HEMACIAS) == estoque->inicio); /* 01 O+ */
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
    RODAR(converter_ddmmaaaa, "Converter DD/MM/AAAA para AAAA-MM-DD (e AAAAMMDD)");

    teste_secao("Inserir ordenado");
    RODAR(inserir_fora_de_ordem_fica_ordenado, "Inserir fora de ordem fica ordenado por validade");
    RODAR(inserir_no_inicio_meio_e_fim, "Inserir no inicio, no meio e no fim");
    RODAR(validades_iguais_mantem_ordem_de_chegada, "Validades iguais mantem a ordem de chegada");
    RODAR(inserir_invalido_ou_duplicado_e_rejeitado, "Inserir invalido ou duplicado e rejeitado");
    RODAR(mistura_com_inserir_da_unidade_1_e_detectada, "Mistura com o inserir da Unidade 1 e detectada");

    teste_secao("Vence primeiro / dar baixa");
    RODAR(pegar_o_que_vence_antes, "Pegar o lote que vence antes");
    RODAR(dar_baixa_retira_na_ordem_de_validade, "Dar baixa retira na ordem de validade");
    RODAR(lista_vazia, "Lista vazia");
    RODAR(um_so_elemento, "Um so elemento");
    RODAR(retirar_da_unidade_1_mantem_ordem, "Retirar (Unidade 1) do meio mantem a ordem");

    teste_secao("Filtro por tipo compativel");
    RODAR(vence_primeiro_entre_compativeis, "Vence primeiro entre os tipos compativeis");
    RODAR(filtro_sem_compativel_ou_tipo_invalido, "Sem lote compativel ou tipo invalido retorna NULL");

    teste_secao("Ponta a ponta (cenario oficial do grupo)");
    RODAR(ponta_a_ponta_cenario_oficial, "Pedido A+ x2 do Hospital Restauracao: sai 02 (O+), depois 03 (A-)");

    return teste_resumo();
}
