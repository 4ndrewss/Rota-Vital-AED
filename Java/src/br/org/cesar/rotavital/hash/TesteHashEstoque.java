package br.org.cesar.rotavital.hash;

import br.org.cesar.rotavital.compatibilidade.CompatibilidadeABO;
import br.org.cesar.rotavital.comum.TipoHemocomponente;
import br.org.cesar.rotavital.estoque.Estoque;
import br.org.cesar.rotavital.estoque.EstoqueException;
import br.org.cesar.rotavital.estoque.ItemEstoque;
import br.org.cesar.rotavital.estoque.Validade;

/**
 * Casos de teste do índice de estoque por tabela hash, equivalentes a teste_hash_estoque.c,
 * com a mesma saída [PASSOU]/[FALHOU]. Sem JUnit, para rodar só com javac/java.
 */
public class TesteHashEstoque {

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

    private static void inserirBolsaDdMmAaaa(IndiceEstoqueHash tabela, String codigo,
                                             String tipo, String dataDdMmAaaa) {
        String validade = Validade.converterDdMmAaaa(dataDdMmAaaa);
        tabela.inserir(new ItemEstoque(codigo, tipo, TipoHemocomponente.HEMACIAS, 1, validade));
    }

    /* ---------- Chave e espalhamento ---------- */

    private static void montarChaveEEspalhamento() {
        String chave = IndiceEstoqueHash.montarChave("O+", TipoHemocomponente.HEMACIAS);
        verificar("O+|Hemacias".equals(chave), "chave O+|Hemacias");

        int idx1 = IndiceEstoqueHash.calcularIndice(chave, IndiceEstoqueHash.CAPACIDADE_PADRAO);
        int idx2 = IndiceEstoqueHash.calcularIndice("O+|Hemacias", IndiceEstoqueHash.CAPACIDADE_PADRAO);
        verificar(idx1 >= 0 && idx1 < IndiceEstoqueHash.CAPACIDADE_PADRAO, "indice dentro do limite");
        verificar(idx1 == idx2, "deterministico");

        verificar(IndiceEstoqueHash.montarChave("XX", TipoHemocomponente.HEMACIAS) == null, "tipo invalido");
        verificar(IndiceEstoqueHash.montarChave("A+", null) == null, "componente nulo");
        verificar(IndiceEstoqueHash.calcularIndice(null, 17) == -1, "chave nula");
        verificar(IndiceEstoqueHash.calcularIndice("", 17) == -1, "chave vazia");
        verificar(IndiceEstoqueHash.calcularIndice("O+|Hemacias", 0) == -1, "capacidade 0");
    }

    /* ---------- Inserir e consultar ---------- */

    private static void inserirEConsultarPorChave() {
        IndiceEstoqueHash tabela = new IndiceEstoqueHash();
        tabela.inserir(new ItemEstoque("L01", "O+", TipoHemocomponente.HEMACIAS, 4, "2026-12-10"));
        tabela.inserir(new ItemEstoque("L02", "O+", TipoHemocomponente.HEMACIAS, 2, "2026-12-05"));
        tabela.inserir(new ItemEstoque("L03", "O+", TipoHemocomponente.PLASMA, 5, "2027-01-15"));

        verificar(tabela.getQuantidadeChaves() == 2, "2 chaves distintas");
        verificar(tabela.getTotalLotes() == 3, "3 lotes no total");

        Estoque hemaciasO = tabela.consultar("O+", TipoHemocomponente.HEMACIAS);
        verificar(hemaciasO != null && hemaciasO.tamanho() == 2, "2 lotes em O+|Hemacias");
        verificar(tabela.totalDisponivel("O+", TipoHemocomponente.HEMACIAS) == 6, "6 bolsas O+|Hemacias");
        verificar(tabela.totalDisponivel("O+", TipoHemocomponente.PLASMA) == 5, "5 bolsas O+|Plasma");
        verificar(tabela.consultar("B-", TipoHemocomponente.HEMACIAS) == null, "B- ausente");

        ItemEstoque primeiro = tabela.vencePrimeiro("O+", TipoHemocomponente.HEMACIAS);
        verificar(primeiro != null && "L02".equals(primeiro.getCodigo()), "L02 vence antes de L01");

        verificar(tabela.buscarLote("O+", TipoHemocomponente.HEMACIAS, "L01") != null, "buscar L01");
        verificar(tabela.buscarLote("O+", TipoHemocomponente.HEMACIAS, "INEXISTENTE") == null, "buscar inexistente");
    }

