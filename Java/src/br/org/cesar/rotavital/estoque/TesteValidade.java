package br.org.cesar.rotavital.estoque;

import br.org.cesar.rotavital.comum.TipoHemocomponente;

import java.util.List;

import static br.org.cesar.rotavital.comum.TipoHemocomponente.HEMACIAS;
import static br.org.cesar.rotavital.comum.TipoHemocomponente.PLAQUETAS;
import static br.org.cesar.rotavital.comum.TipoHemocomponente.PLASMA;

/**
 * Casos de teste da prioridade por validade, equivalentes a teste_validade.c,
 * com a mesma saída [PASSOU]/[FALHOU]. Sem JUnit, para rodar só com javac/java.
 *
 * DADOS PROVISÓRIOS: o grupo ainda não publicou no repositório o conjunto de
 * exemplo combinado (hospitais e estoque). Os lotes abaixo são um conjunto
 * pequeno, só para os testes; troque pelos dados oficiais quando existirem.
 */
public class TesteValidade {

    private static int casosExecutados = 0;
    private static int casosFalhos = 0;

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

    private static void inserir(Estoque estoque, String codigo, String tipo,
                                TipoHemocomponente componente, String validade) {
        estoque.inserirPorValidade(new ItemEstoque(codigo, tipo, componente, 1, validade));
    }

    /** true se os códigos da lista, do início ao fim, são exatamente `codigos`. */
    private static boolean ordemE(Estoque estoque, String... codigos) {
        List<ItemEstoque> itens = estoque.listar();
        if (itens.size() != codigos.length || estoque.tamanho() != codigos.length) {
            return false;
        }
        for (int i = 0; i < codigos.length; i++) {
            if (!itens.get(i).getCodigo().equals(codigos[i])) {
                return false;
            }
        }
        return true;
    }

    /** true se a ação lançou exceção do tipo esperado. */
    private static boolean lanca(Runnable acao, Class<? extends RuntimeException> tipo) {
        try {
            acao.run();
            return false;
        } catch (RuntimeException e) {
            return tipo.isInstance(e);
        }
    }

    /* Inseridos fora de ordem de propósito. Ordem esperada: L4, L2, L3, L1. */
    private static Estoque estoqueForaDeOrdem() {
        Estoque estoque = new Estoque();
        inserir(estoque, "L1", "O+", HEMACIAS, "2027-03-10");
        inserir(estoque, "L2", "A+", HEMACIAS, "2026-12-05");
        inserir(estoque, "L3", "B-", HEMACIAS, "2027-01-20");
        inserir(estoque, "L4", "O-", HEMACIAS, "2026-12-01");
        return estoque;
    }

    /* Conjunto PROVISÓRIO para o filtro por tipo compatível. */
    private static Estoque estoqueParaCompatibilidade() {
        Estoque estoque = new Estoque();
        inserir(estoque, "E5", "A-", HEMACIAS, "2026-12-10");
        inserir(estoque, "E1", "A+", HEMACIAS, "2026-12-03");
        inserir(estoque, "E4", "O-", HEMACIAS, "2026-12-08");
        inserir(estoque, "E2", "O-", PLASMA,   "2026-12-04");
        inserir(estoque, "E3", "B+", HEMACIAS, "2026-12-06");
        return estoque;
    }

    /* ---------- Comparar datas ---------- */

    private static void dataViraInteiroAaaammdd() {
        verificar(Validade.paraInt("2026-12-01") == 20261201, "2026-12-01");
        verificar(Validade.paraInt("2027-01-09") == 20270109, "2027-01-09");
        verificar(Validade.paraInt("2026-12-31") < Validade.paraInt("2027-01-01"), "virada de ano");
        verificar(Validade.paraInt("2026-09-30") < Validade.paraInt("2026-10-01"), "virada de mes");
        verificar(Validade.paraInt("01/12/2026") == -1, "formato errado");
        verificar(Validade.paraInt("2026-13-01") == -1, "mes 13");
        verificar(Validade.paraInt(null) == -1, "null");
    }

    /* ---------- Inserir ordenado ---------- */

    private static void inserirForaDeOrdemFicaOrdenado() {
        verificar(ordemE(estoqueForaDeOrdem(), "L4", "L2", "L3", "L1"), "ordem L4 L2 L3 L1");
    }

    private static void validadesIguaisMantemOrdemDeChegada() {
        Estoque estoque = new Estoque();
        inserir(estoque, "V1", "O+", HEMACIAS, "2026-12-10");
        inserir(estoque, "V2", "A+", HEMACIAS, "2026-12-10");
        inserir(estoque, "V3", "B+", HEMACIAS, "2026-12-05");
        inserir(estoque, "V4", "AB+", HEMACIAS, "2026-12-10");
        verificar(ordemE(estoque, "V3", "V1", "V2", "V4"), "ordem V3 V1 V2 V4");
    }

    private static void inserirInvalidoOuDuplicadoERejeitado() {
        Estoque estoque = estoqueForaDeOrdem();
        verificar(lanca(() -> inserir(estoque, "L2", "O+", HEMACIAS, "2026-11-01"), EstoqueException.class),
                "duplicado");
        verificar(lanca(() -> inserir(estoque, "L9", "O+", HEMACIAS, "01/12/2026"), IllegalArgumentException.class),
                "data invalida");
        verificar(lanca(() -> inserir(estoque, "L9", "C+", HEMACIAS, "2026-12-01"), IllegalArgumentException.class),
                "tipo invalido");
        verificar(lanca(() -> estoque.inserirPorValidade(null), IllegalArgumentException.class), "null");
        verificar(ordemE(estoque, "L4", "L2", "L3", "L1"), "ordem intacta");
    }

