package br.org.cesar.rotavital.rota;

/**
 * Casos de teste da roteirização por vizinho mais próximo, equivalentes a teste_rota.c,
 * com a mesma saída [PASSOU]/[FALHOU]. Sem JUnit, para rodar só com javac/java.
 *
 * Cenário oficial combinado pelo grupo:
 *   Hemocentro (Origem):     (0, 0)
 *   Hospital Restauração:    (10, 20)
 *   Hospital Português:      (15, 5)
 *   Hospital Oswaldo Cruz:   (5, 12)
 */
public class TesteRota {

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

    /* ---------- Distância Euclidiana ---------- */

    private static void distanciaEuclidianaBasica() {
        Ponto origem = new Ponto("Hemocentro", 0.0, 0.0);
        Ponto p34 = new Ponto("Ponto 3-4", 3.0, 4.0);
        Ponto oswaldo = new Ponto("Hospital Oswaldo Cruz", 5.0, 12.0);
        Ponto restauracao = new Ponto("Hospital Restauracao", 10.0, 20.0);

        verificar(quaseIgual(Roteirizador.distancia(origem, origem), 0.0), "mesmo ponto = 0");
        verificar(quaseIgual(Roteirizador.distancia(origem, p34), 5.0), "triangulo 3-4-5");
        verificar(quaseIgual(Roteirizador.distancia(origem, oswaldo), 13.0), "Oswaldo Cruz = 13");
        verificar(quaseIgual(Roteirizador.distancia(origem, restauracao), Math.sqrt(500.0)), "Restauracao");
    }

    /* ---------- Cenário oficial do grupo ---------- */

    private static void rotaCenarioOficialTresHospitais() {
        Ponto hemocentro = new Ponto("Hemocentro", 0.0, 0.0);
        Ponto[] hospitais = {
            new Ponto("Hospital Restauracao", 10.0, 20.0),
            new Ponto("Hospital Portugues", 15.0, 5.0),
            new Ponto("Hospital Oswaldo Cruz", 5.0, 12.0)
        };

        ResultadoRota rota = Roteirizador.vizinhoMaisProximo(hemocentro, hospitais);
        Ponto[] ordem = rota.getOrdem();

        verificar(rota.getQuantidade() == 3, "3 hospitais na rota");
        verificar("Hospital Oswaldo Cruz".equals(ordem[0].getNome()), "1o: Oswaldo Cruz");
        verificar("Hospital Restauracao".equals(ordem[1].getNome()), "2o: Restauracao");
        verificar("Hospital Portugues".equals(ordem[2].getNome()), "3o: Portugues");

        double esperado = 13.0 + Math.sqrt(89.0) + Math.sqrt(250.0);
        verificar(quaseIgual(rota.getDistanciaTotal(), esperado), "distancia total esperada");
    }

    private static void rotaUnicoHospitalRestauracao() {
        Ponto hemocentro = new Ponto("Hemocentro", 0.0, 0.0);
        Ponto[] hospitais = { new Ponto("Hospital Restauracao", 10.0, 20.0) };

        ResultadoRota rota = Roteirizador.vizinhoMaisProximo(hemocentro, hospitais);
        verificar(rota.getQuantidade() == 1, "1 hospital na rota");
        verificar("Hospital Restauracao".equals(rota.getOrdem()[0].getNome()), "Hospital Restauracao");
        verificar(quaseIgual(rota.getDistanciaTotal(), Math.sqrt(500.0)), "distancia sqrt(500)");
    }

    /* ---------- Casos de borda ---------- */

    private static void rotaSemHospitais() {
        Ponto hemocentro = new Ponto("Hemocentro", 0.0, 0.0);
        ResultadoRota rota = Roteirizador.vizinhoMaisProximo(hemocentro, new Ponto[0]);

        verificar(rota.getQuantidade() == 0, "0 hospitais");
        verificar(quaseIgual(rota.getDistanciaTotal(), 0.0), "distancia 0");
    }

    private static void desempatePorMenorIndice() {
        Ponto origem = new Ponto("Hemocentro", 0.0, 0.0);
        Ponto[] hospitais = {
            new Ponto("Hospital A", 10.0, 0.0),
            new Ponto("Hospital B", 0.0, 10.0)
        };

        ResultadoRota rota = Roteirizador.vizinhoMaisProximo(origem, hospitais);
        Ponto[] ordem = rota.getOrdem();
        verificar("Hospital A".equals(ordem[0].getNome()), "Hospital A primeiro no empate");
        verificar("Hospital B".equals(ordem[1].getNome()), "Hospital B segundo");
        verificar(quaseIgual(rota.getDistanciaTotal(), 10.0 + Math.sqrt(200.0)), "distancia total empate");
    }

    private static void parametrosInvalidos() {
        Ponto hemocentro = new Ponto("Hemocentro", 0.0, 0.0);
        Ponto semNome = new Ponto("", 1.0, 1.0);
        Ponto valido = new Ponto("Hospital X", 2.0, 2.0);

        boolean falhou1 = false;
        try { Roteirizador.vizinhoMaisProximo(null, new Ponto[] { valido }); }
        catch (IllegalArgumentException e) { falhou1 = true; }
        verificar(falhou1, "origem nula");

        boolean falhou2 = false;
        try { Roteirizador.vizinhoMaisProximo(hemocentro, null); }
        catch (IllegalArgumentException e) { falhou2 = true; }
        verificar(falhou2, "vetor nulo");

        boolean falhou3 = false;
        try { Roteirizador.vizinhoMaisProximo(semNome, new Ponto[] { valido }); }
        catch (IllegalArgumentException e) { falhou3 = true; }
        verificar(falhou3, "origem sem nome");

        boolean falhou4 = false;
        try { Roteirizador.vizinhoMaisProximo(hemocentro, new Ponto[] { semNome }); }
        catch (IllegalArgumentException e) { falhou4 = true; }
        verificar(falhou4, "hospital sem nome");
    }

    public static void main(String[] args) {
        System.out.println("\n=== Testes: Roteirizacao por vizinho mais proximo - Java ===");

        System.out.println("\n Distancia Euclidiana");
        rodar(TesteRota::distanciaEuclidianaBasica, "Calcular distancia entre pontos conhecidos");

        System.out.println("\n Cenario oficial do grupo");
        rodar(TesteRota::rotaCenarioOficialTresHospitais, "Hemocentro -> Oswaldo Cruz -> Restauracao -> Portugues");
        rodar(TesteRota::rotaUnicoHospitalRestauracao, "Pedido unico: Hemocentro (0,0) -> Hospital Restauracao (10,20)");

        System.out.println("\n Casos de borda");
        rodar(TesteRota::rotaSemHospitais, "Zero hospitais devolve rota vazia com distancia 0");
        rodar(TesteRota::desempatePorMenorIndice, "Empate de distancia escolhe o menor indice");
        rodar(TesteRota::parametrosInvalidos, "Parametros invalidos sao rejeitados");

        System.out.printf("%nResultado: %d/%d casos passaram%n", casosExecutados - casosFalhos, casosExecutados);
        System.exit(casosFalhos == 0 ? 0 : 1);
    }
}
