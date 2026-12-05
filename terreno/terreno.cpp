#include "terreno.h"

#include <map>

namespace {
    struct Recurso {
        Item::Tipo tipo;
        const char* nome;
    };

    const Recurso* procuraRecurso(char simbolo) {
        static const std::map<char, Recurso> recursos{
            {'%', {Item::Tipo::Ferro, "minerio de ferro"}},
            {'$', {Item::Tipo::Silicio, "silicio bruto"}},
            {'~', {Item::Tipo::Gelo, "gelo"}},
        };
        const std::map<char, Recurso>::const_iterator it = recursos.find(simbolo);
        return it != recursos.end() ? &it->second : nullptr;
    }
}

Terreno* Terreno::cria(char tipo, int quantidade) {
    if (tipo == '#') return new Cratera();
    if (procuraRecurso(tipo) != nullptr) return new Deposito(tipo, quantidade);
    return new Solo();
}

bool Terreno::permiteMaquina() const { return true; }
ItemGuardado Terreno::extrai() { return {}; }
bool Terreno::esgotado() const { return false; }
bool Cratera::permiteMaquina() const { return false; }

char Solo::obterChar() const {
    return ' ';
}

char Cratera::obterChar() const {
    return '#';
}

Deposito::Deposito(char tipo, int qInicial)
    : tipoRecurso(tipo), qRestante(qInicial) {
}

char Deposito::obterChar() const {
    return tipoRecurso;
}

std::string Solo::descricao() const {
    return "Solo";
}

std::string Cratera::descricao() const {
    return "Cratera";
}

int Deposito::obtemQuantidade() const {
    return qRestante;
}

ItemGuardado Deposito::extrai() {
    if (esgotado()) return {};
    const Recurso* recurso = procuraRecurso(tipoRecurso);
    if (recurso == nullptr) return {};
    ItemGuardado item(recurso->tipo);
    --qRestante;
    return item;
}

bool Deposito::esgotado() const { return qRestante <= 0; }

std::string Deposito::descricao() const {
    const Recurso* recurso = procuraRecurso(tipoRecurso);
    const std::string nome = recurso != nullptr ? recurso->nome : "desconhecido";
    return "Deposito de " + nome + " (" + std::to_string(qRestante) + " unidades)";
}

Terreno* Solo::clone() const { return new Solo(*this); }

Terreno* Cratera::clone() const { return new Cratera(*this); }

Terreno* Deposito::clone() const { return new Deposito(*this); }
