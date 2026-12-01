#include "compatibilidade.h"

#include <string.h>

/* Mesma ordem dos índices documentada em compatibilidade.h. */
static const char *NOMES_TIPOS[NUM_TIPOS_SANGUINEOS] = {
    "A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"
};

/*
 * MATRIZ[doador][receptor] = 1 se a doação é compatível (concentrado de hemácias).
 *
 * Regra: o doador não pode ter antígeno (A, B ou Rh/D) que o receptor não tenha.
 * Por isso O- doa para todos (coluna inteira de 1 na linha O-) e AB+ recebe
 * de todos (coluna AB+ inteira de 1).
 *
 * Simplificação do projeto: a mesma matriz vale para plasma e plaquetas,
 * embora na prática esses hemocomponentes tenham regras próprias.
 */
static const int MATRIZ[NUM_TIPOS_SANGUINEOS][NUM_TIPOS_SANGUINEOS] = {
    /* receptor:   A+ A- B+ B- AB+ AB- O+ O-   doador: */
    /* A+  */    { 1, 0, 0, 0, 1,  0,  0, 0 },
    /* A-  */    { 1, 1, 0, 0, 1,  1,  0, 0 },
    /* B+  */    { 0, 0, 1, 0, 1,  0,  0, 0 },
    /* B-  */    { 0, 0, 1, 1, 1,  1,  0, 0 },
    /* AB+ */    { 0, 0, 0, 0, 1,  0,  0, 0 },
    /* AB- */    { 0, 0, 0, 0, 1,  1,  0, 0 },
    /* O+  */    { 1, 0, 1, 0, 1,  0,  1, 0 },
    /* O-  */    { 1, 1, 1, 1, 1,  1,  1, 1 }
};

/* O(1): o laço tem no máximo 8 iterações (número fixo de tipos), cada uma
 * comparando strings de até 3 caracteres. */
int compat_indice_tipo(const char *tipo) {
    int i;
    if (tipo == NULL) {
        return TIPO_INVALIDO;
    }
    for (i = 0; i < NUM_TIPOS_SANGUINEOS; i++) {
        if (strcmp(tipo, NOMES_TIPOS[i]) == 0) {
            return i;
        }
    }
    return TIPO_INVALIDO;
}

/* O(1): acesso direto ao vetor. */
const char *compat_nome_tipo(int indice) {
    if (indice < 0 || indice >= NUM_TIPOS_SANGUINEOS) {
        return NULL;
    }
    return NOMES_TIPOS[indice];
}

/* O(1): validação dos índices + um acesso à matriz. */
int compat_pode_doar_indice(int doador, int receptor) {
    if (doador < 0 || doador >= NUM_TIPOS_SANGUINEOS
        || receptor < 0 || receptor >= NUM_TIPOS_SANGUINEOS) {
        return 0;
    }
    return MATRIZ[doador][receptor];
}

/* O(1): duas conversões O(1) + um acesso à matriz. */
int compat_pode_doar(const char *doador, const char *receptor) {
    return compat_pode_doar_indice(compat_indice_tipo(doador), compat_indice_tipo(receptor));
}
