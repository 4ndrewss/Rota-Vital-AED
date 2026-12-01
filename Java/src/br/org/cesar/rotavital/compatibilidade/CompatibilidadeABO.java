package br.org.cesar.rotavital.compatibilidade;

/**
 * Compatibilidade ABO/Rh: matriz 8x8 doador x receptor para concentrado de hemácias
 * (equivalente a compatibilidade.h / compatibilidade.c).
 *
 * Índices da matriz (mesma ordem da versão em C):
 *   0=A+  1=A-  2=B+  3=B-  4=AB+  5=AB-  6=O+  7=O-
 *
 * SIMPLIFICAÇÃO: plasma e plaquetas têm regras próprias (no plasma a lógica ABO
 * é praticamente invertida: AB é o doador universal). Neste projeto usamos a mesma
 * matriz das hemácias para todos os hemocomponentes.
 *
 * Não usa HashMap: a conversão texto -> índice é uma busca num vetor fixo, como em C.
 */
public final class CompatibilidadeABO {

    public static final int NUM_TIPOS_SANGUINEOS = 8;
    public static final int TIPO_INVALIDO = -1;

    private static final String[] NOMES_TIPOS = {
        "A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"
    };

    /*
     * MATRIZ[doador][receptor] = true se a doação é compatível.
     * Regra: o doador não pode ter antígeno (A, B ou Rh/D) que o receptor não tenha.
     * Por isso O- doa para todos e AB+ recebe de todos.
     */
    private static final boolean T = true;
    private static final boolean F = false;
    private static final boolean[][] MATRIZ = {
        /* receptor:   A+ A- B+ B- AB+ AB- O+ O-   doador: */
        /* A+  */    { T, F, F, F, T,  F,  F, F },
        /* A-  */    { T, T, F, F, T,  T,  F, F },
        /* B+  */    { F, F, T, F, T,  F,  F, F },
        /* B-  */    { F, F, T, T, T,  T,  F, F },
        /* AB+ */    { F, F, F, F, T,  F,  F, F },
        /* AB- */    { F, F, F, F, T,  T,  F, F },
        /* O+  */    { T, F, T, F, T,  F,  T, F },
        /* O-  */    { T, T, T, T, T,  T,  T, T }
    };

    private CompatibilidadeABO() {
    }

    /**
     * Converte o texto ("O-", "AB+", ...) no índice da matriz (0 a 7).
     * Retorna TIPO_INVALIDO (-1) para null ou texto que não é um dos 8 tipos.
     * Complexidade: O(1), o laço tem no máximo 8 iterações (número fixo de tipos).
     */
    public static int indiceTipo(String tipo) {
        if (tipo == null) {
            return TIPO_INVALIDO;
        }
        for (int i = 0; i < NUM_TIPOS_SANGUINEOS; i++) {
            if (NOMES_TIPOS[i].equals(tipo)) {
                return i;
            }
        }
        return TIPO_INVALIDO;
    }

    /** Texto do tipo de um índice ("A+", ...), ou null se o índice for inválido. O(1). */
    public static String nomeTipo(int indice) {
        if (indice < 0 || indice >= NUM_TIPOS_SANGUINEOS) {
            return null;
        }
        return NOMES_TIPOS[indice];
    }

    /**
     * true se o doador pode doar para o receptor. Índices fora de 0..7 retornam false.
     * Complexidade: O(1), um acesso à matriz.
     */
    public static boolean podeDoarIndice(int doador, int receptor) {
        if (doador < 0 || doador >= NUM_TIPOS_SANGUINEOS
                || receptor < 0 || receptor >= NUM_TIPOS_SANGUINEOS) {
            return false;
        }
        return MATRIZ[doador][receptor];
    }

    /**
     * Mesma consulta a partir do texto. Tipo inválido em qualquer lado retorna false
     * (para distinguir "incompatível" de "tipo inválido", use indiceTipo antes).
     * Complexidade: O(1) (duas conversões O(1) + um acesso à matriz).
     */
    public static boolean podeDoar(String doador, String receptor) {
        return podeDoarIndice(indiceTipo(doador), indiceTipo(receptor));
    }
}
