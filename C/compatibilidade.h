#ifndef COMPATIBILIDADE_H
#define COMPATIBILIDADE_H

/*
 * Compatibilidade ABO/Rh: matriz 8x8 doador x receptor (concentrado de hemácias).
 *
 * Índices da matriz (mesma ordem de TIPOS_SANGUINEOS em comum.c):
 *   0=A+  1=A-  2=B+  3=B-  4=AB+  5=AB-  6=O+  7=O-
 *
 * SIMPLIFICAÇÃO: plasma e plaquetas têm regras próprias (no plasma a lógica
 * ABO é praticamente invertida: AB é o doador universal). Neste projeto usamos
 * a mesma matriz das hemácias para todos os hemocomponentes.
 */

#define NUM_TIPOS_SANGUINEOS 8
#define TIPO_INVALIDO (-1)

/* Converte o texto ("O-", "AB+", ...) no índice da matriz (0 a 7).
 * Retorna TIPO_INVALIDO (-1) para NULL ou texto que não é um dos 8 tipos.
 * Complexidade: O(1), compara com no máximo 8 tipos fixos. */
int compat_indice_tipo(const char *tipo);

/* Texto do tipo de um índice ("A+", ...), ou NULL se o índice for inválido. O(1). */
const char *compat_nome_tipo(int indice);

/* 1 se o doador pode doar para o receptor, 0 caso contrário.
 * Índices fora de 0..7 retornam 0. Complexidade: O(1), um acesso à matriz. */
int compat_pode_doar_indice(int doador, int receptor);

/* Mesma consulta a partir do texto. Tipo inválido em qualquer lado retorna 0.
 * Para distinguir "incompatível" de "tipo inválido", use compat_indice_tipo antes.
 * Complexidade: O(1) (duas conversões O(1) + um acesso à matriz). */
int compat_pode_doar(const char *doador, const char *receptor);

#endif
