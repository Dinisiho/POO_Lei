#include "../itens/ItemGuardado.h"
#include "../itens/TiposItem.h"
#include "../posicao/Coordenada.h"
#include "../settings/Settings.h"

#include <cassert>
#include <sstream>
#include <type_traits>
#include <utility>

static_assert(!std::is_convertible_v<int, Coordenada>);

int main() {
    const ItemGuardado ferro(new MinerioFerro());
    const ItemGuardado silicio(new SilicioBruto());
    const ItemGuardado gelo(new Gelo());
    const ItemGuardado placa(ferro->transformaEm());
    const ItemGuardado puro(silicio->transformaEm());
    const ItemGuardado agua(gelo->transformaEm());

    assert(ferro->materiaPrima() && silicio->materiaPrima() && gelo->materiaPrima());
    assert(!placa->materiaPrima() && !puro->materiaPrima() && !agua->materiaPrima());
    assert(placa->obtemTipo() == Item::Tipo::Placa);
    assert(puro->obtemTipo() == Item::Tipo::SilicioPuro);
    assert(agua->obtemTipo() == Item::Tipo::Agua);
    assert(placa->obtemValor() == Settings::valor_placa_ferro);
    assert(puro->obtemValor() == Settings::valor_silicio_puro);
    assert(agua->obtemValor() == Settings::valor_agua);
    assert(placa->transformaEm() == nullptr);

    ItemGuardado copia(ferro);
    assert(copia.operator->() != ferro.operator->());
    assert(copia->obtemTipo() == ferro->obtemTipo());
    copia = silicio;
    assert(copia.operator->() != silicio.operator->());
    assert(copia->obtemTipo() == Item::Tipo::Silicio);
    ItemGuardado movido(std::move(copia));
    assert(!copia.existe() && movido.existe());
    ItemGuardado vazio;
    copia = vazio;
    assert(!copia.existe());
    const ItemGuardado kit(Item::Tipo::Kit);
    assert(kit && kit->obtemValor() == Settings::valor_kit_habitat);
    assert(!kit->materiaPrima());

    // Operadores de comparacao, conversao bool e insercao em stream (Ficha 6)
    const ItemGuardado outroFerro(Item::Tipo::Ferro);
    assert(ferro == outroFerro);
    assert(ferro != silicio);
    assert(ferro == *outroFerro);
    assert(vazio != ferro);
    assert(!vazio);
    assert(Item::prototipo(Item::Tipo::Kit) != nullptr);
    assert(Item::prototipo(Item::Tipo::Kit)->obtemNome() == "Kit de habitat");
    assert(Item::prototipo(Item::Tipo::Vazio) == nullptr);

    std::ostringstream ossItem;
    ossItem << kit;
    assert(ossItem.str() == kit->descricao());

    // Coordenada: parsing, aritmetica, comparacao e formatacao (Ficha 6)
    Coordenada c1;
    assert(Coordenada::tentaLer("ce", c1));
    assert(c1.obtemLinha() == 2 && c1.obtemColuna() == 4);
    assert(c1.comoTexto() == "ce");
    assert(!Coordenada::tentaLer("c", c1));
    assert(!Coordenada::tentaLer("CE", c1));
    const Coordenada c2 = c1 + Coordenada(1, -2);
    assert(c2 == Coordenada(3, 2));
    assert(c1 != c2);
    assert(c1 < c2);
    assert(c1.distanciaTabuleiro(c2) == 2);
    std::ostringstream ossCoord;
    ossCoord << c2;
    assert(ossCoord.str() == "dc");
}
