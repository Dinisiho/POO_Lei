#include "Coordenada.h"

#include <ostream>
#include <sstream>

Coordenada::Coordenada(int novaLinha, int novaColuna) noexcept
    : linha(novaLinha), coluna(novaColuna) {}

int Coordenada::obtemLinha() const noexcept { return linha; }

int Coordenada::obtemColuna() const noexcept { return coluna; }

int Coordenada::distanciaTabuleiro(const Coordenada& outra) const noexcept {
    int difLinha = linha - outra.linha;
    int difColuna = coluna - outra.coluna;
    if (difLinha < 0) difLinha = -difLinha;
    if (difColuna < 0) difColuna = -difColuna;
    return difLinha > difColuna ? difLinha : difColuna;
}

std::string Coordenada::comoTexto() const {
    std::ostringstream oss;
    oss << *this;
    return oss.str();
}

bool Coordenada::tentaLer(const std::string& texto, Coordenada& destino) noexcept {
    if (texto.size() != 2 ||
        texto[0] < 'a' || texto[0] > 'z' ||
        texto[1] < 'a' || texto[1] > 'z') {
        return false;
    }
    destino = Coordenada(texto[0] - 'a', texto[1] - 'a');
    return true;
}

Coordenada& Coordenada::operator+=(const Coordenada& deslocamento) noexcept {
    linha += deslocamento.linha;
    coluna += deslocamento.coluna;
    return *this;
}

bool Coordenada::operator==(const Coordenada& outra) const noexcept {
    return linha == outra.linha && coluna == outra.coluna;
}

bool Coordenada::operator!=(const Coordenada& outra) const noexcept {
    return !(*this == outra);
}

bool Coordenada::operator<(const Coordenada& outra) const noexcept {
    if (linha != outra.linha) return linha < outra.linha;
    return coluna < outra.coluna;
}

Coordenada operator+(Coordenada a, const Coordenada& b) noexcept {
    a += b;
    return a;
}

std::ostream& operator<<(std::ostream& saida, const Coordenada& coord) {
    return saida << char('a' + coord.obtemLinha()) << char('a' + coord.obtemColuna());
}
