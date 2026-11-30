#ifndef CONTACORRENTE_H
#define CONTACORRENTE_H

#include "Conta.h"

class ContaCorrente : public Conta {
private:
    double limiteChequeEspecial;

public:
    ContaCorrente(const std::string& numero, const std::string& titular,
                  double saldoInicial, double limiteChequeEspecial);

    bool sacar(double valor) override;

    void exibirDados() const override;
};

#endif