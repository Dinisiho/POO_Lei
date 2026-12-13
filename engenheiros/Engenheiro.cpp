#include "Engenheiro.h"

#include <ostream>

int Engenheiro::proximoId = 1;

Engenheiro::Engenheiro(const std::string& nomeEngenheiro)
    : id(proximoId++), nome(nomeEngenheiro) {}

int Engenheiro::obtemId() const noexcept { return id; }
const std::string& Engenheiro::obtemNome() const noexcept { return nome; }
bool Engenheiro::estaAssociado() const noexcept { return associado; }
Coordenada Engenheiro::obtemPosicaoMaquina() const noexcept { return posicaoMaquina; }

void Engenheiro::atribui(Coordenada posicao) noexcept {
    associado = true;
    posicaoMaquina = posicao;
}

void Engenheiro::liberta() noexcept {
    associado = false;
}

std::ostream& operator<<(std::ostream& saida, const Engenheiro& engenheiro) {
    saida << engenheiro.obtemId() << ' ' << engenheiro.obtemNome() << " | ";
    if (engenheiro.estaAssociado()) {
        saida << engenheiro.obtemPosicaoMaquina();
    } else {
        saida << "livre";
    }
    return saida;
}
