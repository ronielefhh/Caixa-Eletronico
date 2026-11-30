#include "conta_corrente.h"
#include <iostream>

ContaCorrente::ContaCorrente(const std::string& numero, const std::string& titular,
                             double saldoInicial, double limiteChequeEspecial)
    : Conta(numero, titular, saldoInicial),
      limiteChequeEspecial(limiteChequeEspecial < 0 ? 0 : limiteChequeEspecial) {}

bool ContaCorrente::sacar(double valor) {
    if (valor <= 0) {
        std::cout << "Valor de saque invalido.\n";
        return false;
    }

    if (valor > consultarSaldo() + limiteChequeEspecial) {
        std::cout << "Saque negado: ultrapassa saldo + limite do cheque especial.\n";
        return false;
    }

    setSaldo(consultarSaldo() - valor);
    return true;
}

void ContaCorrente::exibirDados() const {
    Conta::exibirDados();
    std::cout << "Tipo: Conta Corrente\n"
              << "Limite cheque especial: R$ " << limiteChequeEspecial << "\n"
              << "Disponivel para saque: R$ " << consultarSaldo() + limiteChequeEspecial << "\n";
}