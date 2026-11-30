#include "conta_poupanca.h"
#include <iostream>

ContaPoupanca::ContaPoupanca(const std::string& numero, const std::string& titular,
                             double saldoInicial, double taxaJuros)
    : Conta(numero, titular, saldoInicial),
      taxaJuros(taxaJuros < 0 ? 0 : taxaJuros) {}

bool ContaPoupanca::sacar(double valor) {
    if (valor <= 0) {
        std::cout << "Valor de saque invalido.\n";
        return false;
    }

    if (valor > consultarSaldo()) {
        std::cout << "Saque negado: saldo insuficiente.\n";
        return false;
    }

    setSaldo(consultarSaldo() - valor);
    return true;
}

void ContaPoupanca::exibirDados() const {
    Conta::exibirDados();
    std::cout << "Tipo: Conta Poupanca\n"
              << "Taxa de juros: " << taxaJuros << "%\n";
}

void ContaPoupanca::aplicarJuros() {
    double rendimento = consultarSaldo() * (taxaJuros / 100.0);
    setSaldo(consultarSaldo() + rendimento);
    std::cout << "Juros aplicados: R$ " << rendimento << "\n";
}