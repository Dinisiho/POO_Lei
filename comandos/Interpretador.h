#ifndef INTERPRETADOR_H
#define INTERPRETADOR_H

#include "../fabrica/Fabrica.h"
#include "../posicao/Coordenada.h"
#include <cstddef>
#include <fstream>
#include <iosfwd>
#include <string>
#include <vector>
#include <map>

class Comando;

class Interpretador {
public:
    Interpretador();
    ~Interpretador();

    Interpretador(const Interpretador&) = delete;
    Interpretador& operator=(const Interpretador&) = delete;

    void processaLinha(const std::string& linha, std::ostream& saida);
    void executaFicheiro(const std::string& caminho, std::ostream& saida);
    void mostraAjuda(const std::string& nome, std::ostream& saida) const;

    Fabrica& obtemFabrica() noexcept;
    void criaFabrica(int linhas, int colunas, std::ostream& saida);
    void carregaFabrica(const std::string& caminho, std::ostream& saida);
    void consultaPosicoes(Coordenada centro, int raio, std::ostream& saida) const;
    void mostraEstado(std::ostream& saida) const;
    void mostraFabrica(std::ostream& saida) const;

    void grava(const std::string& nome, std::ostream& saida);
    void recupera(const std::string& nome, std::ostream& saida);
    void termina() noexcept;
    bool terminou() const noexcept;

private:
    struct FicheiroComandos {
        std::string caminho;
        std::string caminhoNormalizado;
        std::ifstream entrada;
        std::size_t numeroLinha = 0;
    };

    std::vector<Comando*> comandos;
    std::vector<FicheiroComandos> ficheirosEmExecucao;
    Fabrica* fabrica;
    std::map<std::string, Fabrica> salvaguardas;
    bool terminar;

    const Comando* procuraComando(const std::string& nome) const;
};

#endif
