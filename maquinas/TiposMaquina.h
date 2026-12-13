#ifndef TIPOS_MAQUINA_H
#define TIPOS_MAQUINA_H

#include "Maquina.h"
#include <array>
#include <vector>

class Perfuradora : public Maquina {
public:
    explicit Perfuradora(char direcao);
    Maquina* clone() const override;
    void preparaInstante(Terreno& terreno, long long instante,
                         std::mt19937& gerador, std::string& evento) override;
    int obtemCustoMelhoria() const noexcept override;
    void melhora() override;

private:
    int probabilidadePerda;
    int progresso = 0;
    struct Entrada {
        ItemGuardado item;
        long long instante;
    };
    std::vector<Entrada> pendentes;

    void descreveConteudo(std::ostream& saida, bool detalhe) const override;
    ItemGuardado obtemSaida(long long instante) const override;
    void removeSaida() override;
};

class Transportador : public Maquina {
public:
    explicit Transportador(char direcao);
    Maquina* clone() const override;
    char obtemSimbolo() const noexcept override;

private:
    struct Entrada {
        ItemGuardado item;
        long long instante;
    };
    std::vector<Entrada> conteudo;
    bool recebe(const ItemGuardado& item, long long instante) override;
    ItemGuardado obtemSaida(long long instante) const override;
    void removeSaida() override;
    void descreveConteudo(std::ostream& saida, bool detalhe) const override;
};

class Refinaria : public Maquina {
public:
    explicit Refinaria(char direcao);
    Maquina* clone() const override;
    void preparaInstante(Terreno& terreno, long long instante,
                         std::mt19937& gerador, std::string& evento) override;
private:
    ItemGuardado conteudo;
    int progresso = 0;
    long long instanteEntrada = 0;
    long long instanteConclusao = 0;
    bool pronta = false;
    bool recebe(const ItemGuardado& item, long long instante) override;
    ItemGuardado obtemSaida(long long instante) const override;
    void removeSaida() override;
    void descreveConteudo(std::ostream& saida, bool detalhe) const override;
};

class Oficina : public Maquina {
public:
    explicit Oficina(char direcao);
    Maquina* clone() const override;
    void preparaInstante(Terreno& terreno, long long instante,
                         std::mt19937& gerador, std::string& evento) override;
    int obtemCustoMelhoria() const noexcept override;
    void melhora() override;

private:
    struct Ingrediente {
        ItemGuardado modelo;
        int necessario;
        int recebido;
    };

    std::array<Ingrediente, 3> receita;
    int progresso = 0;
    int melhorias = 0;
    std::vector<ItemGuardado> produzidos;
    bool emProducao = false;
    long long instanteInicio = 0;
    long long instanteConclusao = 0;

    int obtemDuracao() const noexcept;
    bool receitaCompleta() const noexcept;
    bool recebe(const ItemGuardado& item, long long instante) override;
    ItemGuardado obtemSaida(long long instante) const override;
    void removeSaida() override;
    void descreveConteudo(std::ostream& saida, bool detalhe) const override;
};

class Lancador : public Maquina {
public:
    explicit Lancador(char direcao);
    Maquina* clone() const override;
    void preparaInstante(Terreno& terreno, long long instante,
                         std::mt19937& gerador, std::string& evento) override;
    ItemGuardado recolheEnvio() override;
    int obtemCustoMelhoria() const noexcept override;
    void melhora() override;

private:
    ItemGuardado conteudo;
    ItemGuardado envio;
    int recarga = 0;
    int probabilidadePerda;
    long long instanteEntrada = 0;

    bool recebe(const ItemGuardado& item, long long instante) override;
    void descreveConteudo(std::ostream& saida, bool detalhe) const override;
};

#endif
