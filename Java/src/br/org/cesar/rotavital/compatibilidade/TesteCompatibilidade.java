package br.org.cesar.rotavital.compatibilidade;

import static br.org.cesar.rotavital.compatibilidade.CompatibilidadeABO.NUM_TIPOS_SANGUINEOS;
import static br.org.cesar.rotavital.compatibilidade.CompatibilidadeABO.TIPO_INVALIDO;
import static br.org.cesar.rotavital.compatibilidade.CompatibilidadeABO.indiceTipo;
import static br.org.cesar.rotavital.compatibilidade.CompatibilidadeABO.nomeTipo;
import static br.org.cesar.rotavital.compatibilidade.CompatibilidadeABO.podeDoar;
import static br.org.cesar.rotavital.compatibilidade.CompatibilidadeABO.podeDoarIndice;

/**
 * Casos de teste da matriz ABO/Rh, equivalentes a teste_compatibilidade.c,
 * com a mesma saída [PASSOU]/[FALHOU]. Sem JUnit, para rodar só com javac/java.
 */
public class TesteCompatibilidade {

    private static int casosExecutados = 0;
    private static int casosFalhos = 0;

    private static final String[] TODOS = {"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"};

    private interface Caso {
        void executar();
    }

    private static void verificar(boolean condicao, String descricao) {
        if (!condicao) {
            throw new AssertionError(descricao);
        }
    }

    private static void rodar(Caso caso, String descricao) {
        casosExecutados++;
        try {
            caso.executar();
            System.out.println("  [PASSOU] " + descricao);
        } catch (AssertionError | RuntimeException e) {
            casosFalhos++;
            System.out.println("  [FALHOU] " + descricao + "\n           -> " + e);
        }
    }

    /* Regra independente da matriz, usada para conferi-la (mesma de teste_compatibilidade.c). */
    private static boolean temA(int i)  { return i == 0 || i == 1 || i == 4 || i == 5; }
    private static boolean temB(int i)  { return i == 2 || i == 3 || i == 4 || i == 5; }
    private static boolean temRh(int i) { return i % 2 == 0; }

    private static boolean regraAntigenos(int d, int r) {
        return (!temA(d) || temA(r)) && (!temB(d) || temB(r)) && (!temRh(d) || temRh(r));
    }

    /* ---------- Conversão texto -> índice ---------- */

    private static void converterTextoEmIndice() {
        for (int i = 0; i < NUM_TIPOS_SANGUINEOS; i++) {
            verificar(indiceTipo(TODOS[i]) == i, TODOS[i] + " -> " + i);
            verificar(indiceTipo(nomeTipo(i)) == i, "ida e volta " + i);
        }
        verificar(indiceTipo("O-") == 7, "O- -> 7");
        verificar(indiceTipo("AB+") == 4, "AB+ -> 4");
    }

    private static void tipoInvalido() {
        verificar(indiceTipo("C+") == TIPO_INVALIDO, "C+");
        verificar(indiceTipo("") == TIPO_INVALIDO, "vazio");
        verificar(indiceTipo("o-") == TIPO_INVALIDO, "minusculo");
        verificar(indiceTipo("AB") == TIPO_INVALIDO, "sem Rh");
        verificar(indiceTipo(" O-") == TIPO_INVALIDO, "espaco");
        verificar(indiceTipo(null) == TIPO_INVALIDO, "null");
        verificar(!podeDoar("C+", "A+"), "doador invalido");
        verificar(!podeDoar("O-", "XX"), "receptor invalido");
        verificar(!podeDoar(null, null), "null, null");
        verificar(!podeDoarIndice(-1, 0), "indice -1");
        verificar(!podeDoarIndice(7, 8), "indice 8");
        verificar(nomeTipo(8) == null, "nome 8");
        verificar(nomeTipo(-1) == null, "nome -1");
    }

    /* ---------- Compatíveis ---------- */

    private static void oNegativoDoaParaTodos() {
        for (String receptor : TODOS) {
            verificar(podeDoar("O-", receptor), "O- -> " + receptor);
        }
    }

    private static void abPositivoRecebeDeTodos() {
        for (String doador : TODOS) {
            verificar(podeDoar(doador, "AB+"), doador + " -> AB+");
        }
    }

    private static void casosCompativeis() {
        verificar(podeDoar("A-", "A+"), "A- -> A+");
        verificar(podeDoar("O+", "B+"), "O+ -> B+");
        verificar(podeDoar("B-", "AB-"), "B- -> AB-");
        verificar(podeDoar("AB-", "AB+"), "AB- -> AB+");
        verificar(podeDoar("A+", "A+"), "A+ -> A+");
    }

    /* ---------- Incompatíveis ---------- */

    private static void aPositivoNaoDoaParaONegativo() {
        verificar(!podeDoar("A+", "O-"), "A+ -> O-");
    }

    private static void bNegativoNaoDoaParaANegativo() {
        verificar(!podeDoar("B-", "A-"), "B- -> A-");
    }

    private static void casosIncompativeis() {
        verificar(!podeDoar("AB+", "A+"), "AB+ -> A+");
        verificar(!podeDoar("O+", "O-"), "O+ -> O-");
        verificar(!podeDoar("A+", "B+"), "A+ -> B+");
        verificar(!podeDoar("A-", "B-"), "A- -> B-");
        verificar(!podeDoar("AB-", "O-"), "AB- -> O-");
    }

    /* ---------- Matriz inteira ---------- */

    private static void matrizConfereComRegraDosAntigenos() {
        int total = 0;
        for (int d = 0; d < NUM_TIPOS_SANGUINEOS; d++) {
            for (int r = 0; r < NUM_TIPOS_SANGUINEOS; r++) {
                verificar(podeDoarIndice(d, r) == regraAntigenos(d, r), nomeTipo(d) + " -> " + nomeTipo(r));
                if (podeDoarIndice(d, r)) {
                    total++;
                }
            }
        }
        verificar(total == 27, "27 pares compativeis, achou " + total);
    }

    public static void main(String[] args) {
        System.out.println("\n=== Testes: Matriz de compatibilidade ABO/Rh - Java ===");

        System.out.println("\n Conversao texto -> indice");
        rodar(TesteCompatibilidade::converterTextoEmIndice, "Converter texto em indice (e de volta)");
        rodar(TesteCompatibilidade::tipoInvalido, "Tipo invalido retorna -1 e nunca e compativel");

        System.out.println("\n Compativeis");
        rodar(TesteCompatibilidade::oNegativoDoaParaTodos, "O- doa para todos");
        rodar(TesteCompatibilidade::abPositivoRecebeDeTodos, "AB+ recebe de todos");
        rodar(TesteCompatibilidade::casosCompativeis, "Outros pares compativeis");

        System.out.println("\n Incompativeis");
        rodar(TesteCompatibilidade::aPositivoNaoDoaParaONegativo, "A+ nao doa para O-");
        rodar(TesteCompatibilidade::bNegativoNaoDoaParaANegativo, "B- nao doa para A-");
        rodar(TesteCompatibilidade::casosIncompativeis, "Outros pares incompativeis");

        System.out.println("\n Matriz inteira");
        rodar(TesteCompatibilidade::matrizConfereComRegraDosAntigenos,
                "Matriz 8x8 confere com a regra dos antigenos (27 pares)");

        System.out.printf("%nResultado: %d/%d casos passaram%n", casosExecutados - casosFalhos, casosExecutados);
        System.exit(casosFalhos == 0 ? 0 : 1);
    }
}