    private static void rejeitarInvalidosEDuplicado() {
        boolean lancouCap = false;
        try {
            new IndiceEstoqueHash(0);
        } catch (IllegalArgumentException e) {
            lancouCap = true;
        }
        verificar(lancouCap, "capacidade 0 lanca excecao");

        IndiceEstoqueHash tabela = new IndiceEstoqueHash();

        boolean lancouNulo = false;
        try {
            tabela.inserir(null);
        } catch (IllegalArgumentException e) {
            lancouNulo = true;
        }
        verificar(lancouNulo, "item nulo lanca excecao");

        boolean lancouTipo = false;
        try {
            tabela.inserir(new ItemEstoque("L11", "Z+", TipoHemocomponente.HEMACIAS, 1, "2026-12-08"));
        } catch (IllegalArgumentException e) {
            lancouTipo = true;
        }
        verificar(lancouTipo, "tipo invalido lanca excecao");

        tabela.inserir(new ItemEstoque("L10", "A-", TipoHemocomponente.HEMACIAS, 3, "2026-12-08"));
        boolean lancouDup = false;
        try {
            tabela.inserir(new ItemEstoque("L10", "A-", TipoHemocomponente.HEMACIAS, 1, "2026-12-20"));
        } catch (EstoqueException e) {
            lancouDup = e.getMotivo() == EstoqueException.Motivo.CODIGO_DUPLICADO;
        }
        verificar(lancouDup, "codigo duplicado lanca EstoqueException");
        verificar(tabela.getTotalLotes() == 1, "totalLotes permanece 1");
    }

    /* ---------- Tratamento de colisões ---------- */

    private static void colisoesForcadasComCapacidadePequena() {
        IndiceEstoqueHash tabela = new IndiceEstoqueHash(3);
        String[] tipos = {"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"};

        for (int i = 0; i < tipos.length; i++) {
            tabela.inserir(new ItemEstoque("COL-" + (i + 1), tipos[i],
                    TipoHemocomponente.HEMACIAS, i + 1, "2026-12-10"));
        }

        verificar(tabela.getQuantidadeChaves() == 8, "8 chaves inseridas");
        verificar(tabela.getTotalLotes() == 8, "8 lotes inseridos");
        verificar(tabela.getColisoes() >= 5, "pelo menos 5 colisoes com 3 baldes");

        for (int i = 0; i < tipos.length; i++) {
            verificar(tabela.consultar(tipos[i], TipoHemocomponente.HEMACIAS) != null, "consultar " + tipos[i]);
            verificar(tabela.totalDisponivel(tipos[i], TipoHemocomponente.HEMACIAS) == i + 1, "total " + tipos[i]);
        }

        tabela.removerChave("A+", TipoHemocomponente.HEMACIAS);
        tabela.removerChave("AB+", TipoHemocomponente.HEMACIAS);
        tabela.removerChave("O-", TipoHemocomponente.HEMACIAS);

        boolean lancouNaoEncontrado = false;
        try {
            tabela.removerChave("A+", TipoHemocomponente.HEMACIAS);
        } catch (EstoqueException e) {
            lancouNaoEncontrado = e.getMotivo() == EstoqueException.Motivo.NAO_ENCONTRADO;
        }
        verificar(lancouNaoEncontrado, "remover chave ja removida lanca NAO_ENCONTRADO");
        verificar(tabela.getQuantidadeChaves() == 5, "restam 5 chaves");

        verificar(tabela.consultar("A+", TipoHemocomponente.HEMACIAS) == null, "A+ removida");
        verificar(tabela.consultar("A-", TipoHemocomponente.HEMACIAS) != null, "A- mantida");
        verificar(tabela.consultar("B+", TipoHemocomponente.HEMACIAS) != null, "B+ mantida");
        verificar(tabela.consultar("B-", TipoHemocomponente.HEMACIAS) != null, "B- mantida");
        verificar(tabela.consultar("AB-", TipoHemocomponente.HEMACIAS) != null, "AB- mantida");
        verificar(tabela.consultar("O+", TipoHemocomponente.HEMACIAS) != null, "O+ mantida");
    }

    /* ---------- Retirada e limpeza ---------- */

    private static void retirarBolsasERemoverChaveVazia() {
        IndiceEstoqueHash tabela = new IndiceEstoqueHash();
        tabela.inserir(new ItemEstoque("L50", "B+", TipoHemocomponente.PLAQUETAS, 3, "2026-12-12"));

        boolean lancouInsuf = false;
        try {
            tabela.retirar("B+", TipoHemocomponente.PLAQUETAS, "L50", 5);
        } catch (EstoqueException e) {
            lancouInsuf = e.getMotivo() == EstoqueException.Motivo.QUANTIDADE_INSUFICIENTE;
        }
        verificar(lancouInsuf, "quantidade insuficiente lanca excecao");

        tabela.retirar("B+", TipoHemocomponente.PLAQUETAS, "L50", 1);
        verificar(tabela.totalDisponivel("B+", TipoHemocomponente.PLAQUETAS) == 2, "sobram 2 bolsas");
        verificar(tabela.getQuantidadeChaves() == 1, "chave continua ativa");

        tabela.retirar("B+", TipoHemocomponente.PLAQUETAS, "L50", 2);
        verificar(tabela.getQuantidadeChaves() == 0, "chave vazia removida");
        verificar(tabela.getTotalLotes() == 0, "totalLotes 0");
        verificar(tabela.consultar("B+", TipoHemocomponente.PLAQUETAS) == null, "consulta retorna null");
    }

