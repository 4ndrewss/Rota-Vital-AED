#include "hash_estoque.h"
#include "compatibilidade.h"
#include "validade.h"
#include "teste.h"

#include <string.h>

/*
 * Testes do índice de estoque por tabela hash (encadeamento separado).
 * Os mesmos casos existem em Java (IndiceEstoqueHash / TesteHashEstoque.java)
 * e devem produzir exatamente os mesmos índices e resultados.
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

static ResultadoHash inserir_bolsa_ddmmaaaa(TabelaHashEstoque *tabela, const char *codigo,
                                            const char *tipo, const char *dataDdMmAaaa) {
    ItemEstoque item = novo_item(codigo, tipo, HEMACIAS, 1, "");
    if (!validade_converter_ddmmaaaa(dataDdMmAaaa, item.validade)) {
        return HASH_PARAMETRO_INVALIDO;
    }
    return hash_inserir(tabela, &item);
}

/* ---------- Montagem de chave e função de espalhamento ---------- */

static void montar_chave_e_espalhamento(void) {
    char chave[TAM_CHAVE_HASH];
    int idx1, idx2;

    VERIFICAR(hash_montar_chave("O+", HEMACIAS, chave) == 1);
    VERIFICAR(strcmp(chave, "O+|Hemacias") == 0);

    idx1 = hash_calcular_indice(chave, HASH_CAPACIDADE_PADRAO);
    idx2 = hash_calcular_indice("O+|Hemacias", HASH_CAPACIDADE_PADRAO);
    VERIFICAR(idx1 >= 0 && idx1 < HASH_CAPACIDADE_PADRAO);
    VERIFICAR(idx1 == idx2); /* determinístico */

    VERIFICAR(hash_montar_chave("XX", HEMACIAS, chave) == 0);
    VERIFICAR(hash_montar_chave("A+", (TipoHemocomponente) 99, chave) == 0);
    VERIFICAR(hash_calcular_indice(NULL, 17) == -1);
    VERIFICAR(hash_calcular_indice("", 17) == -1);
    VERIFICAR(hash_calcular_indice("O+|Hemacias", 0) == -1);
}

/* ---------- Inserir e consultar ---------- */

static void inserir_e_consultar_por_chave(void) {
    TabelaHashEstoque *tabela = hash_criar_padrao();
    ItemEstoque l1 = novo_item("L01", "O+", HEMACIAS, 4, "2026-12-10");
    ItemEstoque l2 = novo_item("L02", "O+", HEMACIAS, 2, "2026-12-05");
    ItemEstoque l3 = novo_item("L03", "O+", PLASMA, 5, "2027-01-15");
    const Estoque *hemaciasO;
    const NoEstoque *primeiro;

    VERIFICAR(hash_inserir(tabela, &l1) == HASH_OK);
    VERIFICAR(hash_inserir(tabela, &l2) == HASH_OK);
    VERIFICAR(hash_inserir(tabela, &l3) == HASH_OK);

    /* Mesmo tipo sanguíneo com componentes diferentes gera chaves distintas. */
    VERIFICAR(tabela->quantidadeChaves == 2);
    VERIFICAR(tabela->totalLotes == 3);

    hemaciasO = hash_consultar(tabela, "O+", HEMACIAS);
    VERIFICAR(hemaciasO != NULL);
    VERIFICAR(hemaciasO->tamanho == 2);
    VERIFICAR(hash_total_disponivel(tabela, "O+", HEMACIAS) == 6);
    VERIFICAR(hash_total_disponivel(tabela, "O+", PLASMA) == 5);
    VERIFICAR(hash_consultar(tabela, "B-", HEMACIAS) == NULL);

    /* Dentro da chave, a ordem por validade é preservada (L02 vence antes de L01). */
    primeiro = hash_vence_primeiro(tabela, "O+", HEMACIAS);
    VERIFICAR(primeiro != NULL);
    VERIFICAR(strcmp(primeiro->item.codigo, "L02") == 0);

    /* Busca direta de lote dentro da chave. */
    VERIFICAR(hash_buscar_lote(tabela, "O+", HEMACIAS, "L01") != NULL);
    VERIFICAR(hash_buscar_lote(tabela, "O+", HEMACIAS, "INEXISTENTE") == NULL);

    hash_destruir(&tabela);
    VERIFICAR(tabela == NULL);
}

