#include "validade.h"
#include "compatibilidade.h"

#include <stdlib.h>
#include <string.h>

/* O(1): data_valida e a conversão olham um número fixo de caracteres. */
int validade_para_int(const char *data) {
    int ano, mes, dia;
    if (!data_valida(data)) {
        return -1;
    }
    ano = (data[0] - '0') * 1000 + (data[1] - '0') * 100 + (data[2] - '0') * 10 + (data[3] - '0');
    mes = (data[5] - '0') * 10 + (data[6] - '0');
    dia = (data[8] - '0') * 10 + (data[9] - '0');
    return ano * 10000 + mes * 100 + dia; /* AAAAMMDD */
}

/* O(1): copia um número fixo de caracteres ("DD/MM/AAAA" -> "AAAA-MM-DD"). */
int validade_converter_ddmmaaaa(const char *entrada, char saida[TAM_DATA]) {
    if (saida == NULL) {
        return 0;
    }
    saida[0] = '\0';
    if (entrada == NULL || strlen(entrada) != 10 || entrada[2] != '/' || entrada[5] != '/') {
        return 0;
    }
    memcpy(saida, entrada + 6, 4);     /* AAAA */
    saida[4] = '-';
    memcpy(saida + 5, entrada + 3, 2); /* MM */
    saida[7] = '-';
    memcpy(saida + 8, entrada, 2);     /* DD */
    saida[10] = '\0';
    if (!data_valida(saida)) {         /* dígitos, mês 1-12 e dia 1-31 */
        saida[0] = '\0';
        return 0;
    }
    return 1;
}

/* O(n): um laço pela lista comparando cada nó com o seguinte. */
int estoque_ordenado_por_validade(const Estoque *estoque) {
    NoEstoque *atual;
    if (estoque == NULL) {
        return 1;
    }
    for (atual = estoque->inicio; atual != NULL && atual->proximo != NULL; atual = atual->proximo) {
        if (validade_para_int(atual->item.validade) > validade_para_int(atual->proximo->item.validade)) {
            return 0;
        }
    }
    return 1;
}

/* O(n): estoque_buscar (duplicado) percorre a lista uma vez e o laço de
 * posição percorre no máximo n nós; O(n) + O(n) = O(n). */
ResultadoEstoque estoque_inserir_por_validade(Estoque *estoque, const ItemEstoque *item) {
    NoEstoque *novo;
    NoEstoque *anterior;
    int dataNovo;

    if (estoque == NULL || item == NULL || !estoque_item_valido(item)) {
        return ESTOQUE_PARAMETRO_INVALIDO;
    }
    if (estoque_buscar(estoque, item->codigo) != NULL) {
        return ESTOQUE_CODIGO_DUPLICADO;
    }

    novo = (NoEstoque *) malloc(sizeof(NoEstoque));
    if (novo == NULL) {
        return ESTOQUE_ERRO_MEMORIA;
    }
    novo->item = *item;
    dataNovo = validade_para_int(item->validade);

    /* Lista vazia ou novo vence ANTES do primeiro: vira a cabeça.
     * (< estrito: com data igual, o que já estava continua na frente.) */
    if (estoque->inicio == NULL || dataNovo < validade_para_int(estoque->inicio->item.validade)) {
        novo->proximo = estoque->inicio;
        estoque->inicio = novo;
    } else {
        /* Avança enquanto o próximo vencer antes ou no mesmo dia do novo. */
        anterior = estoque->inicio;
        while (anterior->proximo != NULL
               && validade_para_int(anterior->proximo->item.validade) <= dataNovo) {
            anterior = anterior->proximo;
        }
        novo->proximo = anterior->proximo;
        anterior->proximo = novo;
    }
    estoque->tamanho++;
    return ESTOQUE_OK;
}

/* O(1): a lista está ordenada, o que vence antes é a cabeça. */
NoEstoque *estoque_vence_primeiro(const Estoque *estoque) {
    if (estoque == NULL) {
        return NULL;
    }
    return estoque->inicio;
}

/* O(1): só religa a cabeça e libera um nó, sem laço. */
ResultadoEstoque estoque_dar_baixa_vence_primeiro(Estoque *estoque, ItemEstoque *removido) {
    NoEstoque *primeiro;

    if (estoque == NULL) {
        return ESTOQUE_PARAMETRO_INVALIDO;
    }
    primeiro = estoque->inicio;
    if (primeiro == NULL) {
        return ESTOQUE_NAO_ENCONTRADO;
    }
    if (removido != NULL) {
        *removido = primeiro->item; /* copia antes do free */
    }
    estoque->inicio = primeiro->proximo;
    free(primeiro);
    estoque->tamanho--;
    return ESTOQUE_OK;
}

/* O(n) no pior caso: um laço pela lista, e cada nó faz uma consulta O(1)
 * à matriz. Para no primeiro compatível (melhor caso O(1)). */
NoEstoque *estoque_vence_primeiro_compativel(const Estoque *estoque, const char *tipoReceptor,
                                             TipoHemocomponente componente) {
    NoEstoque *atual;
    int receptor;

    if (estoque == NULL) {
        return NULL;
    }
    receptor = compat_indice_tipo(tipoReceptor);
    if (receptor == TIPO_INVALIDO) {
        return NULL;
    }
    for (atual = estoque->inicio; atual != NULL; atual = atual->proximo) {
        if (atual->item.componente == componente
            && compat_pode_doar_indice(compat_indice_tipo(atual->item.tipoSanguineo), receptor)) {
            return atual;
        }
    }
    return NULL;
}
