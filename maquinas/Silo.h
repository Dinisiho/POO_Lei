#ifndef SILO_H
#define SILO_H

#include "Maquina.h"
#include <cstddef>

class Silo : public Maquina {
public:
    explicit Silo(char direcao);
    ~Silo() override;
    Maquina* clone() const override;
    int obtemCustoMelhoria() const noexcept override;
    void melhora() override;
    void preparaInstante(Terreno& terreno, long long instante,
                         std::mt19937& gerador, std::string& evento) override;

private:
    Silo(const Silo& outro);
    struct Entrada {
        ItemGuardado item;
        long long instanteEntrada = 0;
    };

    int probabilidadePerda;
    Entrada* entradas = nullptr;
    std::size_t quantidade = 0;

    void descreveConteudo(std::ostream& saida, bool detalhe) const override;
    ItemGuardado obtemSaida(long long instante) const override;
    bool recebe(const ItemGuardado& item, long long instante) override;
    void removeSaida() override;
};

#endif
