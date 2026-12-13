#ifndef MAQUINA_H
#define MAQUINA_H

#include "../itens/ItemGuardado.h"
#include "../posicao/Coordenada.h"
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
    static bool tipoValido(char tipo);
    static bool direcaoValida(char direcao) noexcept;
    char obtemDirecao() const noexcept;
    Coordenada deslocaParaSaida(Coordenada origem) const noexcept;
    int obtemCusto() const noexcept;
    void roda(char novaDirecao) noexcept;
    void atualizaNumeroEngenheiros(int quantidade) noexcept;
    // Custo negativo indica que nao existe uma melhoria disponivel.
    virtual int obtemCustoMelhoria() const noexcept;
    virtual void melhora();
    virtual ItemGuardado recolheEnvio();
    virtual char obtemSimbolo() const noexcept;
    void descreve(std::ostream& saida, bool detalhe) const;

    virtual void preparaInstante(Terreno& terreno, long long instante,
                                 std::mt19937& gerador, std::string& evento);
    ItemGuardado itemParaEntregar(long long instante) const;
    bool tentaEntregar(Maquina& destino, long long instante);

protected:
    Maquina(const std::string& nome, char simbolo, int custo, char direcao);
    Maquina(const Maquina& outra);
    char obtemSetaDirecao() const noexcept;
    int duracaoEfetiva(int duracaoBase) const noexcept;
    static int custoMelhoriaProbabilidade(int probabilidadeAtual, int reducao, int custo) noexcept;
    static void aplicaMelhoriaProbabilidade(int& probabilidadeAtual, int reducao) noexcept;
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
