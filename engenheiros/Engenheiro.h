#ifndef ENGENHEIRO_H
#define ENGENHEIRO_H

#include <string>

class Maquina;

class Engenheiro {
public:
    explicit Engenheiro(const std::string& nome);
    int obtemId() const;
    const std::string& obtemNome() const;
    Maquina* obtemMaquina();
    const Maquina* obtemMaquina() const;
    void atribui(Maquina* maquina);
    void liberta();

private:
    static int proximoId;
    int id;
    std::string nome;
    Maquina* maquina = nullptr;
};

#endif
