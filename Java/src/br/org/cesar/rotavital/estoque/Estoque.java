package br.org.cesar.rotavital.estoque;

import br.org.cesar.rotavital.compatibilidade.CompatibilidadeABO;
import br.org.cesar.rotavital.comum.TipoHemocomponente;
import br.org.cesar.rotavital.comum.Validacao;

import java.util.ArrayList;
import java.util.List;

/**
 * Estoque de hemocomponentes — lista simplesmente encadeada
 * (equivalente a estoque.h / estoque.c).
 *
 * Novos itens entram no fim da lista, mantendo a ordem de cadastro.
 *
 * Não usa java.util.LinkedList: os nós são implementados à mão, como na versão em C.
 */
public class Estoque {

    private static class NoEstoque {
        final ItemEstoque item;
        NoEstoque proximo;

        NoEstoque(ItemEstoque item) {
            this.item = item;
        }
    }

    private NoEstoque inicio;
    private int tamanho;

    /**
     * Insere uma cópia do item no fim da lista.
     * Não use num estoque ordenado por validade (Unidade 2): lá a inserção é
     * inserirPorValidade; este método quebraria a ordem.
     *
     * @throws IllegalArgumentException se algum campo for inválido
     * @throws EstoqueException         se o código já estiver cadastrado
     */
    public void inserir(ItemEstoque item) {
        validar(item);
        if (buscarNo(item.getCodigo()) != null) {
            throw new EstoqueException(EstoqueException.Motivo.CODIGO_DUPLICADO);
        }

        NoEstoque novo = new NoEstoque(new ItemEstoque(item));
        if (inicio == null) {
            inicio = novo; /* lista vazia: novo nó vira a cabeça */
        } else {
            NoEstoque ultimo = inicio;
            while (ultimo.proximo != null) {
                ultimo = ultimo.proximo;
            }
            ultimo.proximo = novo;
        }
        tamanho++;
    }

    /* ---------- Prioridade por validade (Unidade 2; equivalente a validade.c) ----------
     *
     * Num estoque usado por prioridade de validade, insira SEMPRE com
     * inserirPorValidade: o inserir() da Unidade 1 põe no fim e quebraria a ordem
     * (e vencePrimeiro devolveria o lote errado). Para conferir, use ordenadoPorValidade().
     * remover() e retirar() podem ser usados normalmente (tirar um nó não desordena).
     */

    /**
     * Insere uma cópia do item mantendo a lista ordenada por validade (mais próxima
     * no início). Validades iguais: o novo entra DEPOIS dos que já existem com a mesma
     * data (quem chegou antes sai antes). Equivalente a estoque_inserir_por_validade.
     * Complexidade: O(n): um laço percorre a lista para achar a posição
     * (mais um O(n) da checagem de código duplicado).
     *
     * @throws IllegalArgumentException se algum campo for inválido
     * @throws EstoqueException         se o código já estiver cadastrado
     */
    public void inserirPorValidade(ItemEstoque item) {
        validar(item);
        if (buscarNo(item.getCodigo()) != null) {
            throw new EstoqueException(EstoqueException.Motivo.CODIGO_DUPLICADO);
        }

        NoEstoque novo = new NoEstoque(new ItemEstoque(item));
        int dataNovo = Validade.paraInt(item.getValidade());

        /* Lista vazia ou novo vence ANTES do primeiro: vira a cabeça (< estrito). */
        if (inicio == null || dataNovo < Validade.paraInt(inicio.item.getValidade())) {
            novo.proximo = inicio;
            inicio = novo;
        } else {
            /* Avança enquanto o próximo vencer antes ou no mesmo dia do novo. */
            NoEstoque anterior = inicio;
            while (anterior.proximo != null
                    && Validade.paraInt(anterior.proximo.item.getValidade()) <= dataNovo) {
                anterior = anterior.proximo;
            }
            novo.proximo = anterior.proximo;
            anterior.proximo = novo;
        }
        tamanho++;
    }

    /**
     * true se a lista está em ordem de validade (cada lote vence no mesmo dia ou depois
     * do anterior). Serve para detectar mistura por engano com inserir().
     * Equivalente a estoque_ordenado_por_validade. Complexidade: O(n), um laço pela lista.
     */
    public boolean ordenadoPorValidade() {
        for (NoEstoque atual = inicio; atual != null && atual.proximo != null; atual = atual.proximo) {
            if (Validade.paraInt(atual.item.getValidade()) > Validade.paraInt(atual.proximo.item.getValidade())) {
                return false;
            }
        }
        return true;
    }

    /**
     * Cópia do lote que vence antes (o primeiro da lista), ou null se vazio.
     * Equivalente a estoque_vence_primeiro. Complexidade: O(1).
     */
    public ItemEstoque vencePrimeiro() {
        return inicio == null ? null : new ItemEstoque(inicio.item);
    }

    /**
     * Retira (dá baixa em) o lote inteiro que vence antes e o devolve.
     * Equivalente a estoque_dar_baixa_vence_primeiro. Complexidade: O(1).
     *
     * @throws EstoqueException (NAO_ENCONTRADO) se o estoque estiver vazio
     */
    public ItemEstoque darBaixaVencePrimeiro() {
        if (inicio == null) {
            throw new EstoqueException(EstoqueException.Motivo.NAO_ENCONTRADO);
        }
        ItemEstoque removido = inicio.item;
        inicio = inicio.proximo;
        tamanho--;
        return removido;
    }