    /* ---------- Vence primeiro / dar baixa ---------- */

    private static void pegarOQueVenceAntes() {
        Estoque estoque = estoqueForaDeOrdem();
        ItemEstoque item = estoque.vencePrimeiro();
        verificar(item != null, "nao nulo");
        verificar(item.getCodigo().equals("L4"), "L4");
        verificar(item.getValidade().equals("2026-12-01"), "validade");
        verificar(estoque.tamanho() == 4, "consultar nao remove");
    }

    private static void darBaixaRetiraNaOrdemDeValidade() {
        Estoque estoque = estoqueForaDeOrdem();

        verificar(estoque.darBaixaVencePrimeiro().getCodigo().equals("L4"), "1a baixa L4");
        verificar(ordemE(estoque, "L2", "L3", "L1"), "ordem apos 1a baixa");

        verificar(estoque.darBaixaVencePrimeiro().getCodigo().equals("L2"), "2a baixa L2");
        verificar(estoque.darBaixaVencePrimeiro().getCodigo().equals("L3"), "3a baixa L3");
        verificar(estoque.darBaixaVencePrimeiro().getCodigo().equals("L1"), "4a baixa L1");
        verificar(estoque.vazio(), "vazio");
        verificar(estoque.tamanho() == 0, "tamanho 0");
    }

    private static void listaVazia() {
        Estoque estoque = new Estoque();
        verificar(estoque.vencePrimeiro() == null, "vencePrimeiro null");
        verificar(lanca(estoque::darBaixaVencePrimeiro, EstoqueException.class), "baixa em vazio");
        verificar(estoque.vencePrimeiroCompativel("O-", HEMACIAS) == null, "compativel null");
        verificar(estoque.tamanho() == 0, "tamanho 0");
    }

    private static void retirarDaUnidade1MantemOrdem() {
        Estoque estoque = estoqueForaDeOrdem();
        estoque.retirar("L2", 1); /* zera e remove do meio */
        verificar(ordemE(estoque, "L4", "L3", "L1"), "ordem L4 L3 L1");
    }

    /* ---------- Filtro por tipo compatível ---------- */

    private static String codigoOuNull(ItemEstoque item) {
        return item == null ? null : item.getCodigo();
    }

    private static void vencePrimeiroEntreCompativeis() {
        Estoque estoque = estoqueParaCompatibilidade();
        verificar("E1".equals(codigoOuNull(estoque.vencePrimeiroCompativel("A+", HEMACIAS))), "A+ -> E1");
        verificar("E4".equals(codigoOuNull(estoque.vencePrimeiroCompativel("A-", HEMACIAS))), "A- -> E4");
        verificar("E4".equals(codigoOuNull(estoque.vencePrimeiroCompativel("B-", HEMACIAS))), "B- -> E4");
        verificar("E1".equals(codigoOuNull(estoque.vencePrimeiroCompativel("AB+", HEMACIAS))), "AB+ -> E1");
        verificar("E2".equals(codigoOuNull(estoque.vencePrimeiroCompativel("O-", PLASMA))), "O- plasma -> E2");
        verificar(estoque.vencePrimeiroCompativel("AB+", PLAQUETAS) == null, "sem plaquetas");
        verificar(estoque.tamanho() == 5, "consultar nao remove");
    }

    private static void filtroSemCompativelOuTipoInvalido() {
        Estoque estoque = new Estoque();
        inserir(estoque, "X1", "A+", HEMACIAS, "2026-12-01");
        inserir(estoque, "X2", "AB-", HEMACIAS, "2026-12-02");
        verificar(estoque.vencePrimeiroCompativel("O-", HEMACIAS) == null, "O- sem compativel");
        verificar(estoque.vencePrimeiroCompativel("C+", HEMACIAS) == null, "tipo invalido");
        verificar(estoque.vencePrimeiroCompativel(null, HEMACIAS) == null, "null");
    }

    public static void main(String[] args) {
        System.out.println("\n=== Testes: Prioridade por validade (vence primeiro sai primeiro) - Java ===");

        System.out.println("\n Comparar datas");
        rodar(TesteValidade::dataViraInteiroAaaammdd, "Data AAAA-MM-DD vira inteiro AAAAMMDD comparavel");

        System.out.println("\n Inserir ordenado");
        rodar(TesteValidade::inserirForaDeOrdemFicaOrdenado, "Inserir fora de ordem fica ordenado por validade");
        rodar(TesteValidade::validadesIguaisMantemOrdemDeChegada, "Validades iguais mantem a ordem de chegada");
        rodar(TesteValidade::inserirInvalidoOuDuplicadoERejeitado, "Inserir invalido ou duplicado e rejeitado");

        System.out.println("\n Vence primeiro / dar baixa");
        rodar(TesteValidade::pegarOQueVenceAntes, "Pegar o lote que vence antes");
        rodar(TesteValidade::darBaixaRetiraNaOrdemDeValidade, "Dar baixa retira na ordem de validade");
        rodar(TesteValidade::listaVazia, "Lista vazia");
        rodar(TesteValidade::retirarDaUnidade1MantemOrdem, "Retirar (Unidade 1) do meio mantem a ordem");

        System.out.println("\n Filtro por tipo compativel");
        rodar(TesteValidade::vencePrimeiroEntreCompativeis, "Vence primeiro entre os tipos compativeis");
        rodar(TesteValidade::filtroSemCompativelOuTipoInvalido, "Sem lote compativel ou tipo invalido retorna null");

        System.out.printf("%nResultado: %d/%d casos passaram%n", casosExecutados - casosFalhos, casosExecutados);
        System.exit(casosFalhos == 0 ? 0 : 1);
    }
}
