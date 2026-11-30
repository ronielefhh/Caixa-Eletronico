#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "Conta.h"
#include "conta_corrente.h"
#include "conta_poupanca.h"

using Contas = std::map<std::string, std::unique_ptr<Conta>>;
using Historico = std::vector<std::string>;


std::string lerTexto(const std::string& mensagem) {
    std::string texto;
    while (true) {
        std::cout << mensagem;
        if (!std::getline(std::cin, texto)) {
            std::cout << "\nEntrada encerrada.\n";
            std::exit(0);
        }
        std::size_t inicio = texto.find_first_not_of(" \t\r");
        if (inicio != std::string::npos) {
            std::size_t fim = texto.find_last_not_of(" \t\r");
            return texto.substr(inicio, fim - inicio + 1);
        }
        std::cout << "O campo nao pode ficar vazio.\n";
    }
}

double lerNumero(const std::string& mensagem) {
    while (true) {
        std::string texto = lerTexto(mensagem);
        for (char& c : texto) {
            if (c == ',') c = '.';
        }
        std::istringstream entrada(texto);
        double numero;
        char sobra;
        if (entrada >> numero && !(entrada >> sobra) && std::isfinite(numero)) {
            return numero;
        }
        std::cout << "Numero invalido. Tente novamente.\n";
    }
}

double lerNumeroNaoNegativo(const std::string& mensagem) {
    while (true) {
        double numero = lerNumero(mensagem);
        if (numero >= 0) return numero;
        std::cout << "O valor nao pode ser negativo.\n";
    }
}


std::string formatarValor(double valor) {
    std::ostringstream saida;
    saida << std::fixed << std::setprecision(2) << "R$ " << valor;
    return saida.str();
}

Conta* buscarConta(const Contas& contas, Historico& historico,
                   const std::string& operacao, std::string& numero) {
    numero = lerTexto("Numero da conta: ");
    auto posicao = contas.find(numero);
    if (posicao == contas.end()) {
        std::cout << "Conta nao encontrada.\n";
        historico.push_back(operacao + " - conta " + numero + " nao encontrada");
        return nullptr;
    }
    return posicao->second.get();
}


void cadastrarConta(Contas& contas, Historico& historico) {
    std::string tipo = lerTexto("Tipo (1 - Corrente, 2 - Poupanca): ");
    if (tipo != "1" && tipo != "2") {
        std::cout << "Tipo invalido.\n";
        historico.push_back("Cadastro recusado: tipo invalido");
        return;
    }

    std::string numero = lerTexto("Numero da conta: ");
    if (contas.count(numero) > 0) {
        std::cout << "Ja existe uma conta com esse numero.\n";
        historico.push_back("Cadastro recusado: conta " + numero + " ja existe");
        return;
    }

    std::string titular = lerTexto("Nome do titular: ");
    double saldoInicial = lerNumeroNaoNegativo("Saldo inicial: R$ ");

    if (tipo == "1") {
        double limite = lerNumeroNaoNegativo("Limite do cheque especial: R$ ");
        contas[numero] = std::make_unique<ContaCorrente>(numero, titular, saldoInicial, limite);
        historico.push_back("Conta Corrente " + numero + " cadastrada com saldo " +
                            formatarValor(saldoInicial));
    } else {
        double taxa = lerNumeroNaoNegativo("Taxa de juros (%): ");
        contas[numero] = std::make_unique<ContaPoupanca>(numero, titular, saldoInicial, taxa);
        historico.push_back("Conta Poupanca " + numero + " cadastrada com saldo " +
                            formatarValor(saldoInicial));
    }
    std::cout << "Conta cadastrada com sucesso.\n";
}

void realizarDeposito(Contas& contas, Historico& historico) {
    std::string numero;
    Conta* conta = buscarConta(contas, historico, "Deposito", numero);
    if (conta == nullptr) return;

    double valor = lerNumero("Valor do deposito: R$ ");
    double saldoAnterior = conta->consultarSaldo();
    conta->depositar(valor);

    std::string resultado = valor > 0 ? "realizado" : "recusado";
    historico.push_back("Deposito " + resultado + " na conta " + numero + ": " +
                        formatarValor(valor) + " (saldo: " + formatarValor(saldoAnterior) +
                        " -> " + formatarValor(conta->consultarSaldo()) + ")");
}

