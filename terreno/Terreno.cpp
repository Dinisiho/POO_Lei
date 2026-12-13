#include "Terreno.h"
#include "../itens/TiposItem.h"

#include <map>
#include <ostream>
#include <sstream>

namespace {
    struct Recurso {
        const Item* modelo;
        const char* nome;
    };

    const Recurso* procuraRecurso(char simbolo) {
        static const MinerioFerro ferro;
        static const SilicioBruto silicio;
        static const Gelo gelo;
        static const std::map<char, Recurso> recursos{
            {'%', {&ferro, "minerio de ferro"}},
            {'$', {&silicio, "silicio bruto"}},
            {'~', {&gelo, "gelo"}},
        };
        const auto it = recursos.find(simbolo);
        return it != recursos.end() ? &it->second : nullptr;
    }
}

Terreno* Terreno::cria(char tipo, int quantidade) {
    if (tipo == '#') return new Cratera();
    if (procuraRecurso(tipo) != nullptr && quantidade > 0) return new Deposito(tipo, quantidade);
    return new Solo();
}

bool Terreno::permiteMaquina() const noexcept { return true; }
bool Terreno::temRecurso() const noexcept { return false; }
ItemGuardado Terreno::extrai() { return {}; }
bool Terreno::esgotado() const noexcept { return false; }
bool Cratera::permiteMaquina() const noexcept { return false; }

std::ostream& operator<<(std::ostream& saida, const Terreno& terreno) {
    return saida << terreno.descricao();
}

char Solo::obtemSimbolo() const noexcept {
    return ' ';
}

char Cratera::obtemSimbolo() const noexcept {
    return '#';
}

Deposito::Deposito(char tipo, int qInicial) noexcept
    : tipoRecurso(tipo), qRestante(qInicial > 0 ? qInicial : 0) {
}

char Deposito::obtemSimbolo() const noexcept {
    return tipoRecurso;
}

std::string Solo::descricao() const {
    return "Solo";
}

std::string Cratera::descricao() const {
    return "Cratera";
}

int Deposito::obtemQuantidade() const noexcept {
    return qRestante;
}

bool Deposito::temRecurso() const noexcept {
    return !esgotado();
}

ItemGuardado Deposito::extrai() {
    if (esgotado()) return {};
    const Recurso* recurso = procuraRecurso(tipoRecurso);
    if (recurso == nullptr) return {};
    ItemGuardado item(recurso->modelo->clone());
    --qRestante;
    return item;
}

bool Deposito::esgotado() const noexcept { return qRestante <= 0; }

std::string Deposito::descricao() const {
    const Recurso* recurso = procuraRecurso(tipoRecurso);
    const std::string nome = recurso != nullptr ? recurso->nome : "desconhecido";
    std::ostringstream oss;
    oss << "Deposito de " << nome << " (" << qRestante << " unidades)";
    return oss.str();
}

Terreno* Solo::clone() const { return new Solo(*this); }

Terreno* Cratera::clone() const { return new Cratera(*this); }

Terreno* Deposito::clone() const { return new Deposito(*this); }
