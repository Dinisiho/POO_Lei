#ifndef COMANDOS_GESTAO_H
#define COMANDOS_GESTAO_H

#include "Comando.h"

class ComandoContrata : public Comando {
public:
    ComandoContrata();
    void executa(Interpretador& interpretador, const std::string& argumentos,
                 std::ostream& saida) const override;
    bool valida(const std::string& argumentos, std::ostream& erros) const override;
};

class ComandoAtribui : public Comando {
public:
    ComandoAtribui();
    void executa(Interpretador& interpretador, const std::string& argumentos,
                 std::ostream& saida) const override;
    bool valida(const std::string& argumentos, std::ostream& erros) const override;
};

class ComandoDespede : public Comando {
public:
    ComandoDespede();
    void executa(Interpretador& interpretador, const std::string& argumentos,
                 std::ostream& saida) const override;
    bool valida(const std::string& argumentos, std::ostream& erros) const override;
};

class ComandoGrava : public Comando {
public:
    ComandoGrava();
    void executa(Interpretador& interpretador, const std::string& argumentos,
                 std::ostream& saida) const override;
    bool valida(const std::string& argumentos, std::ostream& erros) const override;
};

class ComandoRecupera : public Comando {
public:
    ComandoRecupera();
    void executa(Interpretador& interpretador, const std::string& argumentos,
                 std::ostream& saida) const override;
    bool valida(const std::string& argumentos, std::ostream& erros) const override;
};

#endif
