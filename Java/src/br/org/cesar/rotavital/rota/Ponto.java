package br.org.cesar.rotavital.rota;

/**
 * Ponto no mapa com nome e coordenadas (x, y), equivalente ao struct Ponto de rota.h.
 *
 * POJO com construtor vazio e getters/setters para facilitar futura integração.
 */
public class Ponto {

    private String nome;
    private double x;
    private double y;

    public Ponto() {
    }

    public Ponto(String nome, double x, double y) {
        this.nome = nome;
        this.x = x;
        this.y = y;
    }

    /** Construtor de cópia, para a rota não depender de objetos alterados fora dela. */
    public Ponto(Ponto outro) {
        this(outro.nome, outro.x, outro.y);
    }

    public String getNome() {
        return nome;
    }

    public void setNome(String nome) {
        this.nome = nome;
    }

    public double getX() {
        return x;
    }

    public void setX(double x) {
        this.x = x;
    }

    public double getY() {
        return y;
    }

    public void setY(double y) {
        this.y = y;
    }

    @Override
    public String toString() {
        return nome + " (" + x + ", " + y + ")";
    }
}
