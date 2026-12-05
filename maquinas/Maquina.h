#ifndef MAQUINA_H
#define MAQUINA_H

#include "../itens/ItemGuardado.h"
#include <iosfwd>
#include <random>
#include <string>

class Terreno;

class Maquina {
public:
    virtual ~Maquina() = default;
    virtual Maquina* clone() const = 0;
    Maquina& operator=(const Maquina&) = delete;

    static Maquina* cria(char tipo, char direcao);
    static bool direcaoValida(char direcao);
    char obtemDirecao() const;
    void deslocaParaSaida(int& linha, int& coluna) const;
    int obtemCusto() const;
    void roda(char novaDirecao);
    void atualizaNumeroEngenheiros(int quantidade);
    // Custo negativo indica que nao existe uma melhoria disponivel.
    virtual int obtemCustoMelhoria() const;
    virtual void melhora();
    virtual ItemGuardado recolheEnvio();
    virtual char obtemSimbolo() const;
    void descreve(std::ostream& saida, bool detalhe) const;

    virtual void preparaInstante(Terreno& terreno, long long instante,
                                 std::mt19937& gerador, std::string& evento);
    ItemGuardado itemParaEntregar(long long instante) const;
    bool tentaEntregar(Maquina& destino, long long instante);

protected:
    Maquina(const std::string& nome, char simbolo, int custo, char direcao);
    Maquina(const Maquina& outra);
    char obtemSetaDirecao() const;
    int duracaoEfetiva(int duracaoBase) const;
    bool perdeItem(int probabilidade, std::mt19937& gerador) const;
    virtual void descreveConteudo(std::ostream& saida, bool detalhe) const;

private:
    int numeroEngenheiros = 0;
    std::string nome;
    char simbolo;
    int custo;
    char direcao;

    virtual ItemGuardado obtemSaida(long long instante) const;
    virtual bool recebe(const ItemGuardado& item, long long instante);
    virtual void removeSaida();
};

#endif
