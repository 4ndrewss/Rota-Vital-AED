package br.org.cesar.rotavital.estoque;

import br.org.cesar.rotavital.comum.TipoHemocomponente;

import java.util.List;

import static br.org.cesar.rotavital.comum.TipoHemocomponente.HEMACIAS;
import static br.org.cesar.rotavital.comum.TipoHemocomponente.PLASMA;

/**
 * Casos de teste da prioridade por validade, equivalentes a teste_validade.c,
 * com a mesma saída [PASSOU]/[FALHOU]. Sem JUnit, para rodar só com javac/java.
 *
 * Cenário oficial combinado pelo grupo (estoqueCenarioOficial e o teste de
 * ponta a ponta). Datas no formato do grupo, DD/MM/AAAA:
 *   Bolsa 01  O+   10/12/2026
 *   Bolsa 02  O+   05/12/2026
 *   Bolsa 03  A-   08/12/2026
 *   Bolsa 04  AB+  15/12/2026
 *   Pedido: Hospital Restauração, tipo A+, 2 bolsas -> sai Bolsa 02 (O+) e depois Bolsa 03 (A-).
 * Hemocentro (0,0), Hospital Restauração (10,20), Hospital Português (15,5) e
 * Hospital Oswaldo Cruz (5,12) são usados pela rota, de outro membro; não entram aqui.
 *
 * Os lotes L*, V* e X* são casos de borda sintéticos (ordem, empates, vazio).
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

    /** Insere uma bolsa (1 unidade de hemácias) com a data no formato do grupo, DD/MM/AAAA. */
    private static void inserirBolsa(Estoque estoque, String codigo, String tipo, String dataDdMmAaaa) {
        estoque.inserirPorValidade(new ItemEstoque(codigo, tipo, HEMACIAS, 1,
                Validade.converterDdMmAaaa(dataDdMmAaaa)));
    }

    /* Cenário oficial, inserido na ordem de cadastro (fora da ordem de validade). */
    private static Estoque estoqueCenarioOficial() {
        Estoque estoque = new Estoque();
        inserirBolsa(estoque, "Bolsa 01", "O+", "10/12/2026");
        inserirBolsa(estoque, "Bolsa 02", "O+", "05/12/2026");
        inserirBolsa(estoque, "Bolsa 03", "A-", "08/12/2026");
        inserirBolsa(estoque, "Bolsa 04", "AB+", "15/12/2026");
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

    private static void converterDdMmAaaa() {
        verificar("2026-12-10".equals(Validade.converterDdMmAaaa("10/12/2026")), "10/12/2026");
        verificar(Validade.paraInt(Validade.converterDdMmAaaa("10/12/2026")) == 20261210, "AAAAMMDD");
        verificar(Validade.paraInt(Validade.converterDdMmAaaa("05/12/2026")) == 20261205, "05/12/2026");
        verificar(Validade.converterDdMmAaaa("2026-12-10") == null, "formato ISO");
        verificar(Validade.converterDdMmAaaa("10/13/2026") == null, "mes 13");
        verificar(Validade.converterDdMmAaaa("1/12/2026") == null, "dia com 1 digito");
        verificar(Validade.converterDdMmAaaa("aa/12/2026") == null, "letras");
        verificar(Validade.converterDdMmAaaa(null) == null, "null");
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

    private static void inserirNoInicioMeioEFim() {
        Estoque estoque = new Estoque();
        inserir(estoque, "M1", "O+", HEMACIAS, "2026-12-10");
        inserir(estoque, "M2", "O+", HEMACIAS, "2026-12-01"); /* início */
        verificar(ordemE(estoque, "M2", "M1"), "apos inicio");
        inserir(estoque, "M3", "O+", HEMACIAS, "2026-12-20"); /* fim */
        verificar(ordemE(estoque, "M2", "M1", "M3"), "apos fim");
        inserir(estoque, "M4", "O+", HEMACIAS, "2026-12-05"); /* meio */
        verificar(ordemE(estoque, "M2", "M4", "M1", "M3"), "apos meio");
        verificar(estoque.ordenadoPorValidade(), "ordenado");
    }

    private static void umSoElemento() {
        Estoque estoque = new Estoque();
        inserir(estoque, "U1", "B+", HEMACIAS, "2026-12-07");
        verificar(estoque.vencePrimeiro().getCodigo().equals("U1"), "vencePrimeiro U1");
        verificar(estoque.darBaixaVencePrimeiro().getCodigo().equals("U1"), "baixa U1");
        verificar(estoque.vazio() && estoque.tamanho() == 0, "vazio");
        verificar(lanca(estoque::darBaixaVencePrimeiro, EstoqueException.class), "baixa em vazio");
        inserir(estoque, "U2", "B+", HEMACIAS, "2026-12-08"); /* lista reutilizável após esvaziar */
        verificar(estoque.tamanho() == 1, "tamanho 1");
    }

    private static void misturaComInserirDaUnidade1EDetectada() {
        Estoque estoque = estoqueForaDeOrdem();
        verificar(estoque.ordenadoPorValidade(), "ordenado antes");
        estoque.inserir(new ItemEstoque("L0", "O+", HEMACIAS, 1, "2026-11-01")); /* Unidade 1, por engano */
        verificar(!estoque.ordenadoPorValidade(), "verificacao acusa");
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
        Estoque estoque = estoqueCenarioOficial(); /* 02 O+, 03 A-, 01 O+, 04 AB+ */
        verificar("Bolsa 02".equals(codigoOuNull(estoque.vencePrimeiroCompativel("A+", HEMACIAS))), "A+");
        verificar("Bolsa 03".equals(codigoOuNull(estoque.vencePrimeiroCompativel("A-", HEMACIAS))), "A-");
        verificar("Bolsa 03".equals(codigoOuNull(estoque.vencePrimeiroCompativel("AB-", HEMACIAS))), "AB-");
        verificar("Bolsa 02".equals(codigoOuNull(estoque.vencePrimeiroCompativel("AB+", HEMACIAS))), "AB+");
        verificar("Bolsa 02".equals(codigoOuNull(estoque.vencePrimeiroCompativel("B+", HEMACIAS))), "B+");
        verificar(estoque.vencePrimeiroCompativel("O-", HEMACIAS) == null, "O- nenhum");
        verificar(estoque.vencePrimeiroCompativel("B-", HEMACIAS) == null, "B- nenhum");
        verificar(estoque.vencePrimeiroCompativel("A+", PLASMA) == null, "filtra componente");
        verificar(estoque.tamanho() == 4, "consultar nao remove");
    }

    /* ---------- Ponta a ponta (cenário oficial) ---------- */

    private static void pontaAPontaCenarioOficial() {
        Estoque estoque = new Estoque();
        String[] esperadoSaida = {"Bolsa 02", "Bolsa 03"};
        String[] tipoSaida = {"O+", "A-"};
        int bolsasPedidas = 2; /* Pedido: Hospital Restauração, A+, 2 bolsas */

        /* 1. Inserir as 4 bolsas na ordem de cadastro (fora da ordem de validade). */
        inserirBolsa(estoque, "Bolsa 01", "O+", "10/12/2026");
        inserirBolsa(estoque, "Bolsa 02", "O+", "05/12/2026");
        inserirBolsa(estoque, "Bolsa 03", "A-", "08/12/2026");
        inserirBolsa(estoque, "Bolsa 04", "AB+", "15/12/2026");
        verificar(lanca(() -> inserirBolsa(estoque, "Bolsa 02", "O+", "05/12/2026"), EstoqueException.class),
                "duplicada");

        /* 2. Ordem por validade: 02, 03, 01, 04. */
        verificar(ordemE(estoque, "Bolsa 02", "Bolsa 03", "Bolsa 01", "Bolsa 04"), "ordem 02 03 01 04");
        verificar(Validade.paraInt(estoque.vencePrimeiro().getValidade()) == 20261205, "AAAAMMDD");

        /* 3. Atender o pedido: filtro de compatíveis para A+ e baixa, duas vezes. */
        for (int i = 0; i < bolsasPedidas; i++) {
            ItemEstoque item = estoque.vencePrimeiroCompativel("A+", HEMACIAS);
            verificar(item != null, "achou compativel " + i);
            verificar(item.getCodigo().equals(esperadoSaida[i]), "saida " + i + " = " + esperadoSaida[i]);
            verificar(item.getTipoSanguineo().equals(tipoSaida[i]), "tipo " + i + " = " + tipoSaida[i]);
            estoque.retirar(item.getCodigo(), 1);
            verificar(estoque.buscar(item.getCodigo()) == null, "baixa " + i);
        }

        /* 4. Sobram a 01 e a 04, ainda em ordem. AB+ não serve para A+. */
        verificar(ordemE(estoque, "Bolsa 01", "Bolsa 04"), "sobram 01 e 04");
        verificar(estoque.ordenadoPorValidade(), "ordenado");
        verificar("Bolsa 01".equals(codigoOuNull(estoque.vencePrimeiroCompativel("A+", HEMACIAS))), "proxima 01");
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
        rodar(TesteValidade::converterDdMmAaaa, "Converter DD/MM/AAAA para AAAA-MM-DD (e AAAAMMDD)");

        System.out.println("\n Inserir ordenado");
        rodar(TesteValidade::inserirForaDeOrdemFicaOrdenado, "Inserir fora de ordem fica ordenado por validade");
        rodar(TesteValidade::inserirNoInicioMeioEFim, "Inserir no inicio, no meio e no fim");
        rodar(TesteValidade::validadesIguaisMantemOrdemDeChegada, "Validades iguais mantem a ordem de chegada");
        rodar(TesteValidade::inserirInvalidoOuDuplicadoERejeitado, "Inserir invalido ou duplicado e rejeitado");
        rodar(TesteValidade::misturaComInserirDaUnidade1EDetectada, "Mistura com o inserir da Unidade 1 e detectada");

        System.out.println("\n Vence primeiro / dar baixa");
        rodar(TesteValidade::pegarOQueVenceAntes, "Pegar o lote que vence antes");
        rodar(TesteValidade::darBaixaRetiraNaOrdemDeValidade, "Dar baixa retira na ordem de validade");
        rodar(TesteValidade::listaVazia, "Lista vazia");
        rodar(TesteValidade::umSoElemento, "Um so elemento");
        rodar(TesteValidade::retirarDaUnidade1MantemOrdem, "Retirar (Unidade 1) do meio mantem a ordem");

        System.out.println("\n Filtro por tipo compativel");
        rodar(TesteValidade::vencePrimeiroEntreCompativeis, "Vence primeiro entre os tipos compativeis");
        rodar(TesteValidade::filtroSemCompativelOuTipoInvalido, "Sem lote compativel ou tipo invalido retorna null");

        System.out.println("\n Ponta a ponta (cenario oficial do grupo)");
        rodar(TesteValidade::pontaAPontaCenarioOficial,
                "Pedido A+ x2 do Hospital Restauracao: sai 02 (O+), depois 03 (A-)");

        System.out.printf("%nResultado: %d/%d casos passaram%n", casosExecutados - casosFalhos, casosExecutados);
        System.exit(casosFalhos == 0 ? 0 : 1);
    }
}
