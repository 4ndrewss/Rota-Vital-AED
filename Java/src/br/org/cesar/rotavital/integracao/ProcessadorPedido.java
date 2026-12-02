package br.org.cesar.rotavital.integracao;

import br.org.cesar.rotavital.compatibilidade.CompatibilidadeABO;
import br.org.cesar.rotavital.comum.TipoHemocomponente;
import br.org.cesar.rotavital.comum.Validacao;
import br.org.cesar.rotavital.estoque.ItemEstoque;
import br.org.cesar.rotavital.estoque.Validade;
import br.org.cesar.rotavital.hash.IndiceEstoqueHash;
import br.org.cesar.rotavital.rota.Ponto;
import br.org.cesar.rotavital.rota.ResultadoRota;
import br.org.cesar.rotavital.rota.Roteirizador;

public final class ProcessadorPedido {

    private ProcessadorPedido() {
    }

    public static ResultadoAtendimentoPedido atenderPedido(
            IndiceEstoqueHash tabela,
            String tipoReceptor,
            TipoHemocomponente componente,
            int quantidadePedida,
            Ponto origem,
            Ponto[] destinos) {

        if (tabela == null) {
            throw new IllegalArgumentException("Tabela hash nula");
        }
        if (!Validacao.tipoSanguineoValido(tipoReceptor)) {
            throw new IllegalArgumentException("Tipo receptor invalido");
        }
        if (componente == null) {
            throw new IllegalArgumentException("Componente nulo");
        }
        if (quantidadePedida <= 0) {
            throw new IllegalArgumentException("Quantidade pedida deve ser positiva");
        }

        String[] retiradosTemp = new String[quantidadePedida];
        int totalRetirados = 0;
        int falta = quantidadePedida;

        while (falta > 0) {
            ItemEstoque melhor = null;
            int menorValidade = 0;

            for (int i = 0; i < CompatibilidadeABO.NUM_TIPOS_SANGUINEOS; i++) {
                String tipoDoador = CompatibilidadeABO.nomeTipo(i);
                if (!CompatibilidadeABO.podeDoar(tipoDoador, tipoReceptor)) {
                    continue;
                }

                ItemEstoque candidato = tabela.vencePrimeiro(tipoDoador, componente);
                if (candidato == null) {
                    continue;
                }

                int dataCandidato = Validade.paraInt(candidato.getValidade());
                if (melhor == null || dataCandidato < menorValidade) {
                    melhor = candidato;
                    menorValidade = dataCandidato;
                }
            }

            if (melhor == null) {
                break;
            }

            int qtdBaixa = Math.min(falta, melhor.getQuantidade());
            tabela.retirar(melhor.getTipoSanguineo(), componente, melhor.getCodigo(), qtdBaixa);

            for (int k = 0; k < qtdBaixa; k++) {
                retiradosTemp[totalRetirados++] = melhor.getCodigo();
            }
            falta -= qtdBaixa;
        }

        String[] codigosFinais = new String[totalRetirados];
        for (int i = 0; i < totalRetirados; i++) {
            codigosFinais[i] = retiradosTemp[i];
        }

        ResultadoRota rota = null;
        if (origem != null && destinos != null) {
            rota = Roteirizador.vizinhoMaisProximo(origem, destinos);
        }

        return new ResultadoAtendimentoPedido(
                codigosFinais,
                quantidadePedida - falta,
                falta,
                rota
        );
    }
}