#ifndef CONTA_H
#define CONTA_H

#include <iostream>
#include <string>

class Conta {
private:
    std::string numero;
    std::string titular;
    double saldo;

protected:
    void setSaldo(double novoSaldo) {
        saldo = novoSaldo;
    }

public:
    Conta(const std::string& numero, const std::string& titular, double saldoInicial = 0.0)
        : numero(numero), titular(titular), saldo(saldoInicial) {}
    virtual ~Conta() = default;

    void depositar(double valor) {
        if (valor > 0) {
            saldo += valor;
            std::cout << "Deposito realizado com sucesso.\n";
        } else {
            std::cout << "Valor de deposito invalido.\n";
        }
    }

    virtual bool sacar(double valor) = 0;

    double consultarSaldo() const {
        return saldo;
    }

    virtual void exibirDados() const {
        std::cout << "Numero: " << numero << "\n";
        std::cout << "Titular: " << titular << "\n";
        std::cout << "Saldo: R$ " << saldo << "\n";
    }
};

#endif