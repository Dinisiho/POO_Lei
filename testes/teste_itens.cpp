#include "../itens/ItemGuardado.h"
#include "../itens/TiposItem.h"
#include "../settings/Settings.h"

#include <cassert>
#include <utility>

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
    assert(kit->obtemValor() == Settings::valor_kit_habitat);
    assert(!kit->materiaPrima());
}
