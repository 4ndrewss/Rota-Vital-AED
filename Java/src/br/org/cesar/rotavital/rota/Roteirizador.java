package br.org.cesar.rotavital.rota;

/**
 * Roteirização de entregas por vizinho mais próximo (heurística gulosa),
 * equivalente a rota.h / rota.c.
 *
 * Partindo de um ponto de origem (ex.: Hemocentro em (0, 0)), escolhe a cada
 * passo o hospital ainda não visitado com menor distância Euclidiana em relação
 * ao ponto atual, até visitar todos os hospitais.
 *
 * Critério de desempate: em caso de distâncias iguais, permanece o hospital de
 * menor índice no vetor de entrada (comparação com &lt; estrito), garantindo
 * exatamente a mesma rota da versão em C.
 *
 * Complexidade (n = número de hospitais):
 *   - Tempo: O(n²), devido aos dois laços aninhados em vizinhoMaisProximo
 *     (n passos no laço externo × n verificações no laço interno).
 *   - Espaço: O(n), para os vetores visitado e ordem.
 */
public final class Roteirizador {

    private Roteirizador() {
    }

    private static boolean pontoValido(Ponto ponto) {
        return ponto != null && ponto.getNome() != null && !ponto.getNome().isEmpty();
    }

    /**
     * Distância Euclidiana entre dois pontos: Math.sqrt((bx - ax)^2 + (by - ay)^2).
     * Equivalente a rota_distancia. Complexidade: O(1).
     *
     * @throws IllegalArgumentException se algum ponto for null
     */
    public static double distancia(Ponto a, Ponto b) {
        if (a == null || b == null) {
            throw new IllegalArgumentException("Pontos nao podem ser nulos");
        }
        double dx = b.getX() - a.getX();
        double dy = b.getY() - a.getY();
        return Math.sqrt(dx * dx + dy * dy);
    }

    /**
     * Calcula a rota pelo vizinho mais próximo saindo de `origem` e visitando todos
     * os hospitais do vetor. Equivalente a rota_vizinho_mais_proximo.
     * Complexidade: O(n²) em tempo, O(n) em espaço.
     *
     * @throws IllegalArgumentException se origem ou hospitais forem nulos ou contiverem ponto inválido
     */
    public static ResultadoRota vizinhoMaisProximo(Ponto origem, Ponto[] hospitais) {
        if (!pontoValido(origem) || hospitais == null) {
            throw new IllegalArgumentException("Origem invalida ou vetor de hospitais nulo");
        }
        int quantidade = hospitais.length;
        for (int i = 0; i < quantidade; i++) {
            if (!pontoValido(hospitais[i])) {
                throw new IllegalArgumentException("Hospital invalido na posicao " + i);
            }
        }

        Ponto[] ordem = new Ponto[quantidade];
        if (quantidade == 0) {
            return new ResultadoRota(origem, ordem, 0.0);
        }

        boolean[] visitado = new boolean[quantidade];
        Ponto atual = origem;
        double distanciaTotal = 0.0;

        for (int passo = 0; passo < quantidade; passo++) {
            int maisProximo = -1;
            double menorDist = 0.0;

            for (int i = 0; i < quantidade; i++) {
                if (visitado[i]) {
                    continue;
                }
                double dist = distancia(atual, hospitais[i]);
                /* < estrito: em caso de empate, permanece o menor índice. */
                if (maisProximo == -1 || dist < menorDist) {
                    maisProximo = i;
                    menorDist = dist;
                }
            }

            visitado[maisProximo] = true;
            ordem[passo] = new Ponto(hospitais[maisProximo]);
            distanciaTotal += menorDist;
            atual = hospitais[maisProximo];
        }

        return new ResultadoRota(origem, ordem, distanciaTotal);
    }
}
