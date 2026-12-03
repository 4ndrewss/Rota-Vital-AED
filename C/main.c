#include "compatibilidade.h"
#include "hash_estoque.h"
#include "validade.h"
#include "rota.h"

#include <stdio.h>
#include <string.h>

static ItemEstoque novo_lote(const char *codigo, const char *tipo, TipoHemocomponente comp,
                         int qtd, const char *dataDdMmAaaa) {
ItemEstoque item;
memset(&item, 0, sizeof(item));
strncpy(item.codigo, codigo, TAM_CODIGO - 1);
strncpy(item.tipoSanguineo, tipo, TAM_TIPO_SANGUINEO - 1);
item.componente = comp;
item.quantidade = qtd;
validade_converter_ddmmaaaa(dataDdMmAaaa, item.validade);
return item;
}

int main(void) {
TabelaHashEstoque *tabela = hash_criar_padrao();
ItemEstoque l1 = novo_lote("Bolsa 01", "O+", HEMACIAS, 1, "10/12/2026");
ItemEstoque l2 = novo_lote("Bolsa 02", "O+", HEMACIAS, 1, "05/12/2026");
ItemEstoque l3 = novo_lote("Bolsa 03", "A-", HEMACIAS, 1, "08/12/2026");
ItemEstoque l4 = novo_lote("Bolsa 04", "AB+", HEMACIAS, 1, "15/12/2026");
Ponto origem = { "Hemocentro", 0.0, 0.0 };
Ponto hospitais[3] = {
    { "Hospital Restauracao", 10.0, 20.0 },
    { "Hospital Portugues", 15.0, 5.0 },
    { "Hospital Oswaldo Cruz", 5.0, 12.0 }
};
ResultadoRota rota;
int t, passo;

if (tabela == NULL) {
    return 1;
}

hash_inserir(tabela, &l1);
hash_inserir(tabela, &l2);
hash_inserir(tabela, &l3);
hash_inserir(tabela, &l4);

printf("=== Demonstracao Integrada em C: Pedido A+ (2 bolsas de Hemacias) ===\n\n");
printf("Tipos doadores compativeis com A+: ");
for (t = 0; t < NUM_TIPOS_SANGUINEOS; t++) {
    const char *doador = compat_nome_tipo(t);
    if (compat_pode_doar(doador, "A+")) {
        printf("%s ", doador);
    }
}
printf("\n\n");

for (passo = 0; passo < 2; passo++) {
    const NoEstoque *melhor = NULL;
    int menorVal = 0;

    for (t = 0; t < NUM_TIPOS_SANGUINEOS; t++) {
        const char *doador = compat_nome_tipo(t);
        const NoEstoque *cand;
        int val;

        if (!compat_pode_doar(doador, "A+")) {
            continue;
        }
        cand = hash_vence_primeiro(tabela, doador, HEMACIAS);
        if (cand == NULL) {
            continue;
        }
        val = validade_para_int(cand->item.validade);
        if (melhor == NULL || val < menorVal) {
            melhor = cand;
            menorVal = val;
        }
    }

    if (melhor != NULL) {
        char cod[TAM_CODIGO];
        char tipo[TAM_TIPO_SANGUINEO];
        strncpy(cod, melhor->item.codigo, TAM_CODIGO - 1);
        cod[TAM_CODIGO - 1] = '\0';
        strncpy(tipo, melhor->item.tipoSanguineo, TAM_TIPO_SANGUINEO - 1);
        tipo[TAM_TIPO_SANGUINEO - 1] = '\0';
        printf("Baixa %d: %s (tipo %s, validade %s)\n", passo + 1, cod, tipo, melhor->item.validade);
        hash_retirar(tabela, tipo, HEMACIAS, cod, 1);
    }
}

printf("\n");
if (rota_vizinho_mais_proximo(origem, hospitais, 3, &rota) == ROTA_OK) {
    rota_imprimir(&rota);
    rota_destruir(&rota);
}

hash_destruir(&tabela);
return 0;
}