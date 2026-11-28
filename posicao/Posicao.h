#ifndef POSICAO_H
#define POSICAO_H

#include <random>
#include <string>

class Terreno;
class Maquina;

class Posicao {
public:
    Posicao(char tipoTerreno, int quantidade);
    ~Posicao();
    Posicao(const Posicao& outra);
    Posicao& operator=(const Posicao&) = delete;

    const Terreno& obtemTerreno() const;
    const Maquina* obtemMaquina() const;
    Maquina* obtemMaquina();

    // A posicao assume a propriedade da maquina apenas em caso de sucesso.
    bool instalaMaquina(Maquina* nova);
    void removeMaquina();
    void preparaInstante(long long instante, std::mt19937& gerador,
                         std::string& evento);
    bool transformaDepositoEsgotado();

private:
    Terreno* terreno;
    Maquina* maquina = nullptr;
};

#endif
