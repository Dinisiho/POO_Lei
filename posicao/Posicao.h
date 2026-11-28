#ifndef POSICAO_H
#define POSICAO_H

class Terreno;
class Maquina;
class Fabrica;

class Posicao {
public:
    Posicao(char tipoTerreno, int quantidade);
    ~Posicao();
    Posicao(const Posicao& outra);
    Posicao& operator=(const Posicao&) = delete;

    const Terreno& obtemTerreno() const;
    const Maquina* obtemMaquina() const;

private:
    friend class Fabrica;
    Terreno* terreno;
    Maquina* maquina = nullptr;

    Terreno& obtemTerreno();
    Maquina* obtemMaquina();
    void instalaMaquina(Maquina* nova);
    void removeMaquina();
    bool transformaDepositoEsgotado();
};

#endif
