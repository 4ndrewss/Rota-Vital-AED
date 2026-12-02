package br.org.cesar.rotavital.integracao;

import br.org.cesar.rotavital.rota.Ponto;
import br.org.cesar.rotavital.rota.ResultadoRota;

public class ResultadoAtendimentoPedido {

    private final String[] codigosRetirados;
    private final int quantidadeAtendida;
    private final int quantidadeRestante;
    private final ResultadoRota rota;

    public ResultadoAtendimentoPedido(String[] codigosRetirados, int quantidadeAtendida,
                                         int quantidadeRestante, ResultadoRota rota) {
        this.codigosRetirados = codigosRetirados;
        this.quantidadeAtendida = quantidadeAtendida;
        this.quantidadeRestante = quantidadeRestante;
        this.rota = rota;
    }

    public String[] getCodigosRetirados() {
        return codigosRetirados;
    }

    public int getQuantidadeAtendida() {
        return quantidadeAtendida;
    }

    public int getQuantidadeRestante() {
        return quantidadeRestante;
    }

    public ResultadoRota getRota() {
        return rota;
    }

    public boolean pedidoCompleto() {
        return quantidadeRestante == 0;
    }

    public Ponto[] getOrdemRota() {
        return rota == null ? new Ponto[0] : rota.getOrdem();
    }
}