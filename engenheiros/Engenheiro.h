#ifndef ENGENHEIRO_H
#define ENGENHEIRO_H

#include <string>

class Maquina;

class Engenheiro {
public:
    explicit Engenheiro(const std::string& nome);
    int obtemId() const;
    const std::string& obtemNome() const;
    const Maquina* obtemMaquina() const;

private:
    friend class Fabrica;
    Maquina* obtemMaquina();
    void atribui(Maquina* maquina);
    void liberta();
    static int proximoId;
    int id;
    std::string nome;
    Maquina* maquina = nullptr;
};

#endif
