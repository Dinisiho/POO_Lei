#include "Engenheiro.h"

int Engenheiro::proximoId = 1;

Engenheiro::Engenheiro(const std::string& nome)
    : id(proximoId++), nome(nome) {}

int Engenheiro::obtemId() const { return id; }
const std::string& Engenheiro::obtemNome() const { return nome; }
Maquina* Engenheiro::obtemMaquina() { return maquina; }
const Maquina* Engenheiro::obtemMaquina() const { return maquina; }
void Engenheiro::atribui(Maquina* novaMaquina) { maquina = novaMaquina; }
void Engenheiro::liberta() { maquina = nullptr; }
