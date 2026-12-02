package br.org.cesar.rotavital.hash;

import br.org.cesar.rotavital.comum.TipoHemocomponente;
import br.org.cesar.rotavital.comum.Validacao;
import br.org.cesar.rotavital.estoque.Estoque;
import br.org.cesar.rotavital.estoque.EstoqueException;
import br.org.cesar.rotavital.estoque.ItemEstoque;

/**
 * Índice de estoque por tabela hash com encadeamento separado (separate chaining),
 * equivalente a hash_estoque.h / hash_estoque.c.
 *
 * Não usa java.util.HashMap nem java.util.LinkedList: o vetor de baldes e o
 * encadeamento de colisões são implementados à mão, exatamente como na versão em C.
 *
 * ESCOLHA DA CHAVE:
 *   Combinação "<tipoSanguineo>|<componente>" (ex.: "O+|Hemacias", "A-|Hemacias"),
 *   e não o código do lote. No atendimento de pedidos hospitalares, consulta-se por
 *   tipo sanguíneo compatível (via CompatibilidadeABO) + hemocomponente. Dentro de
 *   cada entrada, os lotes ficam na classe Estoque mantida ordenada por validade
 *   (inserirPorValidade).
 *
 * FUNÇÃO DE ESPALHAMENTO:
 *   Hash polinomial de base 31 com módulo a cada caractere:
 *     h = (h * 31L + (chave.charAt(i) & 0xFF)) % capacidade
 *   Gera exatamente os mesmos índices de balde que hash_calcular_indice em C.
 *
 * COMPLEXIDADE (m = capacidade, k = chaves distintas, α = k/m fator de carga):
 *   - calcularIndice / montarChave: O(1) no domínio (chaves têm no máximo 19 chars).
 *   - consultar / vencePrimeiro: O(1 + α) no caso médio; O(k) no pior caso.
 *   - inserir: O(1 + α + l) no caso médio; O(k + l) no pior caso (l = lotes na chave).
 *   - retirar / removerChave: O(1 + α + l) no caso médio; O(k + l) no pior caso.
 */
public class IndiceEstoqueHash {

    public static final int CAPACIDADE_PADRAO = 17;

    /** Nó de entrada de um balde (equivalente ao struct EntradaHash de hash_estoque.h). */
    private static class EntradaHash {
        final String chave;
        final Estoque lotes;
        EntradaHash proximo;

        EntradaHash(String chave) {
            this.chave = chave;
            this.lotes = new Estoque();
        }
    }

    private final EntradaHash[] baldes;
    private final int capacidade;
    private int quantidadeChaves;
    private int totalLotes;
    private int colisoes;

    /** Cria uma tabela hash com CAPACIDADE_PADRAO (17) baldes. O(1). */
    public IndiceEstoqueHash() {
        this(CAPACIDADE_PADRAO);
    }

    /**
     * Cria uma tabela hash vazia com `capacidade` baldes (equivalente a hash_criar).
     * Complexidade: O(m), onde m = capacidade.
     *
     * @throws IllegalArgumentException se capacidade <= 0
     */
    public IndiceEstoqueHash(int capacidade) {
        if (capacidade <= 0) {
            throw new IllegalArgumentException("Capacidade da tabela hash deve ser positiva");
        }
        this.baldes = new EntradaHash[capacidade];
        this.capacidade = capacidade;
    }

    /**
     * Monta a chave "<tipoSanguineo>|<componente>" (ex.: "O+|Hemacias"), ou retorna null
     * se o tipo sanguíneo ou o componente forem inválidos. Equivalente a hash_montar_chave.
     * Complexidade: O(1).
     */
    public static String montarChave(String tipoSanguineo, TipoHemocomponente componente) {
        if (!Validacao.tipoSanguineoValido(tipoSanguineo) || componente == null) {
            return null;
        }
        return tipoSanguineo + "|" + componente.getNome();
    }

