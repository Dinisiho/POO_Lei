#include "TiposItem.h"
#include "../settings/Settings.h"

MateriaPrima::MateriaPrima(const std::string& nomeItem, char simboloItem, int valorItem)
    : Item(nomeItem, simboloItem, valorItem) {}

bool MateriaPrima::materiaPrima() const noexcept { return true; }

Produto::Produto(const std::string& nomeItem, char simboloItem, int valorItem)
    : Item(nomeItem, simboloItem, valorItem) {}

MinerioFerro::MinerioFerro()
    : MateriaPrima("Minerio de ferro", 'f', Settings::valor_minerio_ferro) {}
Item* MinerioFerro::clone() const { return new MinerioFerro(*this); }
Item* MinerioFerro::transformaEm() const { return new PlacaFerro(); }

SilicioBruto::SilicioBruto()
    : MateriaPrima("Silicio bruto", 's', Settings::valor_silicio_bruto) {}
Item* SilicioBruto::clone() const { return new SilicioBruto(*this); }
Item* SilicioBruto::transformaEm() const { return new SilicioPuro(); }

Gelo::Gelo()
    : MateriaPrima("Gelo", 'g', Settings::valor_gelo) {}
Item* Gelo::clone() const { return new Gelo(*this); }
Item* Gelo::transformaEm() const { return new Agua(); }

PlacaFerro::PlacaFerro()
    : Produto("Placa de ferro", 'p', Settings::valor_placa_ferro) {}
Item* PlacaFerro::clone() const { return new PlacaFerro(*this); }

SilicioPuro::SilicioPuro()
    : Produto("Silicio puro", 'i', Settings::valor_silicio_puro) {}
Item* SilicioPuro::clone() const { return new SilicioPuro(*this); }

Agua::Agua()
    : Produto("Agua", 'a', Settings::valor_agua) {}
Item* Agua::clone() const { return new Agua(*this); }

KitHabitat::KitHabitat()
    : Produto("Kit de habitat", 'k', Settings::valor_kit_habitat) {}
Item* KitHabitat::clone() const { return new KitHabitat(*this); }
