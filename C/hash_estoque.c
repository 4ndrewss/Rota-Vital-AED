#include "hash_estoque.h"
#include "validade.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Converte ResultadoEstoque em ResultadoHash para manter os erros consistentes. O(1). */
static ResultadoHash traduzir_resultado_estoque(ResultadoEstoque res) {
    switch (res) {
        case ESTOQUE_OK:                      return HASH_OK;
        case ESTOQUE_ERRO_MEMORIA:            return HASH_ERRO_MEMORIA;
        case ESTOQUE_PARAMETRO_INVALIDO:      return HASH_PARAMETRO_INVALIDO;
        case ESTOQUE_CODIGO_DUPLICADO:        return HASH_CODIGO_DUPLICADO;
        case ESTOQUE_NAO_ENCONTRADO:          return HASH_NAO_ENCONTRADO;
        case ESTOQUE_QUANTIDADE_INSUFICIENTE: return HASH_QUANTIDADE_INSUFICIENTE;
        default:                              return HASH_PARAMETRO_INVALIDO;
    }
}

/* Procura uma entrada pela chave já montada no balde correspondente.
 * Complexidade: caso médio O(1 + α); pior caso O(k) (um laço pela cadeia do balde). */
static EntradaHash *buscar_entrada(const TabelaHashEstoque *tabela, const char *chave, int *indiceOut) {
    int indice;
    EntradaHash *atual;

    indice = hash_calcular_indice(chave, tabela->capacidade);
    if (indice < 0) {
        return NULL;
    }
    if (indiceOut != NULL) {
        *indiceOut = indice;
    }
    for (atual = tabela->baldes[indice]; atual != NULL; atual = atual->proximo) {
        if (strcmp(atual->chave, chave) == 0) {
            return atual;
        }
    }
    return NULL;
}

/* O(1): formata "<tipoSanguineo>|<componente>" em tamanho fixo. */
int hash_montar_chave(const char *tipoSanguineo, TipoHemocomponente componente,
                      char saida[TAM_CHAVE_HASH]) {
    if (saida == NULL) {
        return 0;
    }
    saida[0] = '\0';
    if (!tipo_sanguineo_valido(tipoSanguineo) || !componente_valido(componente)) {
        return 0;
    }
    snprintf(saida, TAM_CHAVE_HASH, "%s|%s", tipoSanguineo, nome_componente(componente));
    return 1;
}

/* O(c) no tamanho da chave; no domínio c <= 19, logo O(1).
 * Aritmética modular com unsigned long garante o mesmo índice que long em Java. */
int hash_calcular_indice(const char *chave, int capacidade) {
    unsigned long hash = 0;
    int i;

    if (chave == NULL || chave[0] == '\0' || capacidade <= 0) {
        return -1;
    }
    for (i = 0; chave[i] != '\0'; i++) {
        hash = (hash * 31UL + (unsigned char) chave[i]) % (unsigned long) capacidade;
    }
    return (int) hash;
}

/* O(m): calloc aloca e zera os `capacidade` ponteiros de baldes. */
TabelaHashEstoque *hash_criar(int capacidade) {
    TabelaHashEstoque *tabela;

    if (capacidade <= 0) {
        return NULL;
    }
    tabela = (TabelaHashEstoque *) malloc(sizeof(TabelaHashEstoque));
    if (tabela == NULL) {
        return NULL;
    }
    tabela->baldes = (EntradaHash **) calloc((size_t) capacidade, sizeof(EntradaHash *));
    if (tabela->baldes == NULL) {
        free(tabela);
        return NULL;
    }
    tabela->capacidade = capacidade;
    tabela->quantidadeChaves = 0;
    tabela->totalLotes = 0;
    tabela->colisoes = 0;
    return tabela;
}

/* O(1): capacidade fixa HASH_CAPACIDADE_PADRAO (17). */
TabelaHashEstoque *hash_criar_padrao(void) {
    return hash_criar(HASH_CAPACIDADE_PADRAO);
}

/* O(m + n): percorre os m baldes e libera cada entrada e seus lotes. */
void hash_destruir(TabelaHashEstoque **tabela) {
    int i;
    EntradaHash *atual;
    EntradaHash *proximo;

    if (tabela == NULL || *tabela == NULL) {
        return;
    }
    for (i = 0; i < (*tabela)->capacidade; i++) {
        atual = (*tabela)->baldes[i];
        while (atual != NULL) {
            proximo = atual->proximo;
            estoque_destruir(&atual->lotes);
            free(atual);
            atual = proximo;
        }
    }
    free((*tabela)->baldes);
    free(*tabela);
    *tabela = NULL;
}