    /**
     * Função de espalhamento polinomial (base 31), equivalente a hash_calcular_indice.
     * Retorna um índice em 0..(capacidade - 1), ou -1 se chave for null/vazia ou capacidade <= 0.
     * Complexidade: O(c) no tamanho da chave; O(1) para as chaves do domínio.
     */
    public static int calcularIndice(String chave, int capacidade) {
        if (chave == null || chave.isEmpty() || capacidade <= 0) {
            return -1;
        }
        long hash = 0;
        for (int i = 0; i < chave.length(); i++) {
            hash = (hash * 31L + (chave.charAt(i) & 0xFF)) % capacidade;
        }
        return (int) hash;
    }

    /* Caso médio: O(1 + α); pior caso: O(k) (um laço pela cadeia do balde). */
    private EntradaHash buscarEntrada(String chave, int indice) {
        for (EntradaHash atual = baldes[indice]; atual != null; atual = atual.proximo) {
            if (atual.chave.equals(chave)) {
                return atual;
            }
        }
        return null;
    }

    /**
     * Insere um lote na tabela hash mantendo os lotes da chave ordenados por validade.
     * Equivalente a hash_inserir.
     * Complexidade: caso médio O(1 + α + l); pior caso O(k + l).
     *
     * @throws IllegalArgumentException se o item ou algum campo for inválido
     * @throws EstoqueException         com CODIGO_DUPLICADO se o código já existir na chave
     */
    public void inserir(ItemEstoque item) {
        if (item == null) {
            throw new IllegalArgumentException("Item nao pode ser nulo");
        }
        String chave = montarChave(item.getTipoSanguineo(), item.getComponente());
        if (chave == null) {
            throw new IllegalArgumentException("Tipo sanguineo ou hemocomponente invalido");
        }

        int indice = calcularIndice(chave, capacidade);
        EntradaHash entrada = buscarEntrada(chave, indice);
        if (entrada != null) {
            entrada.lotes.inserirPorValidade(item);
            totalLotes++;
            return;
        }

        EntradaHash nova = new EntradaHash(chave);
        nova.lotes.inserirPorValidade(item);

        /* Se o balde já tinha outra entrada, trata colisão por encadeamento separado. */
        if (baldes[indice] != null) {
            colisoes++;
        }
        nova.proximo = baldes[indice];
        baldes[indice] = nova;
        quantidadeChaves++;
        totalLotes++;
    }

    /**
     * Consulta o Estoque (ordenado por validade) da chave (tipoSanguineo, componente),
     * ou retorna null se não houver lotes cadastrados para ela. Equivalente a hash_consultar.
     * Complexidade: caso médio O(1 + α); pior caso O(k).
     */
    public Estoque consultar(String tipoSanguineo, TipoHemocomponente componente) {
        String chave = montarChave(tipoSanguineo, componente);
        if (chave == null) {
            return null;
        }
        int indice = calcularIndice(chave, capacidade);
        EntradaHash entrada = buscarEntrada(chave, indice);
        return entrada != null ? entrada.lotes : null;
    }

    /**
     * Retorna cópia do lote que vence primeiro para (tipoSanguineo, componente), ou null.
     * Equivalente a hash_vence_primeiro.
     * Complexidade: caso médio O(1 + α); pior caso O(k).
     */
    public ItemEstoque vencePrimeiro(String tipoSanguineo, TipoHemocomponente componente) {
        Estoque lotes = consultar(tipoSanguineo, componente);
        return lotes != null ? lotes.vencePrimeiro() : null;
    }

    /**
     * Busca um lote específico pelo código dentro da chave (tipoSanguineo, componente).
     * Equivalente a hash_buscar_lote.
     * Complexidade: caso médio O(1 + α + l); pior caso O(k + l).
     */
    public ItemEstoque buscarLote(String tipoSanguineo, TipoHemocomponente componente, String codigo) {
        Estoque lotes = consultar(tipoSanguineo, componente);
        if (lotes == null || codigo == null) {
            return null;
        }
        return lotes.buscar(codigo);
    }

