#include "compatibilidade.h"
#include "teste.h"

/*
 * Testes da matriz de compatibilidade ABO/Rh.
 * Os mesmos casos existem em Java (TesteCompatibilidade.java) e devem dar o mesmo resultado.
 */

static const char *TODOS[] = {"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"};

/* Regra independente da matriz, usada para conferi-la: o doador não pode ter
 * antígeno (A, B, Rh) que o receptor não tenha. Índices: 0=A+ 1=A- 2=B+ 3=B- 4=AB+ 5=AB- 6=O+ 7=O- */
static int tem_a(int i)  { return i == 0 || i == 1 || i == 4 || i == 5; }
static int tem_b(int i)  { return i == 2 || i == 3 || i == 4 || i == 5; }
static int tem_rh(int i) { return i % 2 == 0; }

static int regra_antigenos(int d, int r) {
    return (!tem_a(d) || tem_a(r)) && (!tem_b(d) || tem_b(r)) && (!tem_rh(d) || tem_rh(r));
}

/* ---------- Conversão texto -> índice ---------- */

static void converter_texto_em_indice(void) {
    int i;
    for (i = 0; i < NUM_TIPOS_SANGUINEOS; i++) {
        VERIFICAR(compat_indice_tipo(TODOS[i]) == i);
        VERIFICAR(compat_indice_tipo(compat_nome_tipo(i)) == i); /* ida e volta */
    }
    VERIFICAR(compat_indice_tipo("O-") == 7);
    VERIFICAR(compat_indice_tipo("AB+") == 4);
}

static void tipo_invalido(void) {
    VERIFICAR(compat_indice_tipo("C+") == TIPO_INVALIDO);
    VERIFICAR(compat_indice_tipo("") == TIPO_INVALIDO);
    VERIFICAR(compat_indice_tipo("o-") == TIPO_INVALIDO);   /* minúsculo não vale */
    VERIFICAR(compat_indice_tipo("AB") == TIPO_INVALIDO);   /* falta o Rh */
    VERIFICAR(compat_indice_tipo(" O-") == TIPO_INVALIDO);
    VERIFICAR(compat_indice_tipo(NULL) == TIPO_INVALIDO);
    VERIFICAR(compat_pode_doar("C+", "A+") == 0);
    VERIFICAR(compat_pode_doar("O-", "XX") == 0);
    VERIFICAR(compat_pode_doar(NULL, NULL) == 0);
    VERIFICAR(compat_pode_doar_indice(-1, 0) == 0);
    VERIFICAR(compat_pode_doar_indice(7, 8) == 0);
    VERIFICAR(compat_nome_tipo(8) == NULL);
    VERIFICAR(compat_nome_tipo(-1) == NULL);
}

/* ---------- Compatíveis ---------- */

static void o_negativo_doa_para_todos(void) {
    int i;
    for (i = 0; i < NUM_TIPOS_SANGUINEOS; i++) {
        VERIFICAR(compat_pode_doar("O-", TODOS[i]) == 1);
    }
}

static void ab_positivo_recebe_de_todos(void) {
    int i;
    for (i = 0; i < NUM_TIPOS_SANGUINEOS; i++) {
        VERIFICAR(compat_pode_doar(TODOS[i], "AB+") == 1);
    }
}

static void casos_compativeis(void) {
    VERIFICAR(compat_pode_doar("A-", "A+") == 1);
    VERIFICAR(compat_pode_doar("O+", "B+") == 1);
    VERIFICAR(compat_pode_doar("B-", "AB-") == 1);
    VERIFICAR(compat_pode_doar("AB-", "AB+") == 1);
    VERIFICAR(compat_pode_doar("A+", "A+") == 1); /* mesmo tipo sempre pode */
}

/* ---------- Incompatíveis ---------- */

static void a_positivo_nao_doa_para_o_negativo(void) {
    VERIFICAR(compat_pode_doar("A+", "O-") == 0);
}

static void b_negativo_nao_doa_para_a_negativo(void) {
    VERIFICAR(compat_pode_doar("B-", "A-") == 0);
}

static void casos_incompativeis(void) {
    VERIFICAR(compat_pode_doar("AB+", "A+") == 0);
    VERIFICAR(compat_pode_doar("O+", "O-") == 0);  /* Rh+ não vai para Rh- */
    VERIFICAR(compat_pode_doar("A+", "B+") == 0);
    VERIFICAR(compat_pode_doar("A-", "B-") == 0);
    VERIFICAR(compat_pode_doar("AB-", "O-") == 0);
}

/* ---------- Matriz inteira ---------- */

static void matriz_confere_com_regra_dos_antigenos(void) {
    int d, r, total = 0;
    for (d = 0; d < NUM_TIPOS_SANGUINEOS; d++) {
        for (r = 0; r < NUM_TIPOS_SANGUINEOS; r++) {
            VERIFICAR(compat_pode_doar_indice(d, r) == regra_antigenos(d, r));
            total += compat_pode_doar_indice(d, r);
        }
    }
    VERIFICAR(total == 27); /* 27 dos 64 pares são compatíveis */
}

int main(void) {
    teste_titulo("Testes: Matriz de compatibilidade ABO/Rh");

    teste_secao("Conversao texto -> indice");
    RODAR(converter_texto_em_indice, "Converter texto em indice (e de volta)");
    RODAR(tipo_invalido, "Tipo invalido retorna -1 e nunca e compativel");

    teste_secao("Compativeis");
    RODAR(o_negativo_doa_para_todos, "O- doa para todos");
    RODAR(ab_positivo_recebe_de_todos, "AB+ recebe de todos");
    RODAR(casos_compativeis, "Outros pares compativeis");

    teste_secao("Incompativeis");
    RODAR(a_positivo_nao_doa_para_o_negativo, "A+ nao doa para O-");
    RODAR(b_negativo_nao_doa_para_a_negativo, "B- nao doa para A-");
    RODAR(casos_incompativeis, "Outros pares incompativeis");

    teste_secao("Matriz inteira");
    RODAR(matriz_confere_com_regra_dos_antigenos, "Matriz 8x8 confere com a regra dos antigenos (27 pares)");

    return teste_resumo();
}
