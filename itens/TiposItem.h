#ifndef TIPOS_ITEM_H
#define TIPOS_ITEM_H

#include "Item.h"

class MateriaPrima : public Item {
public:
    bool materiaPrima() const noexcept override;
    Item* transformaEm() const override = 0;

protected:
    MateriaPrima(Tipo tipo, const std::string& nome, char simbolo, int valor);
};

class Produto : public Item {
protected:
    Produto(Tipo tipo, const std::string& nome, char simbolo, int valor);
};

class MinerioFerro : public MateriaPrima {
public:
    MinerioFerro();
    Item* clone() const override;
    Item* transformaEm() const override;
};

class SilicioBruto : public MateriaPrima {
public:
    SilicioBruto();
    Item* clone() const override;
    Item* transformaEm() const override;
};

class Gelo : public MateriaPrima {
public:
    Gelo();
    Item* clone() const override;
    Item* transformaEm() const override;
};

class PlacaFerro : public Produto {
public:
    PlacaFerro();
    Item* clone() const override;
};

class SilicioPuro : public Produto {
public:
    SilicioPuro();
    Item* clone() const override;
};

class Agua : public Produto {
public:
    Agua();
    Item* clone() const override;
};

class KitHabitat : public Produto {
public:
    KitHabitat();
    Item* clone() const override;
};

#endif
