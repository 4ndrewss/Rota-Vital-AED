package br.org.cesar.rotavital.rota;

/**
 * Resultado da roteirização: ponto de origem, ordem de visita dos hospitais
 * e distância total percorrida (equivalente ao struct ResultadoRota de rota.h).
 *
 * Usa vetor puro Ponto[] (sem ArrayList), espelhando o vetor dinâmico da versão em C.
 */
public class ResultadoRota {

    private final Ponto origem;
    private final Ponto[] ordem;
    private final double distanciaTotal;

    public ResultadoRota(Ponto origem, Ponto[] ordem, double distanciaTotal) {
        this.origem = new Ponto(origem);
        this.ordem = new Ponto[ordem.length];
        for (int i = 0; i < ordem.length; i++) {
            this.ordem[i] = new Ponto(ordem[i]);
        }
        this.distanciaTotal = distanciaTotal;
    }

    public Ponto getOrigem() {
        return new Ponto(origem);
    }

    /** Devolve uma cópia do vetor com a ordem de visita dos hospitais. */
    public Ponto[] getOrdem() {
        Ponto[] copia = new Ponto[ordem.length];
        for (int i = 0; i < ordem.length; i++) {
            copia[i] = new Ponto(ordem[i]);
        }
        return copia;
    }

    public int getQuantidade() {
        return ordem.length;
    }

    public double getDistanciaTotal() {
        return distanciaTotal;
    }
}
