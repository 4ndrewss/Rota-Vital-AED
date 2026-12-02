#ifndef HASH_ESTOQUE_H
#define HASH_ESTOQUE_H

/*
 * Índice de estoque por tabela hash com encadeamento separado (separate chaining).
 *
 * ESCOLHA DA CHAVE:
 *   A chave é a combinação "<tipoSanguineo>|<componente>" (ex.: "O+|Hemacias",
 *   "A-|Hemacias", "AB+|Plasma"), e NÃO o código do lote.
 *
 *   Justificativa: no fluxo de atendimento do Rota Vital, um pedido hospitalar
 *   informa o tipo sanguíneo do receptor e o hemocomponente desejado — nunca o
 *   código interno de um lote. Com a chave composta, após consultar os tipos
 *   doadores compatíveis na matriz ABO/Rh, o sistema localiza diretamente em
 *   O(1) médio o grupo de lotes daquele (tipo, componente), sem varrer todo o
 *   estoque. Dentro de cada entrada da hash, os lotes ficam na lista encadeada
 *   Estoque (Unidade 1) mantida ordenada por validade (Unidade 2), de modo que
 *   obter o lote que vence primeiro também é O(1) médio.
 *
 * FUNÇÃO DE ESPALHAMENTO:
 *   Hash polinomial de base 31 com módulo a cada caractere:
 *     h = (h * 31 + (unsigned char) chave[i]) % capacidade
 *   Usar módulo a cada passo evita overflow e garante exatamente o mesmo índice
 *   na versão em C e na versão em Java. A capacidade padrão é 17 (número primo,
 *   que reduz agrupamento de chaves nos mesmos baldes).
 *
 * TRATAMENTO DE COLISÃO:
 *   Encadeamento separado: cada posição do vetor `baldes` aponta para uma lista
 *   encadeada de `EntradaHash`. Quando duas chaves diferentes caem no mesmo
 *   índice, a nova entrada é encadeada no mesmo balde (contabilizada em `colisoes`).
 *
 * COMPLEXIDADE (m = capacidade, k = chaves distintas, α = k/m fator de carga):
 *   - Função hash: O(1) no domínio (chaves têm no máximo 19 caracteres).
 *   - Consulta / vence primeiro: O(1 + α) no caso médio; O(k) no pior caso
 *     (se todas as chaves colidirem no mesmo balde).
 *   - Inserção de lote: O(1 + α + l), onde l é o número de lotes naquela chave
 *     (inserção ordenada por validade); pior caso O(k + l).
 *   - Remoção de chave: O(1 + α) no caso médio; O(k) no pior caso.
 */

#include "estoque.h"

#define HASH_CAPACIDADE_PADRAO 17
#define TAM_CHAVE_HASH 32 /* "AB+|CRIOPRECIPITADO" (19) + '\0' com folga */

typedef struct EntradaHash {
    char chave[TAM_CHAVE_HASH];   /* "<tipoSanguineo>|<componente>" */
    Estoque *lotes;               /* lista encadeada ordenada por validade (Unidade 2) */
    struct EntradaHash *proximo;  /* encadeamento separado para colisões no mesmo balde */
} EntradaHash;

typedef struct {
    EntradaHash **baldes;         /* vetor dinâmico de ponteiros para listas de entradas */
    int capacidade;               /* número de baldes (m) */
    int quantidadeChaves;         /* número de chaves distintas presentes (k) */
    int totalLotes;               /* soma dos lotes em todas as chaves */
    int colisoes;                 /* quantas inserções de chave nova caíram em balde ocupado */
} TabelaHashEstoque;

typedef enum {
    HASH_OK = 0,
    HASH_ERRO_MEMORIA,
    HASH_PARAMETRO_INVALIDO,
    HASH_CODIGO_DUPLICADO,
    HASH_NAO_ENCONTRADO,
    HASH_QUANTIDADE_INSUFICIENTE
} ResultadoHash;

/* Monta a chave "<tipoSanguineo>|<componente>" em `saida` (ex.: "O+|Hemacias").
 * Retorna 1 se montou; 0 se tipo ou componente forem inválidos ou saida == NULL.
 * Complexidade: O(1) (tamanhos limitados por constantes do domínio). */