static void rejeitar_invalidos_e_duplicado(void) {
    TabelaHashEstoque *tabela = hash_criar_padrao();
    ItemEstoque valido = novo_item("L10", "A-", HEMACIAS, 3, "2026-12-08");
    ItemEstoque duplicado = novo_item("L10", "A-", HEMACIAS, 1, "2026-12-20");
    ItemEstoque tipoRuim = novo_item("L11", "Z+", HEMACIAS, 1, "2026-12-08");

    VERIFICAR(hash_criar(0) == NULL);
    VERIFICAR(hash_inserir(NULL, &valido) == HASH_PARAMETRO_INVALIDO);
    VERIFICAR(hash_inserir(tabela, NULL) == HASH_PARAMETRO_INVALIDO);
    VERIFICAR(hash_inserir(tabela, &tipoRuim) == HASH_PARAMETRO_INVALIDO);

    VERIFICAR(hash_inserir(tabela, &valido) == HASH_OK);
    VERIFICAR(hash_inserir(tabela, &duplicado) == HASH_CODIGO_DUPLICADO);
    VERIFICAR(tabela->totalLotes == 1);

    hash_destruir(&tabela);
}

/* ---------- Tratamento de colisões (encadeamento separado) ---------- */

static void colisoes_forcadas_com_capacidade_pequena(void) {
    /* Com apenas 3 baldes e 8 chaves distintas, colisões são inevitáveis (princípio da casa dos pombos). */
    TabelaHashEstoque *tabela = hash_criar(3);
    const char *tipos[8] = {"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"};
    int i;

    for (i = 0; i < 8; i++) {
        char codigo[TAM_CODIGO];
        ItemEstoque item;
        snprintf(codigo, sizeof(codigo), "COL-%d", i + 1);
        item = novo_item(codigo, tipos[i], HEMACIAS, i + 1, "2026-12-10");
        VERIFICAR(hash_inserir(tabela, &item) == HASH_OK);
    }

    VERIFICAR(tabela->quantidadeChaves == 8);
    VERIFICAR(tabela->totalLotes == 8);
    VERIFICAR(tabela->colisoes >= 5); /* no máximo 3 baldes sem colisão => pelo menos 5 colisões */

    /* Todas as 8 chaves devem continuar acessíveis corretamente apesar das colisões. */
    for (i = 0; i < 8; i++) {
        VERIFICAR(hash_consultar(tabela, tipos[i], HEMACIAS) != NULL);
        VERIFICAR(hash_total_disponivel(tabela, tipos[i], HEMACIAS) == i + 1);
    }

    /* Remover chaves da cadeia (início, meio e fim) não pode perder os vizinhos do mesmo balde. */
    VERIFICAR(hash_remover_chave(tabela, "A+", HEMACIAS) == HASH_OK);
    VERIFICAR(hash_remover_chave(tabela, "AB+", HEMACIAS) == HASH_OK);
    VERIFICAR(hash_remover_chave(tabela, "O-", HEMACIAS) == HASH_OK);
    VERIFICAR(hash_remover_chave(tabela, "A+", HEMACIAS) == HASH_NAO_ENCONTRADO);
    VERIFICAR(tabela->quantidadeChaves == 5);

    VERIFICAR(hash_consultar(tabela, "A+", HEMACIAS) == NULL);
    VERIFICAR(hash_consultar(tabela, "A-", HEMACIAS) != NULL);
    VERIFICAR(hash_consultar(tabela, "B+", HEMACIAS) != NULL);
    VERIFICAR(hash_consultar(tabela, "B-", HEMACIAS) != NULL);
    VERIFICAR(hash_consultar(tabela, "AB-", HEMACIAS) != NULL);
    VERIFICAR(hash_consultar(tabela, "O+", HEMACIAS) != NULL);

    hash_destruir(&tabela);
}

/* ---------- Retirada e limpeza de chave vazia ---------- */

static void retirar_bolsas_e_remover_chave_vazia(void) {
    TabelaHashEstoque *tabela = hash_criar_padrao();
    ItemEstoque item = novo_item("L50", "B+", PLAQUETAS, 3, "2026-12-12");

    VERIFICAR(hash_inserir(tabela, &item) == HASH_OK);
    VERIFICAR(hash_retirar(tabela, "B+", PLAQUETAS, "L50", 5) == HASH_QUANTIDADE_INSUFICIENTE);
    VERIFICAR(hash_retirar(tabela, "B+", PLAQUETAS, "L50", 1) == HASH_OK);
    VERIFICAR(hash_total_disponivel(tabela, "B+", PLAQUETAS) == 2);
    VERIFICAR(tabela->quantidadeChaves == 1);

    /* Retirar o restante zera o lote e remove a entrada da chave na tabela hash. */
    VERIFICAR(hash_retirar(tabela, "B+", PLAQUETAS, "L50", 2) == HASH_OK);
    VERIFICAR(tabela->quantidadeChaves == 0);
    VERIFICAR(tabela->totalLotes == 0);
    VERIFICAR(hash_consultar(tabela, "B+", PLAQUETAS) == NULL);

    hash_destruir(&tabela);
}