    /**
     * Para a integração: entre os lotes do hemocomponente pedido cujo tipo pode doar
     * para tipoReceptor (CompatibilidadeABO), devolve uma cópia do que vence antes,
     * ou null se não houver (ou se o tipo do receptor for inválido).
     * Para dar baixa, use retirar(item.getCodigo(), quantidade).
     * Equivalente a estoque_vence_primeiro_compativel.
     * Complexidade: O(n) no pior caso (um laço pela lista, consulta O(1) à matriz por nó).
     */
    public ItemEstoque vencePrimeiroCompativel(String tipoReceptor, TipoHemocomponente componente) {
        int receptor = CompatibilidadeABO.indiceTipo(tipoReceptor);
        if (receptor == CompatibilidadeABO.TIPO_INVALIDO) {
            return null;
        }
        for (NoEstoque atual = inicio; atual != null; atual = atual.proximo) {
            if (atual.item.getComponente() == componente
                    && CompatibilidadeABO.podeDoarIndice(
                            CompatibilidadeABO.indiceTipo(atual.item.getTipoSanguineo()), receptor)) {
                return new ItemEstoque(atual.item);
            }
        }
        return null;
    }

    /**
     * Remove o item com o código informado.
     *
     * @throws EstoqueException se o código não existir
     */
    public void remover(String codigo) {
        NoEstoque anterior = null;
        NoEstoque atual = inicio;
        while (atual != null && !atual.item.getCodigo().equals(codigo)) {
            anterior = atual;
            atual = atual.proximo;
        }
        if (atual == null) {
            throw new EstoqueException(EstoqueException.Motivo.NAO_ENCONTRADO);
        }

        if (anterior == null) {
            inicio = atual.proximo;
        } else {
            anterior.proximo = atual.proximo;
        }
        tamanho--;
    }

    /**
     * Dá baixa em `quantidade` bolsas do item; remove o nó se zerar.
     *
     * @throws IllegalArgumentException se a quantidade não for positiva
     * @throws EstoqueException         se o código não existir ou não houver bolsas suficientes
     */
    public void retirar(String codigo, int quantidade) {
        if (quantidade <= 0) {
            throw new IllegalArgumentException("Quantidade deve ser maior que zero");
        }
        NoEstoque no = buscarNo(codigo);
        if (no == null) {
            throw new EstoqueException(EstoqueException.Motivo.NAO_ENCONTRADO);
        }
        if (no.item.getQuantidade() < quantidade) {
            throw new EstoqueException(EstoqueException.Motivo.QUANTIDADE_INSUFICIENTE);
        }

        no.item.setQuantidade(no.item.getQuantidade() - quantidade);
        if (no.item.getQuantidade() == 0) {
            remover(codigo);
        }
    }

    /** Retorna (uma cópia de) o item com o código informado, ou null. */
    public ItemEstoque buscar(String codigo) {
        NoEstoque no = buscarNo(codigo);
        return no == null ? null : new ItemEstoque(no.item);
    }

    /** Soma as bolsas disponíveis de um tipo sanguíneo + hemocomponente. */
    public int totalDisponivel(String tipoSanguineo, TipoHemocomponente componente) {
        int total = 0;
        if (tipoSanguineo == null) {
            return 0;
        }
        for (NoEstoque atual = inicio; atual != null; atual = atual.proximo) {
            if (atual.item.getComponente() == componente
                    && tipoSanguineo.equals(atual.item.getTipoSanguineo())) {
                total += atual.item.getQuantidade();
            }
        }
        return total;
    }

    /** Cópia dos itens na ordem da lista (útil para expor como JSON). */
    public List<ItemEstoque> listar() {
        List<ItemEstoque> lista = new ArrayList<>(tamanho);
        for (NoEstoque atual = inicio; atual != null; atual = atual.proximo) {
            lista.add(new ItemEstoque(atual.item));
        }
        return lista;
    }

    public int tamanho() {
        return tamanho;
    }

    public boolean vazio() {
        return inicio == null;
    }

    public void imprimir() {
        System.out.printf("Estoque (%d item(ns)):%n", tamanho);
        if (inicio == null) {
            System.out.println("  (vazio)");
            return;
        }
        System.out.printf("  %-15s %-4s %-16s %5s  %s%n", "CODIGO", "TIPO", "COMPONENTE", "QTD", "VALIDADE");
        for (NoEstoque atual = inicio; atual != null; atual = atual.proximo) {
            ItemEstoque i = atual.item;
            System.out.printf("  %-15s %-4s %-16s %5d  %s%n",
                    i.getCodigo(), i.getTipoSanguineo(), i.getComponente().getNome(),
                    i.getQuantidade(), i.getValidade());
        }
    }

    private NoEstoque buscarNo(String codigo) {
        if (codigo == null) {
            return null;
        }
        for (NoEstoque atual = inicio; atual != null; atual = atual.proximo) {
            if (atual.item.getCodigo().equals(codigo)) {
                return atual;
            }
        }
        return null;
    }

    private static void validar(ItemEstoque item) {
        if (item == null) {
            throw new IllegalArgumentException("Item nulo");
        }
        if (!Validacao.textoPreenchido(item.getCodigo(), ItemEstoque.TAM_CODIGO)) {
            throw new IllegalArgumentException("Codigo invalido");
        }
        if (!Validacao.tipoSanguineoValido(item.getTipoSanguineo())) {
            throw new IllegalArgumentException("Tipo sanguineo invalido");
        }
        if (item.getComponente() == null) {
            throw new IllegalArgumentException("Hemocomponente invalido");
        }
        if (item.getQuantidade() <= 0) {
            throw new IllegalArgumentException("Quantidade deve ser maior que zero");
        }
        if (!Validacao.dataValida(item.getValidade())) {
            throw new IllegalArgumentException("Validade invalida (use AAAA-MM-DD)");
        }
    }
}
