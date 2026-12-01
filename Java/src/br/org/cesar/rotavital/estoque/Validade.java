package br.org.cesar.rotavital.estoque;

import br.org.cesar.rotavital.comum.Validacao;

/**
 * Comparação de validades (equivalente a validade_para_int de validade.c).
 *
 * A validade "AAAA-MM-DD" vira o inteiro AAAAMMDD (ex.: "2026-12-01" -> 20261201).
 * Como ano, mês e dia ocupam casas decimais fixas, comparar os inteiros com
 * < e > dá a mesma ordem cronológica.
 */
public final class Validade {

    private Validade() {
    }

    /**
     * Converte do formato combinado pelo grupo, "DD/MM/AAAA", para o formato guardado
     * no estoque, "AAAA-MM-DD". Retorna null se a entrada for inválida.
     * Equivalente a validade_converter_ddmmaaaa. Complexidade: O(1).
     */
    public static String converterDdMmAaaa(String entrada) {
        if (entrada == null || entrada.length() != 10
                || entrada.charAt(2) != '/' || entrada.charAt(5) != '/') {
            return null;
        }
        String saida = entrada.substring(6, 10) + "-" + entrada.substring(3, 5) + "-" + entrada.substring(0, 2);
        return Validacao.dataValida(saida) ? saida : null;
    }

    /** Converte "AAAA-MM-DD" em AAAAMMDD; retorna -1 se a data for inválida. O(1). */
    public static int paraInt(String data) {
        if (!Validacao.dataValida(data)) {
            return -1;
        }
        int ano = Integer.parseInt(data.substring(0, 4));
        int mes = Integer.parseInt(data.substring(5, 7));
        int dia = Integer.parseInt(data.substring(8, 10));
        return ano * 10000 + mes * 100 + dia;
    }
}
