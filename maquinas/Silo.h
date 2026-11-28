#ifndef SILO_H
#define SILO_H

#include "Maquina.h"
#include "../settings/Settings.h"

class Silo : public Maquina {
public:
    explicit Silo(char direcao);
    ~Silo() override;
    Maquina* clone() const override;
    int obtemCustoMelhoria() const override;
    void melhora() override;
    void preparaInstante(Terreno& terreno, long long instante,
                         std::mt19937& gerador, std::string& evento) override;

private:
    Silo(const Silo& outro);
    struct No {
        ItemGuardado item;
        long long instanteEntrada;
        No* seguinte;
    };

    int probabilidadePerda = Settings::silo_prob_perda;
    No* primeiro = nullptr;
    No* ultimo = nullptr;
    long long quantidade = 0;

    void descreveConteudo(std::ostream& saida, bool detalhe) const override;
    ItemGuardado obtemSaida(long long instante) const override;
    bool recebe(const ItemGuardado& item, long long instante) override;
    void removeSaida() override;
};

#endif