/* Caso médio: O(1 + α + l); pior caso: O(k + l). */
ResultadoHash hash_inserir(TabelaHashEstoque *tabela, const ItemEstoque *item) {
    char chave[TAM_CHAVE_HASH];
    int indice = 0;
    EntradaHash *entrada;
    ResultadoEstoque res;

    if (tabela == NULL || item == NULL || !estoque_item_valido(item)) {
        return HASH_PARAMETRO_INVALIDO;
    }
    if (!hash_montar_chave(item->tipoSanguineo, item->componente, chave)) {
        return HASH_PARAMETRO_INVALIDO;
    }

    entrada = buscar_entrada(tabela, chave, &indice);
    if (entrada != NULL) {
        res = estoque_inserir_por_validade(entrada->lotes, item);
        if (res == ESTOQUE_OK) {
            tabela->totalLotes++;
        }
        return traduzir_resultado_estoque(res);
    }

    /* Chave ainda não existe: cria nova entrada e encadeia no balde. */
    entrada = (EntradaHash *) malloc(sizeof(EntradaHash));
    if (entrada == NULL) {
        return HASH_ERRO_MEMORIA;
    }
    entrada->lotes = estoque_criar();
    if (entrada->lotes == NULL) {
        free(entrada);
        return HASH_ERRO_MEMORIA;
    }
    strncpy(entrada->chave, chave, TAM_CHAVE_HASH - 1);
    entrada->chave[TAM_CHAVE_HASH - 1] = '\0';

    res = estoque_inserir_por_validade(entrada->lotes, item);
    if (res != ESTOQUE_OK) {
        estoque_destruir(&entrada->lotes);
        free(entrada);
        return traduzir_resultado_estoque(res);
    }

    /* Se o balde já tinha outra entrada, ocorreu colisão. */
    if (tabela->baldes[indice] != NULL) {
        tabela->colisoes++;
    }
    entrada->proximo = tabela->baldes[indice];
    tabela->baldes[indice] = entrada;
    tabela->quantidadeChaves++;
    tabela->totalLotes++;
    return HASH_OK;
}

/* Caso médio: O(1 + α); pior caso: O(k). */
const Estoque *hash_consultar(const TabelaHashEstoque *tabela, const char *tipoSanguineo,
                              TipoHemocomponente componente) {
    char chave[TAM_CHAVE_HASH];
    EntradaHash *entrada;

    if (tabela == NULL || !hash_montar_chave(tipoSanguineo, componente, chave)) {
        return NULL;
    }
    entrada = buscar_entrada(tabela, chave, NULL);
    return entrada != NULL ? entrada->lotes : NULL;
}

/* Caso médio: O(1 + α); pior caso: O(k). */
const NoEstoque *hash_vence_primeiro(const TabelaHashEstoque *tabela, const char *tipoSanguineo,
                                     TipoHemocomponente componente) {
    const Estoque *lotes = hash_consultar(tabela, tipoSanguineo, componente);
    if (lotes == NULL) {
        return NULL;
    }
    return estoque_vence_primeiro(lotes);
}

/* Caso médio: O(1 + α + l); pior caso: O(k + l). */
const NoEstoque *hash_buscar_lote(const TabelaHashEstoque *tabela, const char *tipoSanguineo,
                                  TipoHemocomponente componente, const char *codigo) {
    const Estoque *lotes = hash_consultar(tabela, tipoSanguineo, componente);
    if (lotes == NULL || codigo == NULL) {
        return NULL;
    }
    return estoque_buscar(lotes, codigo);
}

/* Remove uma entrada específica da cadeia do balde e libera sua memória. O(1 + α) médio. */
static void desvincular_entrada(TabelaHashEstoque *tabela, int indice, EntradaHash *alvo) {
    EntradaHash *anterior = NULL;
    EntradaHash *atual = tabela->baldes[indice];

    while (atual != NULL && atual != alvo) {
        anterior = atual;
        atual = atual->proximo;
    }
    if (atual == NULL) {
        return;
    }
    if (anterior == NULL) {
        tabela->baldes[indice] = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }
    estoque_destruir(&atual->lotes);
    free(atual);
    tabela->quantidadeChaves--;
}

