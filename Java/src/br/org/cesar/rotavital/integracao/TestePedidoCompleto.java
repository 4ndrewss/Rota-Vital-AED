package br.org.cesar.rotavital.integracao;

import br.org.cesar.rotavital.comum.TipoHemocomponente;
import br.org.cesar.rotavital.estoque.ItemEstoque;
import br.org.cesar.rotavital.estoque.Validade;
import br.org.cesar.rotavital.hash.IndiceEstoqueHash;
import br.org.cesar.rotavital.rota.Ponto;

public class TestePedidoCompleto {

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

    private static boolean quaseIgual(double a, double b) {
        return Math.abs(a - b) < 1e-6;
    }

    private static void inserirBolsa(IndiceEstoqueHash tabela, String codigo, String tipo, String dataDdMmAaaa) {
        String validade = Validade.converterDdMmAaaa(dataDdMmAaaa);
        tabela.inserir(new ItemEstoque(codigo, tipo, TipoHemocomponente.HEMACIAS, 1, validade));
    }

    private static void pedidoCompletoCenarioOficial() {
        IndiceEstoqueHash tabela = new IndiceEstoqueHash();
        inserirBolsa(tabela, "Bolsa 01", "O+", "10/12/2026");
        inserirBolsa(tabela, "Bolsa 02", "O+", "05/12/2026");
        inserirBolsa(tabela, "Bolsa 03", "A-", "08/12/2026");
        inserirBolsa(tabela, "Bolsa 04", "AB+", "15/12/2026");

        Ponto hemocentro = new Ponto("Hemocentro", 0.0, 0.0);
        Ponto[] hospitais = {
            new Ponto("Hospital Restauracao", 10.0, 20.0),
            new Ponto("Hospital Portugues", 15.0, 5.0),
            new Ponto("Hospital Oswaldo Cruz", 5.0, 12.0)
        };

        ResultadoAtendimentoPedido res = ProcessadorPedido.atenderPedido(
                tabela, "A+", TipoHemocomponente.HEMACIAS, 2, hemocentro, hospitais);

        verificar(res.pedidoCompleto(), "pedido completo atendido");
        verificar(res.getQuantidadeAtendida() == 2, "2 bolsas atendidas");
        verificar(res.getQuantidadeRestante() == 0, "0 bolsas restantes");
        verificar("Bolsa 02".equals(res.getCodigosRetirados()[0]), "1a bolsa: Bolsa 02 (O+, 05/12)");
        verificar("Bolsa 03".equals(res.getCodigosRetirados()[1]), "2a bolsa: Bolsa 03 (A-, 08/12)");

        verificar(tabela.getTotalLotes() == 2, "restam 2 lotes no hash");
        verificar(tabela.buscarLote("O+", TipoHemocomponente.HEMACIAS, "Bolsa 01") != null, "Bolsa 01 mantida");
        verificar(tabela.buscarLote("AB+", TipoHemocomponente.HEMACIAS, "Bolsa 04") != null, "Bolsa 04 mantida");

        Ponto[] ordem = res.getOrdemRota();
        verificar(ordem.length == 3, "3 hospitais na rota");
        verificar("Hospital Oswaldo Cruz".equals(ordem[0].getNome()), "1o destino: Oswaldo Cruz");
        verificar("Hospital Restauracao".equals(ordem[1].getNome()), "2o destino: Restauracao");
        verificar("Hospital Portugues".equals(ordem[2].getNome()), "3o destino: Portugues");

        double distEsperada = 13.0 + Math.sqrt(89.0) + Math.sqrt(250.0);
        verificar(quaseIgual(res.getRota().getDistanciaTotal(), distEsperada), "distancia total conferida");
    }

    private static void pedidoParcialQuandoEstoqueInsuficiente() {
        IndiceEstoqueHash tabela = new IndiceEstoqueHash();
        inserirBolsa(tabela, "B-UNICA", "O-", "01/12/2026");

        Ponto origem = new Ponto("Hemocentro", 0.0, 0.0);
        Ponto[] destinos = { new Ponto("Hospital Restauracao", 10.0, 20.0) };

        ResultadoAtendimentoPedido res = ProcessadorPedido.atenderPedido(
                tabela, "A+", TipoHemocomponente.HEMACIAS, 3, origem, destinos);

        verificar(!res.pedidoCompleto(), "pedido ficou parcial");
        verificar(res.getQuantidadeAtendida() == 1, "atendeu 1 bolsa");
        verificar(res.getQuantidadeRestante() == 2, "faltaram 2 bolsas");
        verificar("B-UNICA".equals(res.getCodigosRetirados()[0]), "usou B-UNICA");
        verificar(tabela.getTotalLotes() == 0, "hash esvaziou apos baixa");
        verificar(res.getOrdemRota().length == 1, "rota calculada mesmo assim");
    }

    public static void main(String[] args) {
        System.out.println("\n=== Testes: Pedido Completo Integrado - Java ===");
        rodar(TestePedidoCompleto::pedidoCompletoCenarioOficial,
                "Pedido A+ x2: matriz + hash + validade + baixa + rota conferida");
        rodar(TestePedidoCompleto::pedidoParcialQuandoEstoqueInsuficiente,
                "Estoque insuficiente atende parcialmente e informa quantidade restante");

        System.out.printf("%nResultado: %d/%d casos passaram%n", casosExecutados - casosFalhos, casosExecutados);
        System.exit(casosFalhos == 0 ? 0 : 1);
    }
}