/* ---------- Cenário oficial do grupo (integração com matriz + validade) ---------- */

static void cenario_oficial_atender_pedido_a_positivo(void) {
    TabelaHashEstoque *tabela = hash_criar_padrao();
    int passo, t;
    char escolhidas[2][TAM_CODIGO];

    /* Estoque inicial oficial do grupo */
    VERIFICAR(inserir_bolsa_ddmmaaaa(tabela, "Bolsa 01", "O+", "10/12/2026") == HASH_OK);
    VERIFICAR(inserir_bolsa_ddmmaaaa(tabela, "Bolsa 02", "O+", "05/12/2026") == HASH_OK);
    VERIFICAR(inserir_bolsa_ddmmaaaa(tabela, "Bolsa 03", "A-", "08/12/2026") == HASH_OK);
    VERIFICAR(inserir_bolsa_ddmmaaaa(tabela, "Bolsa 04", "AB+", "15/12/2026") == HASH_OK);

    VERIFICAR(tabela->quantidadeChaves == 3); /* O+|HEMACIAS, A-|HEMACIAS, AB+|HEMACIAS */
    VERIFICAR(tabela->totalLotes == 4);

    /* Atender pedido de 2 bolsas A+: consultar tipos compatíveis via matriz + hash. */
    for (passo = 0; passo < 2; passo++) {
        const NoEstoque *melhor = NULL;
        int melhorValidade = 0;

        for (t = 0; t < NUM_TIPOS_SANGUINEOS; t++) {
            const char *tipoDoador = compat_nome_tipo(t);
            const NoEstoque *candidato;
            int dataCandidato;

            if (!compat_pode_doar(tipoDoador, "A+")) {
                continue;
            }
            candidato = hash_vence_primeiro(tabela, tipoDoador, HEMACIAS);
            if (candidato == NULL) {
                continue;
            }
            dataCandidato = validade_para_int(candidato->item.validade);
            if (melhor == NULL || dataCandidato < melhorValidade) {
                melhor = candidato;
                melhorValidade = dataCandidato;
            }
        }

        VERIFICAR(melhor != NULL);
        strncpy(escolhidas[passo], melhor->item.codigo, TAM_CODIGO - 1);
        escolhidas[passo][TAM_CODIGO - 1] = '\0';
        VERIFICAR(hash_retirar(tabela, melhor->item.tipoSanguineo, HEMACIAS,
                               melhor->item.codigo, 1) == HASH_OK);
    }

    /* Deve sair Bolsa 02 (O+, 05/12) e depois Bolsa 03 (A-, 08/12). */
    VERIFICAR(strcmp(escolhidas[0], "Bolsa 02") == 0);
    VERIFICAR(strcmp(escolhidas[1], "Bolsa 03") == 0);

    /* Sobram apenas Bolsa 01 (O+) e Bolsa 04 (AB+). */
    VERIFICAR(tabela->totalLotes == 2);
    VERIFICAR(hash_buscar_lote(tabela, "O+", HEMACIAS, "Bolsa 01") != NULL);
    VERIFICAR(hash_buscar_lote(tabela, "AB+", HEMACIAS, "Bolsa 04") != NULL);
    VERIFICAR(hash_consultar(tabela, "A-", HEMACIAS) == NULL);

    hash_destruir(&tabela);
}

int main(void) {
    teste_titulo("Testes: Indice de estoque por hash");

    teste_secao("Chave e espalhamento");
    RODAR(montar_chave_e_espalhamento, "Montar chave tipo|componente e calcular indice deterministico");

    teste_secao("Inserir e consultar");
    RODAR(inserir_e_consultar_por_chave, "Inserir lotes por chave e consultar mantendo ordem de validade");
    RODAR(rejeitar_invalidos_e_duplicado, "Rejeitar parametros invalidos e codigo duplicado");

    teste_secao("Tratamento de colisoes");
    RODAR(colisoes_forcadas_com_capacidade_pequena, "Encadeamento separado com capacidade 3 e remocao na cadeia");

    teste_secao("Retirada e limpeza");
    RODAR(retirar_bolsas_e_remover_chave_vazia, "Retirada parcial, total e remocao automatica da chave vazia");

    teste_secao("Cenario oficial do grupo");
    RODAR(cenario_oficial_atender_pedido_a_positivo, "Pedido A+ x2 via matriz + hash + validade: sai Bolsa 02 e Bolsa 03");

    return teste_resumo();
}
