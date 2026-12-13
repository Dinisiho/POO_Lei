#include "Comando.h"
#include "Interpretador.h"
#include "../maquinas/Maquina.h"

#include <ostream>
#include <sstream>

Comando::Comando(const std::string& nome, const std::string& sintaxe, const std::string& detalhe)
    : nomeComando(nome), sintaxeComando(sintaxe), detalheAjuda(detalhe) {}

const std::string& Comando::nome() const noexcept {
    return nomeComando;
}

const std::string& Comando::sintaxe() const noexcept {
    return sintaxeComando;
}

void Comando::ajuda(std::ostream& saida) const {
    saida << sintaxeComando << '\n' << detalheAjuda;
}

bool Comando::exigeFabrica() const noexcept {
    return true;
}

void Comando::apresentaResultado(Interpretador& interpretador, const std::string& erro,
                                 const std::string& confirmacao, std::ostream& saida) {
    if (!erro.empty()) {
        saida << "Erro: " << erro << '\n';
        return;
    }
    saida << confirmacao << '\n';
    interpretador.mostraFabrica(saida);
}

std::vector<std::string> Comando::separa(const std::string& argumentos) {
    std::istringstream entrada(argumentos);
    std::vector<std::string> parametros;
    std::string palavra;
    while (entrada >> palavra) {
        parametros.push_back(palavra);
    }
    return parametros;
}

bool Comando::numeroInteiro(const std::string& texto, int& numero) {
    std::istringstream entrada(texto);
    char restante;
    return (entrada >> numero) && !(entrada >> restante);
}

bool Comando::lePosicao(const std::string& texto, Coordenada& destino) noexcept {
    return Coordenada::tentaLer(texto, destino);
}

bool Comando::posicaoValida(const std::string& texto) noexcept {
    Coordenada destino;
    return lePosicao(texto, destino);
}

bool Comando::direcaoValida(const std::string& texto) noexcept {
    return texto.size() == 1 && Maquina::direcaoValida(texto[0]);
}

bool Comando::tipoMaquinaValido(const std::string& texto) {
    return texto.size() == 1 && Maquina::tipoValido(texto[0]);
}

bool Comando::quantidadeValida(const std::vector<std::string>& parametros,
                              std::size_t minimo, std::size_t maximo, std::ostream& erros) {
    const std::size_t quantidade = parametros.size();
    if (quantidade < minimo || quantidade > maximo) {
        erros << "Erro: numero incorreto de parametros. Consulta 'ajuda <comando>'.\n";
        return false;
    }
    return true;
}
