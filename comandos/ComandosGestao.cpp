#include "ComandosGestao.h"
#include "Interpretador.h"
#include "../fabrica/Fabrica.h"

#include <ostream>
#include <string>
#include <vector>

ComandoComAjuda::ComandoComAjuda(const std::string& nome,
                                 const std::string& descricao)
    : nomeComando(nome), descricaoAjuda(descricao) {}

const std::string& ComandoComAjuda::nome() const { return nomeComando; }

void ComandoComAjuda::ajuda(std::ostream& saida) const {
    saida << descricaoAjuda;
}

ComandoContrata::ComandoContrata()
    : ComandoComAjuda("contrata",
        "contrata <nome>\n"
        "  nome: uma palavra para identificar o engenheiro.\n"
        "  Contrata um engenheiro livre, com ID unico e salario por instante. O nome pode repetir-se.\n"
        "  Falha sem fabrica ou sem creditos suficientes.\n"
        "  Exemplo: contrata joaquim\n") {}

bool ComandoContrata::valida(const std::string& argumentos, std::ostream& erros) const {
    return quantidadeValida(separa(argumentos), 1, 1, erros);
}

ComandoAtribui::ComandoAtribui()
    : ComandoComAjuda("atribui",
        "atribui <id> <lc>\n"
        "  id: numero inteiro positivo do engenheiro; lc: posicao.\n"
        "  Associa o engenheiro a uma maquina da fabrica, retirando-o da anterior, se existir.\n"
        "  Falha sem fabrica, engenheiro ou maquina validos.\n"
        "  Exemplo: atribui 2 hr\n") {}

bool ComandoAtribui::valida(const std::string& argumentos, std::ostream& erros) const {
    const std::vector<std::string> p = separa(argumentos);
    if (!quantidadeValida(p, 2, 2, erros)) return false;
    int id;
    if (!numeroInteiro(p[0], id) || id <= 0 || !posicaoValida(p[1])) {
        erros << "Erro: ID ou posicao invalido.\n";
        return false;
    }
    return true;
}

ComandoDespede::ComandoDespede()
    : ComandoComAjuda("despede",
        "despede <id>\n"
        "  id: numero inteiro positivo do engenheiro.\n"
        "  Remove o engenheiro da fabrica e deixa de pagar salario.\n"
        "  Falha sem fabrica ou com identificador inexistente.\n"
        "  Exemplo: despede 2\n") {}

bool ComandoDespede::valida(const std::string& argumentos, std::ostream& erros) const {
    const std::vector<std::string> p = separa(argumentos);
    if (!quantidadeValida(p, 1, 1, erros)) return false;
    int id;
    if (!numeroInteiro(p[0], id) || id <= 0) {
        erros << "Erro: ID deve ser inteiro positivo.\n";
        return false;
    }
    return true;
}

ComandoGrava::ComandoGrava()
    : ComandoComAjuda("grava",
        "grava <nome>\n"
        "  nome: identificador da copia da fabrica em memoria.\n"
        "  Guarda em memoria uma copia independente da fabrica, sem associacoes dos engenheiros.\n"
        "  Substitui a copia anterior se o nome ja existir.\n"
        "  Falha sem fabrica ou com parametros invalidos.\n"
        "  Exemplo: grava antes\n") {}

bool ComandoGrava::valida(const std::string& argumentos, std::ostream& erros) const {
    return quantidadeValida(separa(argumentos), 1, 1, erros);
}

ComandoRecupera::ComandoRecupera()
    : ComandoComAjuda("recupera",
        "recupera <nome>\n"
        "  nome: identificador de copia existente em memoria.\n"
        "  Recupera a copia sem a eliminar, deixando os engenheiros livres.\n"
        "  Falha sem fabrica, sem copia com o nome indicado ou com parametros invalidos.\n"
        "  Exemplo: recupera antes\n") {}

bool ComandoRecupera::valida(const std::string& argumentos, std::ostream& erros) const {
    return quantidadeValida(separa(argumentos), 1, 1, erros);
}



namespace {
    void apresentaGestao(Interpretador& interpretador, const std::string& erro,
                         const std::string& mensagem, std::ostream& saida) {
        if (!erro.empty()) {
            saida << "Erro: " << erro << '\n';
            return;
        }
        saida << mensagem << '\n';
        interpretador.mostraFabrica(saida);
    }
}

void ComandoContrata::executa(Interpretador& interpretador, const std::string& argumentos,
                              std::ostream& saida) const {
    const std::string erro = interpretador.obtemFabrica().contrata(separa(argumentos)[0]);
    apresentaGestao(interpretador, erro, "Engenheiro contratado.", saida);
}

void ComandoAtribui::executa(Interpretador& interpretador, const std::string& argumentos,
                             std::ostream& saida) const {
    const std::vector<std::string> p = separa(argumentos);
    int id = 0;
    numeroInteiro(p[0], id);
    const std::string erro = interpretador.obtemFabrica().atribui(
        id, p[1][0] - 'a', p[1][1] - 'a');
    apresentaGestao(interpretador, erro, "Engenheiro atribuido.", saida);
}

void ComandoDespede::executa(Interpretador& interpretador, const std::string& argumentos,
                             std::ostream& saida) const {
    int id = 0;
    numeroInteiro(separa(argumentos)[0], id);
    const std::string erro = interpretador.obtemFabrica().despede(id);
    apresentaGestao(interpretador, erro, "Engenheiro despedido.", saida);
}

void ComandoGrava::executa(Interpretador& interpretador, const std::string& argumentos,
                            std::ostream& saida) const {
    interpretador.grava(separa(argumentos)[0], saida);
}

void ComandoRecupera::executa(Interpretador& interpretador, const std::string& argumentos,
                               std::ostream& saida) const {
    interpretador.recupera(separa(argumentos)[0], saida);
}