/* Caso médio: O(1 + α + l); pior caso: O(k + l). */
ResultadoHash hash_retirar(TabelaHashEstoque *tabela, const char *tipoSanguineo,
                           TipoHemocomponente componente, const char *codigo, int quantidade) {
    char chave[TAM_CHAVE_HASH];
    int indice = 0;
    int tamanhoAntes;
    EntradaHash *entrada;
    ResultadoEstoque res;

    if (tabela == NULL || codigo == NULL || quantidade <= 0) {
        return HASH_PARAMETRO_INVALIDO;
    }
    if (!hash_montar_chave(tipoSanguineo, componente, chave)) {
        return HASH_PARAMETRO_INVALIDO;
    }

    entrada = buscar_entrada(tabela, chave, &indice);
    if (entrada == NULL) {
        return HASH_NAO_ENCONTRADO;
    }

    tamanhoAntes = entrada->lotes->tamanho;
    res = estoque_retirar(entrada->lotes, codigo, quantidade);
    if (res != ESTOQUE_OK) {
        return traduzir_resultado_estoque(res);
    }

    if (entrada->lotes->tamanho < tamanhoAntes) {
        tabela->totalLotes--;
    }
    if (entrada->lotes->tamanho == 0) {
        desvincular_entrada(tabela, indice, entrada);
    }
    return HASH_OK;
}

/* Caso médio: O(1 + α + l); pior caso: O(k + l). */
ResultadoHash hash_remover_chave(TabelaHashEstoque *tabela, const char *tipoSanguineo,
                                 TipoHemocomponente componente) {
    char chave[TAM_CHAVE_HASH];
    int indice = 0;
    EntradaHash *entrada;

    if (tabela == NULL || !hash_montar_chave(tipoSanguineo, componente, chave)) {
        return HASH_PARAMETRO_INVALIDO;
    }
    entrada = buscar_entrada(tabela, chave, &indice);
    if (entrada == NULL) {
        return HASH_NAO_ENCONTRADO;
    }

    tabela->totalLotes -= entrada->lotes->tamanho;
    desvincular_entrada(tabela, indice, entrada);
    return HASH_OK;
}

/* Caso médio: O(1 + α + l); pior caso: O(k + l). */
int hash_total_disponivel(const TabelaHashEstoque *tabela, const char *tipoSanguineo,
                          TipoHemocomponente componente) {
    const Estoque *lotes = hash_consultar(tabela, tipoSanguineo, componente);
    if (lotes == NULL) {
        return 0;
    }
    return estoque_total_disponivel(lotes, tipoSanguineo, componente);
}

void hash_imprimir(const TabelaHashEstoque *tabela) {
    int i;
    EntradaHash *entrada;

    if (tabela == NULL) {
        printf("(tabela hash nula)\n");
        return;
    }
    printf("Tabela Hash de Estoque (capacidade=%d, chaves=%d, lotes=%d, colisoes=%d):\n",
           tabela->capacidade, tabela->quantidadeChaves, tabela->totalLotes, tabela->colisoes);
    for (i = 0; i < tabela->capacidade; i++) {
        if (tabela->baldes[i] == NULL) {
            continue;
        }
        printf("  Balde [%d]:", i);
        for (entrada = tabela->baldes[i]; entrada != NULL; entrada = entrada->proximo) {
            printf(" %s (%d lote(s)) ->", entrada->chave, entrada->lotes->tamanho);
        }
        printf(" NULL\n");
    }
}

const char *hash_mensagem(ResultadoHash resultado) {
    switch (resultado) {
        case HASH_OK:                      return "OK";
        case HASH_ERRO_MEMORIA:            return "Erro de memoria";
        case HASH_PARAMETRO_INVALIDO:      return "Parametro invalido";
        case HASH_CODIGO_DUPLICADO:        return "Codigo de lote ja cadastrado na chave";
        case HASH_NAO_ENCONTRADO:          return "Chave ou lote nao encontrado";
        case HASH_QUANTIDADE_INSUFICIENTE: return "Quantidade insuficiente em estoque";
        default:                           return "Erro desconhecido";
    }
}
