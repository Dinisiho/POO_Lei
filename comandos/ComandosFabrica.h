#ifndef COMANDOS_FABRICA_H
#define COMANDOS_FABRICA_H

#include "Comando.h"

class ComandoFabrica : public Comando {
public:
    ComandoFabrica();
    bool exigeFabrica() const override { return false; }
    bool valida(const std::string& argumentos, std::ostream& erros) const override;
    void executa(Interpretador& interpretador, const std::string& argumentos,
                std::ostream& saida) const override;
    void ajuda(std::ostream& saida) const override;
};

class ComandoCarrega : public Comando {
public:
    ComandoCarrega();
    bool exigeFabrica() const override { return false; }
    bool valida(const std::string& argumentos, std::ostream& erros) const override;
    void executa(Interpretador& interpretador, const std::string& argumentos,
                std::ostream& saida) const override;
    void ajuda(std::ostream& saida) const override;
};

class ComandoLPosicao : public Comando {
public:
    ComandoLPosicao();
    bool valida(const std::string& argumentos, std::ostream& erros) const override;
    void executa(Interpretador& interpretador, const std::string& argumentos,
                std::ostream& saida) const override;
    void ajuda(std::ostream& saida) const override;
};

#endif