    /* ---------- Cenário oficial do grupo ---------- */

    private static void cenarioOficialAtenderPedidoAPositivo() {
        IndiceEstoqueHash tabela = new IndiceEstoqueHash();
        inserirBolsaDdMmAaaa(tabela, "Bolsa 01", "O+", "10/12/2026");
        inserirBolsaDdMmAaaa(tabela, "Bolsa 02", "O+", "05/12/2026");
        inserirBolsaDdMmAaaa(tabela, "Bolsa 03", "A-", "08/12/2026");
        inserirBolsaDdMmAaaa(tabela, "Bolsa 04", "AB+", "15/12/2026");

        verificar(tabela.getQuantidadeChaves() == 3, "3 chaves no cenario oficial");
        verificar(tabela.getTotalLotes() == 4, "4 bolsas no cenario oficial");

        String[] escolhidas = new String[2];
        for (int passo = 0; passo < 2; passo++) {
            ItemEstoque melhor = null;
            int melhorValidade = 0;

            for (int t = 0; t < CompatibilidadeABO.NUM_TIPOS_SANGUINEOS; t++) {
                String tipoDoador = CompatibilidadeABO.nomeTipo(t);
                if (!CompatibilidadeABO.podeDoar(tipoDoador, "A+")) {
                    continue;
                }
                ItemEstoque candidato = tabela.vencePrimeiro(tipoDoador, TipoHemocomponente.HEMACIAS);
                if (candidato == null) {
                    continue;
                }
                int dataCandidato = Validade.paraInt(candidato.getValidade());
                if (melhor == null || dataCandidato < melhorValidade) {
                    melhor = candidato;
                    melhorValidade = dataCandidato;
                }
            }

            verificar(melhor != null, "encontrou bolsa compativel no passo " + passo);
            escolhidas[passo] = melhor.getCodigo();
            tabela.retirar(melhor.getTipoSanguineo(), TipoHemocomponente.HEMACIAS,
                    melhor.getCodigo(), 1);
        }

        verificar("Bolsa 02".equals(escolhidas[0]), "1a escolhida: Bolsa 02");
        verificar("Bolsa 03".equals(escolhidas[1]), "2a escolhida: Bolsa 03");

        verificar(tabela.getTotalLotes() == 2, "sobram 2 bolsas");
        verificar(tabela.buscarLote("O+", TipoHemocomponente.HEMACIAS, "Bolsa 01") != null, "sobra Bolsa 01");
        verificar(tabela.buscarLote("AB+", TipoHemocomponente.HEMACIAS, "Bolsa 04") != null, "sobra Bolsa 04");
        verificar(tabela.consultar("A-", TipoHemocomponente.HEMACIAS) == null, "chave A- removida");
    }

    public static void main(String[] args) {
        System.out.println("\n=== Testes: Indice de estoque por hash - Java ===");

        System.out.println("\n Chave e espalhamento");
        rodar(TesteHashEstoque::montarChaveEEspalhamento,
                "Montar chave tipo|componente e calcular indice deterministico");

        System.out.println("\n Inserir e consultar");
        rodar(TesteHashEstoque::inserirEConsultarPorChave,
                "Inserir lotes por chave e consultar mantendo ordem de validade");
        rodar(TesteHashEstoque::rejeitarInvalidosEDuplicado,
                "Rejeitar parametros invalidos e codigo duplicado");

        System.out.println("\n Tratamento de colisoes");
        rodar(TesteHashEstoque::colisoesForcadasComCapacidadePequena,
                "Encadeamento separado com capacidade 3 e remocao na cadeia");

        System.out.println("\n Retirada e limpeza");
        rodar(TesteHashEstoque::retirarBolsasERemoverChaveVazia,
                "Retirada parcial, total e remocao automatica da chave vazia");

        System.out.println("\n Cenario oficial do grupo");
        rodar(TesteHashEstoque::cenarioOficialAtenderPedidoAPositivo,
                "Pedido A+ x2 via matriz + hash + validade: sai Bolsa 02 e Bolsa 03");

        System.out.printf("%nResultado: %d/%d casos passaram%n", casosExecutados - casosFalhos, casosExecutados);
        System.exit(casosFalhos == 0 ? 0 : 1);
    }
}
