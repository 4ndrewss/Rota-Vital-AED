#ifndef VALIDADE_H
#define VALIDADE_H

/*
 * Prioridade por validade: o que vence primeiro sai primeiro.
 *
 * Usa a mesma lista encadeada da Unidade 1 (Estoque / NoEstoque de estoque.h),
 * mas mantida ORDENADA por validade: o lote com a data mais próxima fica em
 * `estoque->inicio`. Assim, achar e retirar o lote que vence antes é O(1).
 *
 * ATENÇÃO: num estoque usado por prioridade de validade, insira SEMPRE com
 * estoque_inserir_por_validade. O estoque_inserir da Unidade 1 põe no fim e
 * quebraria a ordem. estoque_remover e estoque_retirar podem ser usados
 * normalmente: tirar um nó não desordena a lista.
 *
 * Comparação de datas: a validade "AAAA-MM-DD" vira o inteiro AAAAMMDD
 * (ex.: "2026-12-01" -> 20261201). Como ano, mês e dia ocupam casas decimais
 * fixas, comparar os inteiros com < e > dá a mesma ordem cronológica.
 */

#include "estoque.h"

/* Converte "AAAA-MM-DD" no inteiro AAAAMMDD. Retorna -1 se a data for inválida.
 * Complexidade: O(1) (formato de tamanho fixo). */
int validade_para_int(const char *data);

/* Insere uma cópia de `item` mantendo a lista ordenada por validade
 * (mais próxima no início). Validades iguais: o novo entra DEPOIS dos que já
 * existem com a mesma data (quem chegou antes sai antes).
 * Mesmos códigos de retorno de estoque_inserir.
 * Complexidade: O(n): um laço percorre a lista para achar a posição
 * (mais um O(n) da checagem de código duplicado, reaproveitada da Unidade 1). */
ResultadoEstoque estoque_inserir_por_validade(Estoque *estoque, const ItemEstoque *item);

/* Lote que vence antes (o primeiro da lista), ou NULL se o estoque estiver vazio.
 * Não remove nada. Complexidade: O(1). */
NoEstoque *estoque_vence_primeiro(const Estoque *estoque);

/* Retira (dá baixa em) o lote inteiro que vence antes: tira o primeiro nó da
 * lista e o libera com free. Se `removido` não for NULL, recebe uma cópia do
 * item antes da liberação. Retorna ESTOQUE_NAO_ENCONTRADO se estiver vazio.
 * Complexidade: O(1). */
ResultadoEstoque estoque_dar_baixa_vence_primeiro(Estoque *estoque, ItemEstoque *removido);

/* Para a integração: entre os lotes do hemocomponente pedido cujo tipo pode
 * doar para `tipoReceptor` (matriz de compatibilidade.h), devolve o que vence
 * antes, ou NULL se não houver (ou se o tipo do receptor for inválido).
 * Como a lista está ordenada, o primeiro compatível encontrado é o que vence antes.
 * Para dar baixa, use estoque_retirar(estoque, no->item.codigo, quantidade).
 * Complexidade: O(n) no pior caso (um laço pela lista, consulta O(1) à matriz por nó). */
NoEstoque *estoque_vence_primeiro_compativel(const Estoque *estoque, const char *tipoReceptor,
                                             TipoHemocomponente componente);

#endif