int hash_montar_chave(const char *tipoSanguineo, TipoHemocomponente componente,
                      char saida[TAM_CHAVE_HASH]);

/* Função de espalhamento polinomial (base 31) sobre `chave`, retornando índice em
 * 0..(capacidade - 1), ou -1 se chave == NULL, vazia ou capacidade <= 0.
 * Complexidade: O(c) no tamanho da chave; O(1) para as chaves do domínio (<= 19 chars). */
int hash_calcular_indice(const char *chave, int capacidade);

/* Aloca uma tabela hash vazia com `capacidade` baldes (se <= 0, retorna NULL).
 * Complexidade: O(m), onde m = capacidade (inicialização dos ponteiros dos baldes). */
TabelaHashEstoque *hash_criar(int capacidade);

/* Aloca uma tabela hash com HASH_CAPACIDADE_PADRAO (17) baldes. Complexidade: O(1). */
TabelaHashEstoque *hash_criar_padrao(void);

/* Libera todos os estoques internos, entradas, vetor de baldes e a própria tabela.
 * Deixa *tabela == NULL. Complexidade: O(m + n), onde n é o total de lotes. */
void hash_destruir(TabelaHashEstoque **tabela);

/* Insere um lote na tabela hash, mantendo os lotes daquela chave ordenados por validade.
 * Se a chave já existe no balde, reutiliza a entrada; se é nova e o balde já tem
 * outra entrada, trata a colisão por encadeamento separado e incrementa `colisoes`.
 * Complexidade: caso médio O(1 + α + l); pior caso O(k + l). */
ResultadoHash hash_inserir(TabelaHashEstoque *tabela, const ItemEstoque *item);

/* Consulta a lista de lotes (ordenada por validade) para (tipoSanguineo, componente).
 * Retorna NULL se não houver lotes para a chave ou se os parâmetros forem inválidos.
 * Complexidade: caso médio O(1 + α); pior caso O(k). */
const Estoque *hash_consultar(const TabelaHashEstoque *tabela, const char *tipoSanguineo,
                              TipoHemocomponente componente);

/* Retorna o lote que vence primeiro para (tipoSanguineo, componente), ou NULL.
 * Como a lista interna está ordenada por validade, o primeiro nó já é o mais próximo.
 * Complexidade: caso médio O(1 + α); pior caso O(k). */
const NoEstoque *hash_vence_primeiro(const TabelaHashEstoque *tabela, const char *tipoSanguineo,
                                     TipoHemocomponente componente);

/* Busca um lote específico pelo código dentro da chave (tipoSanguineo, componente).
 * Retorna o nó correspondente ou NULL se não existir.
 * Complexidade: caso médio O(1 + α + l); pior caso O(k + l). */
const NoEstoque *hash_buscar_lote(const TabelaHashEstoque *tabela, const char *tipoSanguineo,
                                  TipoHemocomponente componente, const char *codigo);

/* Dá baixa em `quantidade` bolsas de um lote específico dentro da chave.
 * Se o lote zerar, é removido da lista; se a chave ficar sem nenhum lote,
 * a EntradaHash é removida do balde e liberada com free.
 * Complexidade: caso médio O(1 + α + l); pior caso O(k + l). */
ResultadoHash hash_retirar(TabelaHashEstoque *tabela, const char *tipoSanguineo,
                           TipoHemocomponente componente, const char *codigo, int quantidade);

/* Remove toda a entrada (e todos os lotes) de uma chave da tabela hash.
 * Retorna HASH_NAO_ENCONTRADO se a chave não existir.
 * Complexidade: caso médio O(1 + α + l); pior caso O(k + l). */
ResultadoHash hash_remover_chave(TabelaHashEstoque *tabela, const char *tipoSanguineo,
                                 TipoHemocomponente componente);

/* Soma as bolsas disponíveis para (tipoSanguineo, componente). Retorna 0 se não houver.
 * Complexidade: caso médio O(1 + α + l); pior caso O(k + l). */
int hash_total_disponivel(const TabelaHashEstoque *tabela, const char *tipoSanguineo,
                          TipoHemocomponente componente);

void hash_imprimir(const TabelaHashEstoque *tabela);

const char *hash_mensagem(ResultadoHash resultado);

#endif