void realizarSaque(Contas& contas, Historico& historico) {
    std::string numero;
    Conta* conta = buscarConta(contas, historico, "Saque", numero);
    if (conta == nullptr) return;

    double valor = lerNumero("Valor do saque: R$ ");
    bool sucesso = conta->sacar(valor);
    if (sucesso) std::cout << "Saque realizado com sucesso.\n";

    std::string resultado = sucesso ? "realizado" : "recusado";
    historico.push_back("Saque " + resultado + " na conta " + numero + ": " +
                        formatarValor(valor) + " (saldo atual: " +
                        formatarValor(conta->consultarSaldo()) + ")");
}

void consultarSaldoConta(const Contas& contas, Historico& historico) {
    std::string numero;
    Conta* conta = buscarConta(contas, historico, "Consulta de saldo", numero);
    if (conta == nullptr) return;

    std::cout << "Saldo atual: " << formatarValor(conta->consultarSaldo()) << "\n";
    historico.push_back("Consulta de saldo na conta " + numero + ": " +
                        formatarValor(conta->consultarSaldo()));
}

void exibirDadosConta(const Contas& contas, Historico& historico) {
    std::string numero;
    Conta* conta = buscarConta(contas, historico, "Exibicao de dados", numero);
    if (conta == nullptr) return;

    conta->exibirDados();
    historico.push_back("Dados exibidos da conta " + numero);
}

void aplicarJurosPoupanca(Contas& contas, Historico& historico) {
    std::string numero;
    Conta* conta = buscarConta(contas, historico, "Aplicacao de juros", numero);
    if (conta == nullptr) return;

    ContaPoupanca* poupanca = dynamic_cast<ContaPoupanca*>(conta);
    if (poupanca == nullptr) {
        std::cout << "Juros so podem ser aplicados em Conta Poupanca.\n";
        historico.push_back("Aplicacao de juros recusada: conta " + numero +
                            " nao e poupanca");
        return;
    }

    double saldoAnterior = poupanca->consultarSaldo();
    poupanca->aplicarJuros();
    historico.push_back("Juros aplicados na conta " + numero + " (saldo: " +
                        formatarValor(saldoAnterior) + " -> " +
                        formatarValor(poupanca->consultarSaldo()) + ")");
}

void listarContas(const Contas& contas, Historico& historico) {
    if (contas.empty()) {
        std::cout << "Nenhuma conta cadastrada.\n";
    }
    for (const auto& item : contas) {
        std::cout << "--------------------\n";
        item.second->exibirDados();
    }
    historico.push_back("Listagem de contas");
}

void exibirHistorico(const Historico& historico) {
    std::cout << "\n=== HISTORICO DE TRANSACOES ===\n";
    if (historico.empty()) {
        std::cout << "Nenhuma operacao registrada.\n";
        return;
    }
    for (std::size_t i = 0; i < historico.size(); i++) {
        std::cout << i + 1 << ". " << historico[i] << "\n";
    }
}


int main() {
    Contas contas;
    Historico historico;
    std::string opcao;

    std::cout << std::fixed << std::setprecision(2);

    do {
        std::cout << "\n===== CAIXA ELETRONICO =====\n"
                  << "1 - Cadastrar conta\n"
                  << "2 - Depositar\n"
                  << "3 - Sacar\n"
                  << "4 - Consultar saldo\n"
                  << "5 - Exibir dados da conta\n"
                  << "6 - Aplicar juros na poupanca\n"
                  << "7 - Listar contas\n"
                  << "8 - Ver historico\n"
                  << "0 - Sair\n";
        opcao = lerTexto("Escolha uma opcao: ");

        if (opcao == "1") cadastrarConta(contas, historico);
        else if (opcao == "2") realizarDeposito(contas, historico);
        else if (opcao == "3") realizarSaque(contas, historico);
        else if (opcao == "4") consultarSaldoConta(contas, historico);
        else if (opcao == "5") exibirDadosConta(contas, historico);
        else if (opcao == "6") aplicarJurosPoupanca(contas, historico);
        else if (opcao == "7") listarContas(contas, historico);
        else if (opcao == "8") exibirHistorico(historico);
        else if (opcao == "0") std::cout << "Encerrando o sistema.\n";
        else std::cout << "Opcao invalida.\n";
    } while (opcao != "0");

    return 0;
}