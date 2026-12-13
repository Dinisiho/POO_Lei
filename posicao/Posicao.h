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
    Posicao(Posicao&& outra) noexcept;
    Posicao& operator=(Posicao outra) noexcept;

    const Terreno& obtemTerreno() const noexcept;
    const Maquina* obtemMaquina() const noexcept;
    Maquina* obtemMaquina() noexcept;

    // A posicao assume a propriedade da maquina apenas em caso de sucesso.
    bool instalaMaquina(Maquina* nova) noexcept;
    void removeMaquina() noexcept;
    void preparaInstante(long long instante, std::mt19937& gerador,
                         std::string& evento);
    bool transformaDepositoEsgotado();

private:
    Terreno* terreno = nullptr;
    Maquina* maquina = nullptr;
};

#endif