    private void desvincularEntrada(int indice, EntradaHash alvo) {
        EntradaHash anterior = null;
        EntradaHash atual = baldes[indice];

        while (atual != null && atual != alvo) {
            anterior = atual;
            atual = atual.proximo;
        }
        if (atual == null) {
            return;
        }
        if (anterior == null) {
            baldes[indice] = atual.proximo;
        } else {
            anterior.proximo = atual.proximo;
        }
        quantidadeChaves--;
    }

    /**
     * Dá baixa em `quantidade` bolsas de um lote dentro da chave. Se o lote zerar,
     * é removido; se a chave ficar vazia, a entrada é removida do balde.
     * Equivalente a hash_retirar.
     * Complexidade: caso médio O(1 + α + l); pior caso O(k + l).
     *
     * @throws IllegalArgumentException se os parâmetros forem inválidos
     * @throws EstoqueException         com NAO_ENCONTRADO ou QUANTIDADE_INSUFICIENTE
     */
    public void retirar(String tipoSanguineo, TipoHemocomponente componente,
                        String codigo, int quantidade) {
        String chave = montarChave(tipoSanguineo, componente);
        if (chave == null || codigo == null || codigo.isEmpty() || quantidade <= 0) {
            throw new IllegalArgumentException("Parametros invalidos para retirada");
        }
        int indice = calcularIndice(chave, capacidade);
        EntradaHash entrada = buscarEntrada(chave, indice);
        if (entrada == null) {
            throw new EstoqueException(EstoqueException.Motivo.NAO_ENCONTRADO);
        }

        int tamanhoAntes = entrada.lotes.tamanho();
        entrada.lotes.retirar(codigo, quantidade);
        if (entrada.lotes.tamanho() < tamanhoAntes) {
            totalLotes--;
        }
        if (entrada.lotes.vazio()) {
            desvincularEntrada(indice, entrada);
        }
    }

    /**
     * Remove toda a entrada (e todos os lotes) de uma chave da tabela hash.
     * Equivalente a hash_remover_chave.
     * Complexidade: caso médio O(1 + α); pior caso O(k).
     *
     * @throws IllegalArgumentException se tipo ou componente forem inválidos
     * @throws EstoqueException         com NAO_ENCONTRADO se a chave não existir
     */
    public void removerChave(String tipoSanguineo, TipoHemocomponente componente) {
        String chave = montarChave(tipoSanguineo, componente);
        if (chave == null) {
            throw new IllegalArgumentException("Tipo sanguineo ou hemocomponente invalido");
        }
        int indice = calcularIndice(chave, capacidade);
        EntradaHash entrada = buscarEntrada(chave, indice);
        if (entrada == null) {
            throw new EstoqueException(EstoqueException.Motivo.NAO_ENCONTRADO);
        }
        totalLotes -= entrada.lotes.tamanho();
        desvincularEntrada(indice, entrada);
    }

    /**
     * Soma as bolsas disponíveis para (tipoSanguineo, componente). Retorna 0 se não houver.
     * Equivalente a hash_total_disponivel.
     * Complexidade: caso médio O(1 + α + l); pior caso O(k + l).
     */
    public int totalDisponivel(String tipoSanguineo, TipoHemocomponente componente) {
        Estoque lotes = consultar(tipoSanguineo, componente);
        if (lotes == null) {
            return 0;
        }
        return lotes.totalDisponivel(tipoSanguineo, componente);
    }

    public int getCapacidade() {
        return capacidade;
    }

    public int getQuantidadeChaves() {
        return quantidadeChaves;
    }

    public int getTotalLotes() {
        return totalLotes;
    }

    public int getColisoes() {
        return colisoes;
    }
}
