#ifndef CONTAPOUPANCA_H
#define CONTAPOUPANCA_H

#include "Conta.h"

class ContaPoupanca : public Conta {
private:
    double taxaJuros;

public:
    ContaPoupanca(const std::string& numero, const std::string& titular,
                  double saldoInicial, double taxaJuros);

    bool sacar(double valor) override;

    void exibirDados() const override;

    void aplicarJuros();
};

#endif