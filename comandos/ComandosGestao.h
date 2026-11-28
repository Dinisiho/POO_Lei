#ifndef COMANDOS_GESTAO_H
#define COMANDOS_GESTAO_H

#include "Comando.h"

class ComandoComAjuda : public Comando {
public:
    ComandoComAjuda(const std::string& nome, const std::string& descricao);
    const std::string& nome() const override;
    void ajuda(std::ostream& saida) const override;

private:
    std::string nomeComando;
    std::string descricaoAjuda;
};

class ComandoContrata : public ComandoComAjuda {
public:
    ComandoContrata();
    void executa(Interpretador& interpretador, const std::string& argumentos,
                 std::ostream& saida) const override;
    bool valida(const std::string& argumentos, std::ostream& erros) const override;
};

class ComandoAtribui : public ComandoComAjuda {
public:
    ComandoAtribui();
    void executa(Interpretador& interpretador, const std::string& argumentos,
                 std::ostream& saida) const override;
    bool valida(const std::string& argumentos, std::ostream& erros) const override;
};

class ComandoDespede : public ComandoComAjuda {
public:
    ComandoDespede();
    void executa(Interpretador& interpretador, const std::string& argumentos,
                 std::ostream& saida) const override;
    bool valida(const std::string& argumentos, std::ostream& erros) const override;
};

class ComandoGrava : public ComandoComAjuda {
public:
    ComandoGrava();
    void executa(Interpretador& interpretador, const std::string& argumentos,
                 std::ostream& saida) const override;
    bool valida(const std::string& argumentos, std::ostream& erros) const override;
};

class ComandoRecupera : public ComandoComAjuda {
public:
    ComandoRecupera();
    void executa(Interpretador& interpretador, const std::string& argumentos,
                 std::ostream& saida) const override;
    bool valida(const std::string& argumentos, std::ostream& erros) const override;
};

#endif
