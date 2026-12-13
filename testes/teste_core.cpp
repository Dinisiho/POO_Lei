#include "../ecra/Ecra.h"
#include "../engenheiros/Engenheiro.h"
#include "../fabrica/Fabrica.h"
#include "../maquinas/Silo.h"
#include "../maquinas/TiposMaquina.h"
#include "../posicao/Coordenada.h"
#include "../posicao/Posicao.h"
#include "../settings/Settings.h"
#include "../terreno/Terreno.h"

#include <cassert>
#include <random>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <utility>

static_assert(!std::is_convertible_v<int, Ecra>);
static_assert(std::is_copy_assignable_v<Engenheiro>);
static_assert(std::is_nothrow_move_assignable_v<Engenheiro>);

int main() {
    // Ecra: limites, moldura, recorte a esquerda e operator<<
    Ecra ecra(5, 10);
    ecra.desenhaMoldura(0, 0, 5, 10);
    ecra.escreve(2, 2, "Marte");
    ecra.escreve(-1, -1, "ignorado");
    ecra.escreve(100, 100, 'X');
    std::ostringstream ossEcra;
    ossEcra << ecra;
    assert(ossEcra.str().find("+--------+") != std::string::npos);
    assert(ossEcra.str().find("| Marte  |") != std::string::npos);

    Ecra ecraRecorte(3, 6);
    ecraRecorte.escreve(1, -2, "abXY");
    std::ostringstream ossRecorte;
    ossRecorte << ecraRecorte;
    assert(ossRecorte.str() == "      \nXY    \n      \n");

    // Engenheiro: associacao por Coordenada (Estrategia A) e operator<<
    Engenheiro eng("Ana");
    assert(!eng.estaAssociado());
    std::ostringstream ossLivre;
    ossLivre << eng;
    assert(ossLivre.str().find("Ana | livre") != std::string::npos);
    eng.atribui(Coordenada(1, 2));
    assert(eng.estaAssociado() && eng.obtemPosicaoMaquina() == Coordenada(1, 2));
    std::ostringstream ossAssoc;
    ossAssoc << eng;
    assert(ossAssoc.str().find("Ana | bc") != std::string::npos);
    eng.liberta();
    assert(!eng.estaAssociado());

    // Posicao: Rule of Five (copia profunda, move e copy-and-swap)
    Posicao p1('%', 10);
    assert(p1.obtemTerreno().temRecurso());
    assert(p1.instalaMaquina(Maquina::cria('s', 'd')));
    Posicao p2(p1);
    assert(p2.obtemMaquina() != nullptr && p2.obtemMaquina() != p1.obtemMaquina());
    Posicao p3('.', 0);
    p3 = p2;
    assert(p3.obtemMaquina() != nullptr && p3.obtemMaquina() != p2.obtemMaquina());
    Posicao p4(std::move(p3));
    assert(p4.obtemMaquina() != nullptr);
    Maquina* tempMaq = Maquina::cria('t', 'd');
    assert(!p3.instalaMaquina(tempMaq));
    delete tempMaq;
    assert(!p3.transformaDepositoEsgotado());

    // Silo: clone e melhorias sem leaks
    Silo silo('d');
    Maquina* copiaSilo = silo.clone();
    assert(copiaSilo != nullptr && copiaSilo != &silo);
    delete copiaSilo;

    // Fabrica: operator[] com std::out_of_range, std::span e copy-and-swap
    Fabrica f1(6, 6);
    assert(f1.compra('t', Coordenada(0, 0), 'd').empty() || !f1[Coordenada(0, 0)].obtemTerreno().permiteMaquina());
    bool lancou = false;
    try {
        (void)f1[Coordenada(99, 99)];
    } catch (const std::out_of_range&) {
        lancou = true;
    }
    assert(lancou);

    Fabrica f2(5, 5);
    f2 = f1;
    assert(f2.obtemLinhas() == 6 && f2.obtemColunas() == 6);
    assert(f2.obtemEventos().size() == f1.obtemEventos().size());

    Fabrica f3(std::move(f2));
    assert(f3.obtemLinhas() == 6 && f3.obtemColunas() == 6);
    assert(f2.obtemLinhas() == 0 && f2.obtemColunas() == 0);
    assert(!f2.contem(Coordenada(0, 0)));

    // Terreno: quantidade <= 0 cria Solo
    Terreno* tZero = Terreno::cria('%', 0);
    assert(!tZero->temRecurso() && tZero->obtemSimbolo() == ' ');
    delete tZero;

    // Maquina: fonte unica de validacao de tipos/direcoes
    for (char tipo : {'p', 't', 'r', 'o', 's', 'l'}) {
        assert(Maquina::tipoValido(tipo));
    }
    assert(!Maquina::tipoValido('x'));
    for (char dir : {'c', 'b', 'e', 'd'}) {
        assert(Maquina::direcaoValida(dir));
    }
    assert(!Maquina::direcaoValida('z'));

    // Oficina e Silo: producao de kits reais (ItemGuardado) e clone independente
    class FonteTeste : public Maquina {
    public:
        explicit FonteTeste(Item::Tipo tipoItem)
            : Maquina("Fonte", 'F', 0, 'd'), item(tipoItem) {}
        Maquina* clone() const override { return new FonteTeste(*this); }
    private:
        ItemGuardado item;
        ItemGuardado obtemSaida(long long) const override { return item; }
    };

    Oficina oficina('d');
    FonteTeste fontePlaca(Item::Tipo::Placa);
    FonteTeste fonteSilicio(Item::Tipo::SilicioPuro);
    FonteTeste fonteAgua(Item::Tipo::Agua);
    for (int i = 0; i < Settings::oficina_receita_placas_ferro; ++i) {
        assert(fontePlaca.tentaEntregar(oficina, 1));
    }
    for (int i = 0; i < Settings::oficina_receita_silicio_puro; ++i) {
        assert(fonteSilicio.tentaEntregar(oficina, 1));
    }
    for (int i = 0; i < Settings::oficina_receita_agua; ++i) {
        assert(fonteAgua.tentaEntregar(oficina, 1));
    }

    Solo solo;
    std::mt19937 gerador(42);
    std::string evento;
    long long instante = 1;
    for (int passo = 0; passo < Settings::oficina_duracao; ++passo) {
        ++instante;
        oficina.preparaInstante(solo, instante, gerador, evento);
    }
    ++instante;
    const ItemGuardado kitPronto = oficina.itemParaEntregar(instante);
    assert(kitPronto && kitPronto->obtemTipo() == Item::Tipo::Kit);

    Maquina* copiaOficina = oficina.clone();
    Silo siloDestino('d');
    assert(oficina.tentaEntregar(siloDestino, instante));
    assert(copiaOficina->itemParaEntregar(instante)->obtemTipo() == Item::Tipo::Kit);
    delete copiaOficina;

    Maquina* siloClonado = siloDestino.clone();
    assert(siloClonado->itemParaEntregar(instante + 1)->obtemTipo() == Item::Tipo::Kit);
    Silo siloRecetor('d');
    assert(siloDestino.tentaEntregar(siloRecetor, instante + 1));
    assert(!siloDestino.itemParaEntregar(instante + 2));
    assert(siloClonado->itemParaEntregar(instante + 2)->obtemTipo() == Item::Tipo::Kit);
    delete siloClonado;
}
